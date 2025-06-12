Use cmake tools to build the target, the command is as follows:

````shell
mkdir build

cd build

cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake_config.cmake

make
````