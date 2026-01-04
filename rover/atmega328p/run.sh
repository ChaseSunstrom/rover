cd build
cmake .. -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
make

cmake --build . --target hex -v
cmake --build . --target upload

cd ..
