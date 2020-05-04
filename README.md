#Adilette

## Hardware
WEMOS Lolin D32 Pro > [documentation](https://docs.wemos.cc/en/latest/d32/d32_pro.html) <br>
![d32proimg](https://docs.wemos.cc/en/latest/_static/boards/d32_pro_v2.0.0_1_16x16.jpg)

![d32pro](https://docs.wemos.cc/en/latest/_static/boards/d32_pro_v2.0.0_3_16x9.jpg)

<br>LiPo Akku 1500mAh JST 2.0 / Lithium Ion Polymer >
[documentation](https://www.bastelgarage.ch/lipo-akku-1500mah-jst-2-0-lithium-ion-polymer) <br>
![lipo](https://www.bastelgarage.ch/image/cache/catalog/Artikel/420331-420340/420334-6-800x800.jpg)

<br>Accéléromètre ADXL345 GY-291 >
[documentation](https://www.bastelgarage.ch/beschleunigungssensor-adxl345-gy-291) <br>
![imu](https://www.bastelgarage.ch/image/cache/catalog/Artikel/420001-420010/420001-2-800x800.jpg)

<br>Carte microSD 256MB >
[documentation](https://www.bastelgarage.ch/256mb-microsd-karte) <br>
__Remarque:__ 
La librairie Arduino support le format FAT16 et FAT32. Windows vous permet de formater votre carte mémoire en FAT32 jusqu'à 32Go. Pour les cartes mémoires de 64GO, 128GO ou plus, il faudra passer par l'utilitaire FAT32 FORMAT.
<br>````\adilette\tool> fat32format.exe X: ```` avec x: -> disque x

![imu](https://www.bastelgarage.ch/image/cache/catalog/Artikel/420451-420460/420460-800x800.jpg)

<br>Peripherique audio Bluetooth >
par exemple [Philips BT6050](https://images.philips.com/is/image/PhilipsConsumer/BT6050B_12-IMS-fr_FR?wid=840&hei=720)
 
## Software
JET BRAINS CLion > [documentation](https://www.jetbrains.com/fr-fr/clion/) <br>
PlatformIO > [documentation](https://docs.platformio.org) <br>
ADF Espressif Audio Development Framework > [documentation](https://docs.espressif.com/projects/esp-adf) <br>
IDF Espressif IoT Development Framework > [documentation](https://docs.espressif.com/projects/esp-idf) <br>
Arduino core for the ESP32 > [documentation](https://github.com/espressif/arduino-esp32) 

## Initialisation du projet pour CLion et PlatformIO
- Cloner le repository ```git clone ssh://bllc_greg@creasystem.ch/home/clients/a522146c5c8e353f4cf45fda08f88557/git/adilette.git```
- Update CLion configuration: CLion Tools > PlatformIO > Re-Init
- CLion File > Settings.. (Ctrl+Alt+s) > Build,Execution,Deployment > CMake: renomer _Name:Debug_ en _Name:lolin_d32_pro_ et _Build type:lolin_d32_pro_
- Créer les configurations _PlatformIO Upload_ et _PlatformIO Debug_ selon [documentation](https://docs.platformio.org/en/latest/integration/ide/clion.html#build-upload)

![configuration](https://docs.platformio.org/en/latest/_images/ide-platformio-clion-add-configuration.png)

## Installation 
 - Copier tout le répertoire ```www``` (adilette\www) à la racine de la carte SD 
 - Insérer la carte SD sur la carte `WEMOS Lolin D32 Pro`
 - Connecter l'accéléromètre à la carte `WEMOS Lolin D32 Pro` à l'aide du cable de l'accéléromètre
 - Connecter la batterie LiPo à la carte `WEMOS Lolin D32 Pro` à l'aide du cable de la batterie
 - Connecter la carte `WEMOS Lolin D32 Pro` à l'aide d'un cable micro USB à un ordinateur
 - Depuis l'ordinateur, installer le software sur la carte `WEMOS Lolin D32 Pro`

__Remarque__: la batterie se recharche à l'aide du cable micro USB. On peut contrôler l'état de charge de la batterie à l'aide de la console d'administration

## Console d'administration
#### Connection
 - Se connecter au WiFi à l'aide du QR <br>ou manuellement (ssid:adilette / pwd:adilette)<br>
 ![qr](www\wifi.png)
 - Dans un navigateur taper ``http://192.168.4.1``
#### Charger de la musique 
Le morceau qui sera joué lorsque le rythme _slow_ sera actif doit s'appeler _slow.mp3_.
Le rythme _middle_ correspondera au fichier _middle.mp3_ et le rythme _fast_ au fichier _fast.mp3_.
<br>Pour remplacer un fichier
- Section _File upload_, appuyer sur _Choisir un fichier_  
- Selectionner un fichier mp3 puis appuyer sur _Ouvrir_
- Un fois chargé, on peut écouter le morceau en tapant ``http://192.168.4.1/sd/slow.mp3`` ``middle.mp3`` ``fast.mp3``

#### Divers
La console d'administration permet également
- de contrôler l'état de charge de la batterie
- d'afficher le rythme actuel:  _slow_, _middle_ ou _fast_
- d'afficher le nombre de pas effectués
- d'afficher le QR pour se connecter au WiFi
- d'écouter le fichier ``slow.mp3`` ``middle.mp3`` ``fast.mp3``
- de quitter le mode ``administartion`` 