sudo rm -r /tmp/Build
mkdir /tmp/Build
dir=$(pwd)/Src

cd /tmp/Build
sudo mkdir /etc/monitor_suite
sudo chmod 777 /etc/monitor_suite
cmake -DCMAKE_INSTALL_PREFIX=/usr/local/ ${dir}
make $1
sudo make install
cd ${dir}

