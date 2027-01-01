### DIY projects and tests with the ESP32C3

## Hardware

 * Breakout Board ESP32-C3 with 72x40 SH1106 OLED, SCL=GPIO6, SDA=GPIO5


## Environment

``` sh
source ~/.espressif/tools/activate_idf_v6.1.1.sh
```

``` sh
source ~/.espressif/tools/deactivate_idf_v6.1.1.sh   # deactivate espressif
deactivate         # deactivate python venv
```

## Create new project 

``` sh
idf.py create-project --path ./hello_oled hello_oled
cd hello_oled
idf.py set-target esp32c3
```

## Build Commands

``` sh
idf.py set-target esp32c3
idf.py menuconfig
idf.py build
idf.py flash
idf.py monitor  # terminate with Ctrl+Alt Gr+9 
idf.py flash monitor # flash and then monitor 
idf.py fullclean
```

## Monitor 

``` sh
picocom --baud 115200 /dev/ttyACM0
```