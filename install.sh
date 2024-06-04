mkdir Build
cd Build
cmake -DCMAKE_INSTALL_PREFIX=../Install ../Src
make $1
make install
cd ..

