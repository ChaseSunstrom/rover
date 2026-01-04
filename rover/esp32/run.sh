cd rover/esp32
source ~/esp/esp-idf/export.sh # If not already done
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash
cd ../..
