#ifndef CSV2EIGEN_HPP
#define CSV2EIGEN_HPP

#include <Eigen/Dense>
#include <string>
#include <vector>
#include <stdexcept>

namespace CSV2Eigen {

enum class ParseMode {
    Basic,          // 基础模式，不处理引号
    Quoted,         // 处理引号和转义字符
    MemoryMapped    // 内存映射模式，适合大文件
};

struct Config {
    char delimiter = ',';           // 分隔符
    char quoteChar = '"';           // 引号字符
    char escapeChar = '\\';         // 转义字符
    bool hasHeader = false;         // 是否有表头
    int skipRows = 0;               // 跳过的行数
    int skipCols = 0;               // 跳过的列数
    double missingValue = 0.0;      // 缺失值的默认替代
    ParseMode parseMode = ParseMode::Quoted;  // 解析模式
};

class DataProcessor {
public:
    DataProcessor(const std::string& csvPath);
    
    // 加载数据
    bool loadData();
    
    // 获取处理后的数据
    Eigen::MatrixXd getProcessedData() const;
    
    // 执行数据处理
    void processData();
    
    // 保存结果
    bool saveResults(const std::string& outputPath);

    std::string getCsvPath() const { return csvPath_; }

    Eigen::MatrixXd first_step_hip_support_joint_angles;
    Eigen::MatrixXd first_step_knee_support_joint_angles;
    Eigen::MatrixXd first_step_ankle_support_joint_angles;
    Eigen::MatrixXd first_step_hip_swing_joint_angles;
    Eigen::MatrixXd first_step_knee_swing_joint_angles;
    Eigen::MatrixXd first_step_ankle_swing_joint_angles;
    Eigen::MatrixXd hip_support_joint_angles;
    Eigen::MatrixXd knee_support_joint_angles;
    Eigen::MatrixXd ankle_support_joint_angles;
    Eigen::MatrixXd hip_swing_joint_angles;
    Eigen::MatrixXd knee_swing_joint_angles;
    Eigen::MatrixXd ankle_swing_joint_angles;
    Eigen::MatrixXd last_step_hip_support_joint_angles;
    Eigen::MatrixXd last_step_knee_support_joint_angles;
    Eigen::MatrixXd last_step_ankle_support_joint_angles;
    Eigen::MatrixXd last_step_hip_swing_joint_angles;
    Eigen::MatrixXd last_step_knee_swing_joint_angles;
    Eigen::MatrixXd last_step_ankle_swing_joint_angles;
    
private:
    std::string csvPath_;
    bool dataLoaded_ = false;
};

/**
 * 将CSV文件解析为Eigen矩阵
 * @param filename CSV文件名
 * @param config 解析配置
 * @return Eigen::MatrixXd 解析后的矩阵
 */
Eigen::MatrixXd loadCSV(const std::string& filename, const Config& config = Config());

/**
 * 将CSV文件解析为Eigen矩阵，并返回表头
 * @param filename CSV文件名
 * @param headers 表头向量（输出参数）
 * @param config 解析配置
 * @return Eigen::MatrixXd 解析后的矩阵
 */
Eigen::MatrixXd loadCSVWithHeaders(const std::string& filename, 
                                   std::vector<std::string>& headers,
                                   const Config& config = Config());

/**
 * 将Eigen矩阵保存为CSV文件
 * @param matrix 要保存的矩阵
 * @param filename 目标文件名
 * @param delimiter 分隔符
 */
void saveCSV(const Eigen::MatrixXd& matrix, const std::string& filename, char delimiter = ',');

} // namespace CSV2Eigen

#endif // CSV2EIGEN_HPP
