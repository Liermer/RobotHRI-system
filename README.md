Use cmake tools to build the target, the command is as follows:

````shell
rm -rf build

mkdir build

cd build

cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake_config.cmake

make
````

If want to rebuild the target
````shell
./rebuild.sh
````

If want to rebuild and run the target
````shell
./run.sh
````