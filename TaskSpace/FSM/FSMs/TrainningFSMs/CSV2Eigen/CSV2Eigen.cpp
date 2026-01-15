#include "CSV2Eigen.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

namespace CSV2Eigen {

// 内存映射文件辅助类
class MmapFile {
public:
    MmapFile(const std::string& filename) : fd(-1), data(nullptr), size(0) {
        fd = open(filename.c_str(), O_RDONLY);
        if (fd == -1) {
            throw std::runtime_error("无法打开文件: " + filename);
        }
        
        struct stat sb;
        if (fstat(fd, &sb) == -1) {
            close(fd);
            throw std::runtime_error("获取文件信息失败");
        }
        size = sb.st_size;
        
        data = static_cast<char*>(mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0));
        if (data == MAP_FAILED) {
            close(fd);
            throw std::runtime_error("内存映射失败");
        }
    }
    
    ~MmapFile() {
        if (data != MAP_FAILED) {
            munmap(data, size);
        }
        if (fd != -1) {
            close(fd);
        }
    }
    
    char* data;
    size_t size;
    int fd;
};

CSV2Eigen::DataProcessor::DataProcessor(const std::string& csvPath)
    : csvPath_(csvPath), dataLoaded_(false) {}

// 基础解析器（不处理引号）
static std::vector<std::vector<double>> parseBasic(std::ifstream& file, const Config& config) {
    std::vector<std::vector<double>> data;
    std::string line;
    
    // 跳过指定行数
    for (int i = 0; i < config.skipRows; ++i) {
        if (!std::getline(file, line)) {
            return data;
        }
    }
    
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::vector<double> row;
        std::string cell;
        
        int colCount = 0;
        while (std::getline(ss, cell, config.delimiter)) {
            // 跳过指定列数
            if (colCount++ < config.skipCols) {
                continue;
            }
            
            try {
                if (cell.empty()) {
                    row.push_back(config.missingValue);
                } else {
                    row.push_back(std::stod(cell));
                }
            } catch (const std::exception&) {
                row.push_back(config.missingValue);
            }
        }
        
        if (!row.empty()) {
            data.push_back(row);
        }
    }
    
    return data;
}

// 带引号处理的解析器
static std::vector<std::vector<double>> parseQuoted(std::ifstream& file, const Config& config) {
    std::vector<std::vector<double>> data;
    std::string line;
    
    // 跳过指定行数
    for (int i = 0; i < config.skipRows; ++i) {
        if (!std::getline(file, line)) {
            return data;
        }
    }
    
    while (std::getline(file, line)) {
        std::vector<double> row;
        std::string cell;
        bool inQuotes = false;
        int colCount = 0;
        
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            
            if (c == config.quoteChar) {
                // 检查是否是转义的引号
                if (inQuotes && i + 1 < line.size() && line[i + 1] == config.quoteChar) {
                    cell += c;
                    ++i; // 跳过下一个字符
                } else {
                    inQuotes = !inQuotes;
                }
            } else if (c == config.delimiter && !inQuotes) {
                // 跳过指定列数
                if (colCount++ < config.skipCols) {
                    cell.clear();
                    continue;
                }
                
                try {
                    if (cell.empty()) {
                        row.push_back(config.missingValue);
                    } else {
                        row.push_back(std::stod(cell));
                    }
                } catch (const std::exception&) {
                    row.push_back(config.missingValue);
                }
                cell.clear();
            } else {
                cell += c;
            }
        }
        
        // 处理最后一个单元格
        if (colCount >= config.skipCols && !cell.empty()) {
            try {
                row.push_back(std::stod(cell));
            } catch (const std::exception&) {
                row.push_back(config.missingValue);
            }
        }
        
        if (!row.empty()) {
            data.push_back(row);
        }
    }
    
    return data;
}

// 内存映射解析器（适合大文件）
static std::vector<std::vector<double>> parseMemoryMapped(const std::string& filename, const Config& config) {
    MmapFile mmap(filename);
    const char* dataPtr = mmap.data;
    const char* endPtr = mmap.data + mmap.size;
    
    std::vector<std::vector<double>> result;
    std::vector<double> currentRow;
    std::string currentCell;
    bool inQuotes = false;
    int rowCount = 0;
    int colCount = 0;
    
    for (const char* p = dataPtr; p < endPtr; ++p) {
        char c = *p;
        
        // 跳过行
        if (rowCount < config.skipRows) {
            if (c == '\n') {
                ++rowCount;
            }
            continue;
        }
        
        if (c == config.quoteChar) {
            // 检查是否是转义的引号
            if (inQuotes && p + 1 < endPtr && *(p + 1) == config.quoteChar) {
                currentCell += c;
                ++p; // 跳过下一个字符
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == config.delimiter && !inQuotes) {
            // 跳过列
            if (colCount++ < config.skipCols) {
                currentCell.clear();
                continue;
            }
            
            try {
                if (currentCell.empty()) {
                    currentRow.push_back(config.missingValue);
                } else {
                    currentRow.push_back(std::stod(currentCell));
                }
            } catch (const std::exception&) {
                currentRow.push_back(config.missingValue);
            }
            currentCell.clear();
        } else if (c == '\n' && !inQuotes) {
            // 处理行末的最后一个单元格
            if (colCount >= config.skipCols) {
                try {
                    if (!currentCell.empty()) {
                        currentRow.push_back(std::stod(currentCell));
                    }
                } catch (const std::exception&) {
                    if (!currentCell.empty()) {
                        currentRow.push_back(config.missingValue);
                    }
                }
            }
            
            if (!currentRow.empty()) {
                result.push_back(currentRow);
                currentRow.clear();
            }
            colCount = 0;
            currentCell.clear();
        } else {
            currentCell += c;
        }
    }
    
    // 处理最后一行（如果文件末尾没有换行符）
    if (!currentCell.empty() && colCount >= config.skipCols) {
        try {
            currentRow.push_back(std::stod(currentCell));
        } catch (const std::exception&) {
            currentRow.push_back(config.missingValue);
        }
        
        if (!currentRow.empty()) {
            result.push_back(currentRow);
        }
    }
    
    return result;
}

// 将解析结果转换为Eigen矩阵
static Eigen::MatrixXd toEigenMatrix(const std::vector<std::vector<double>>& data) {
    if (data.empty()) {
        return Eigen::MatrixXd(0, 0);
    }
    
    size_t rows = data.size();
    size_t cols = data[0].size();
    
    // 检查所有行的列数是否一致
    for (const auto& row : data) {
        if (row.size() != cols) {
            throw std::runtime_error("CSV文件格式错误：每行的列数不一致");
        }
    }
    
    Eigen::MatrixXd matrix(rows, cols);
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            matrix(i, j) = data[i][j];
        }
    }
    
    return matrix;
}

// 加载CSV文件（主函数）
Eigen::MatrixXd loadCSV(const std::string& filename, const Config& config) {
    std::vector<std::vector<double>> data;
    
    try {
        if (config.parseMode == ParseMode::MemoryMapped) {
            data = parseMemoryMapped(filename, config);
        } else {
            std::ifstream file(filename);
            if (!file.is_open()) {
                throw std::runtime_error("无法打开文件: " + filename);
            }
            
            if (config.parseMode == ParseMode::Basic) {
                data = parseBasic(file, config);
            } else {
                data = parseQuoted(file, config);
            }
        }
        
        return toEigenMatrix(data);
    } catch (const std::exception& e) {
        std::cerr << "CSV解析错误: " << e.what() << std::endl;
        throw;
    }
}

// 加载带表头的CSV文件
Eigen::MatrixXd loadCSVWithHeaders(const std::string& filename, 
                                   std::vector<std::string>& headers,
                                   const Config& config) {
    Config modifiedConfig = config;
    modifiedConfig.skipRows = config.hasHeader ? 1 : config.skipRows;
    
    // 读取表头
    headers.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件: " + filename);
    }
    
    // 跳过指定行数直到表头
    std::string line;
    for (int i = 0; i < config.skipRows; ++i) {
        if (!std::getline(file, line)) {
            return Eigen::MatrixXd(0, 0);
        }
    }
    
    // 读取表头行
    if (config.hasHeader && std::getline(file, line)) {
        std::istringstream ss(line);
        std::string header;
        
        int colCount = 0;
        while (std::getline(ss, header, config.delimiter)) {
            if (colCount++ >= config.skipCols) {
                headers.push_back(header);
            }
        }
    }
    
    // 解析数据
    return loadCSV(filename, modifiedConfig);
}

// 保存矩阵为CSV文件
void saveCSV(const Eigen::MatrixXd& matrix, const std::string& filename, char delimiter) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件进行写入: " + filename);
    }
    
    for (int i = 0; i < matrix.rows(); ++i) {
        for (int j = 0; j < matrix.cols(); ++j) {
            file << matrix(i, j);
            if (j < matrix.cols() - 1) {
                file << delimiter;
            }
        }
        file << "\n";
    }
}

} // namespace CSV2Eigen
