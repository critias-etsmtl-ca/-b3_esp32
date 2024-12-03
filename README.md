B3 ESP32 Library
===========================

**Purpose**: This library allows you to enable the streaming of the live data  over wifi using [Lab Streamin Layer (LSL)](https://labstreaminglayer.org/#/) protocol.

**Note**: These instructions were based on  *ESP-IDF v4.4.8* installed on a Windows 10 PC. 
          This specific version is required to make the streaming Process Possible.

# **Setting Up the Environment**

Follow these steps to configure VS Code with PlatformIO for flashing the Teensy 4.1:

---

### **1. Install VS Code**
   Download and install VS Code:  
   [Download VS Code](https://code.visualstudio.com/docs/setup/windows)


---

### **2. Install and configure ESP-IDF**

**Note**: intil 2024-Sep, The LSL for ESP32S3 does not work with the latest versions of ESP-IDF. It has been tested multiple times without success in establishing a connection. Additionally, when using VS Code, ESP-IDF 4.4.8 witch is working with LSL is not accessible from the menu, so an alternative method is required to use this version.

#### Steps to Install ESP-IDF V4.4.8

a. **Download ESP-IDF V4.4.8**  
   Access the download link: [ESP-IDF V4.4.8](https://dl.espressif.com/dl/esp-idf/).

b. **Install ESP-IDF V4.4.8**  
   - Run the downloaded executable file.
   - Select your preferred language (e.g., English) and press OK.
   - Accept the agreement and continue by clicking "Next" repeatedly (do not change any settings).
   - Click "Install" to proceed with the installation.  
     ESP-IDF V4.4.8 will be installed in the following directory:  
     `C:\Espressif\frameworks\esp-idf-v4.4.8`.

c. **Configure ESP-IDF in VS Code**  
   - Open VS Code.
   - Click on the **ESPRESSIF** icon in the side panel.
   - Select **Configure ESP-IDF extension** and choose the **Express** option.
   - In the **Select ESP-IDF version** step, choose **Find ESP-IDF in your system**.
   - For **Enter ESP-IDF directory (IDF_PATH)**, input the path from the installation process:  
     `C:\Espressif\frameworks\esp-idf-v4.4.8`.
   - For ESP-IDF directory be sure that the pate is:
      'C:\<USERNAME>\.espressif' 
   - Click **Install** to finalize the configuration.

d. **Restart VS Code**  
   After completing the setup, close and reopen VS Code.

---

### **3. Install Git**  
This step is necessary only if you plan to use **GitLab** for this project.

1. **Download and Install Git**:  
   [Download Git](https://git-scm.com/downloads/win)
2. Follow the installation wizard and select the **default settings**.

---

### **4. Download the Project**

#### **A. Using GitLab**
a. **Access the Project Repository**:  
   [Project Repository](https://gitlab.critias.ca/critias_projects/ms/MS_Mohammed_Raki/b3_esp32)

b. **Clone the Repository Using VS Code**:
   - Go to the repository page.
   - Click on **Code** and select **HTTPS**.
   - In your browser, use the **Open with VS Code** option.
   - Choose a folder where you want to clone the project. Once selected, VS Code will provide the following options:
     - **Open**: Opens the project in the current window.
     - **Open in New Window**: Opens the project in a new VS Code window.
     - **Add to Workspace**: Adds the project to your existing workspace.

#### **B. Without GitLab**
a. **Access the Project Repository**:  
   [Project Repository](https://gitlab.critias.ca/critias_projects/ms/MS_Mohammed_Raki/b3_esp32)

b. **Download the Repository as a ZIP File**:
   - Go to the repository page.
   - Click **Code** and select **Download ZIP**.
   - Extract the ZIP file to your desired location.  

### **5. install the required driver**

**CP210x USB to UART Bridge VCP Drivers**: Once both of these components are installed, you can use the UART USB port of the ESP32 and connect it to a USB port of you PC. Windows may or may not install the drivers properly. 

You can verify in the windows peripheral manager that your board appears as a com port. If it's not, you need to follow these steps:
- Download the [CP210x Universal Windows Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers?tab=downloads) on the list
- Unzip those files in a folder
- Go to windows peripheral manager and make a right click on the proper device
- Choose the option to find it on your PC
- Navigate to the folder where you unzipped your files and click *Next*


# **Modify Parameters**

Modify the file *wifi_config.h* to indicate your wifi access point credential:

```cpp
#define _ESP_WIFI_SSID      "YourWifiSSID"
#define _ESP_WIFI_PASS      "YourWifiPSWD"
```

You can also modify the file *lsl_config.h* to change the device ID associated to your platform :

```cpp
#define	DEVICE_ID "9" 
```

# **Configuration and flashing**

 Before you can compile programs, you will need to tell the VS Code that you want to program for *ESP32-S3*. You can find a button on the bottom of VS Code *ESP-IDF: Set Espressif Target Device*(Chip pictogram), choose *esp32s3* and then *ESP32-S3 chip (via ESP-PROG)*.

If you haven't already, plug in the ESP32 of the B3 Platform to your computer using the micro USB cable. You can now select the proper COM port by pressing  the button *ESP-IDF: Select port to use* (Plug pictogram).

You can now build the project by pressing the button *ESP-IDF: Build Project* (Wrench pictogram)

And finally, you can upload your code by using the button *ESP-IDF: Flash Device*(Flash pictogram)

Your ESP32 should now be able to connect to the WIFI access point that you indicated in wifi_config.h. And if you start the MATLAB GUI you should be able to visualize the data of your platform.

 Have fun!


---






