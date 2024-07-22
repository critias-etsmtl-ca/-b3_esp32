B3 ESP32 Library
===========================

**Purpose**: This library allows you to enable the streaming of the live data  over wifi using [Lab Streamin Layer (LSL)](https://labstreaminglayer.org/#/) protocol.

**Note**: These instructions were based on  *Visual Studio Code 1.90.0* and *ESP-IDF v4.4.8* installed on a Windows 10 PC. If you have different versions of either of these or have downloaded different versions, the program may or may not function as expected. For exemple, *ESP-IDF v5.2.2* isn't working properly with that code.

Requirements
------------

**Visual Studio  Code**:  We are using visual studio code to program our ESP32, you need to download and install the latest version of [Visual Studio Code](https://code.visualstudio.com/download). 

**ESP-IDF v4.4.8**: Once VS Code is installed, you need to install *ESP-IDF* Extension of VS Code :
- Open the *Extensions* button on top left of VS Code window or do (Ctrl+Shift+X)
- Search for *ESP-IDF* in the search bar
- Click on *Install* 
- You can now select the *EXPRESS* setup mode on the ESP-IDF Setup page
- Select the ESP-IDF version **v4.4.8(release version)**

**CP210x USB to UART Bridge VCP Drivers**: Once both of these components are installed, you can use the UART USB port of the ESP32 and connect it to a USB port of you PC. Windows may or may not install the drivers properly. 

You can verify in the windows peripheral manager that your board appears as a com port. If it's not, you need to follow these steps:
- Download the [CP210x Universal Windows Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers?tab=downloads) on the list
- Unzip those files in a folder
- Go to windows peripheral manager and make a right click on the proper device
- Choose the option to find it on your PC
- Navigate to the folder where you unzipped your files and click *Next*

Accessing B3_ESP32 code
------------

**Know GitHub?**:  If you know GitHub, go ahead and fork this repo and clone it to your local computer.  

**Don't Know GitHub?**: If you don't know GitHub, no problem!  You can download this library as a ZIP file.  Click on the blue  button that says "Code".  You can then select "Download source code Zip".  Once the download is complete, I'd unzip the files and put them where you want on your computer. 


Programming your ESP32
------------------

Open or restart the VS Code and open the folder B3_ESP32.

Modify the file *wifi_config.h* to indicate your wifi access point credential:

```cpp
#define _ESP_WIFI_SSID      "YourWifiSSID"
#define _ESP_WIFI_PASS      "YourWifiPSWD"
```

You can also modify the file *lsl_config.h* to change the device ID associated to your platform :

```cpp
#define	DEVICE_ID "9" 
```

 Before you can compile programs, you will need to tell the VS Code that you want to program for *ESP32-S3*. You can find a button on the bottom of VS Code *ESP-IDF: Set Espressif Target Device*(Chip pictogram), choose *esp32s3* and then *ESP32-S3 chip (via ESP-PROG)*.

If you haven't already, plug in the ESP32 of the B3 Platform to your computer using the micro USB cable. You can now select the proper COM port by pressing  the button *ESP-IDF: Select port to use* (Plug pictogram).

You can now build the project by pressing the button *ESP-IDF: Build Project* (Wrench pictogram)

And finally, you can upload your code by using the button *ESP-IDF: Flash Device*(Flash pictogram)

Your ESP32 should now be able to connect to the WIFI access point that you indicated in wifi_config.h. And if you start the MATLAB GUI you should be able to visualize the data of your platform.

 Have fun!


---






