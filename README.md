#Adilette

## Hardware
WEMOS Lolin D32 Pro > 
[documentation](https://docs.wemos.cc/en/latest/d32/d32_pro.html)<br/>
![d32pro](https://docs.wemos.cc/en/latest/_static/boards/d32_pro_v2.0.0_3_16x9.jpg)

LiPo Akku 1500mAh JST 2.0 / Lithium Ion Polymer >
[documentation](https://www.bastelgarage.ch/lipo-akku-1500mah-jst-2-0-lithium-ion-polymer)<br/>
![lipo](https://www.bastelgarage.ch/image/cache/catalog/Artikel/420331-420340/420334-6-800x800.jpg)

Accéléromètre ADXL345 GY-291 >
[documentation](https://www.bastelgarage.ch/beschleunigungssensor-adxl345-gy-291)<br/>
![imu](https://www.bastelgarage.ch/image/cache/catalog/Artikel/420001-420010/420001-2-800x800.jpg)

Carte microSD 256MB >
[documentation](https://www.bastelgarage.ch/256mb-microsd-karte)<br/>
![imu](https://www.bastelgarage.ch/image/cache/catalog/Artikel/420451-420460/420460-800x800.jpg)

 
## Software
JET BRAINS CLion > [documentation](https://www.jetbrains.com/fr-fr/clion/)<br/>
PlatformIO > [documentation](https://docs.platformio.org)<br/>
ADF Espressif Audio Development Framework > [documentation](https://docs.espressif.com/projects/esp-adf)<br/>
IDF Espressif IoT Development Framework > [documentation](https://docs.espressif.com/projects/esp-idf)<br/>
Arduino core for the ESP32 > [documentation](https://github.com/espressif/arduino-esp32)<br/>

## Installation pour CLion et PlatformIO
- Cloner le repository ```git clone ssh://bllc_greg@creasystem.ch/home/clients/a522146c5c8e353f4cf45fda08f88557/git/adilette.git```
- Initialiser platformio depuis depuis la base du projet ```platformio project init --ide clion```
- CLion File->Settings.. (Ctrl+Alt+s) > Build,Execution,Deployment > CMake: renomer _Name:Debug_ en _Name:lolin_d32_pro_ et _Build type:lolin_d32_pro_
- Créer les configurations _PlatformIO Upload_ et _PlatformIO Debug_ selon [documentation](https://docs.platformio.org/en/latest/integration/ide/clion.html#build-upload)

![configuration](https://docs.platformio.org/en/latest/_images/ide-platformio-clion-add-configuration.png)