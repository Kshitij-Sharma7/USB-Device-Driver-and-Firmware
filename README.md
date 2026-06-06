# Linux USB Device Driver and Firmware for Teensy 3.0

This repository showcases the development of a custom USB device using the Teensy 3.0 Development Board. It includes the custom firmware for the device, a Linux kernel module (USB device driver) to communicate with it, and a user-space application that utilizes the device as an interactive audio spectrum visualizer.

## 📖 Theory

### USB Architecture and Topology
USB (Universal Serial Bus) is a tree-based topology where the Host Controller serves as the root node. Hubs can extend the number of ports, accommodating up to 127 devices across a maximum of 7 tiers. 

### USB Descriptors
Every USB device conveys its capabilities to the host through a hierarchy of descriptors:
*   **Device Descriptor:** Contains general information like Vendor ID (VID), Product ID (PID), and the supported USB version.
*   **Configuration Descriptor:** Details power requirements and the number of interfaces.
*   **Interface Descriptor:** Groups endpoints into a single functional feature.
*   **Endpoint Descriptor:** Defines data sources or sinks (IN/OUT directions), transfer types, and maximum packet sizes. Endpoint ZERO is the default control pipe used for configuration.

### Data Transfer Types
*   **Control Transfers:** Short, lossless commands for device configuration and status.
*   **Bulk Transfers:** Reliable, high-bandwidth transfers for large amounts of data.
*   **Interrupt Transfers:** Periodic, low-latency polling.
*   **Isochronous Transfers:** High-bandwidth, guaranteed-rate transfers without error correction (ideal for audio/video).

### Linux USB Driver Stack
The Linux USB subsystem is divided into three layers:
1.  **USB Host Controller Drivers (OHCI, UHCI, EHCI, XHCI):** Bridge between the hardware bus and the USB device.
2.  **USB Core:** Provides an API for both host controller and device drivers, handling the heavy lifting of device enumeration.
3.  **USB Device Drivers:** The custom kernel modules that implement functionality for specific devices.

User-space applications interact with kernel-space device drivers via virtual file systems such as `sysfs`. By creating attributes in `sysfs` (e.g., `/sys/bus/usb/drivers/teensy/`), user applications can communicate with the device by simply reading from or writing to files using standard I/O.

---

## 🛠️ Hardware Setup

*   **Teensy 3.0 Development Board** (ARM Cortex-M4 @ 48MHz)
*   **Custom Circuit:**
    *   3 LEDs (Red, Yellow, Green) for visualization.
    *   1 Push Button to pause/play music.
    *   1 Potentiometer to control volume.
    *   Appropriate resistors (pull-ups for the switch, current-limiting for LEDs).

<p align="center">
  <img src="results/Screenshot 2026-06-07 001142.png" width="80%" />
</p>

---

## 🚀 Setup and Run Instructions

### 1. Firmware Installation
The firmware is developed using the Arduino IDE with Teensyduino.
1.  Configure the USB descriptors (`usb_desc.h`, `usb_desc.c`) to define the device as a vendor-specific class (`0xFF`).
2.  Define the vendor-specific requests in `wiring.h` and implement the `read_cmd` and `write_cmd` functions to interact with the device's hardware (LEDs, Button, Potentiometer).
3.  Compile and upload the firmware to the Teensy 3.0 board using the Arduino IDE.

### 2. Linux Device Driver Module
The kernel module maps the USB vendor-specific control requests to `sysfs` attributes.
1.  Navigate to the `driver/` directory.
2.  Compile the driver using `make`.
3.  Insert the kernel module:
    ```bash
    sudo insmod teensy.ko
    ```
4.  Verify the device is recognized by checking `dmesg` and ensuring the `sysfs` attributes (`red`, `yellow`, `green`, `button`, `pot`) are populated in `/sys/bus/usb/drivers/teensy/<device_address>/`.

### 3. Application Execution
The user-space application plays a WAV audio file and translates the audio frequencies to the LED visualizer on the Teensy.
1.  Navigate to the `application/` directory.
2.  Compile the application using `make`.
3.  Run the application, passing a WAV file as an argument:
    ```bash
    ./playback example.wav
    ```

---

## 📊 Expected Results

Here is a showcase of the project's working state across the different development phases:

### Hardware Testing (Section 8.4)
The base circuit functionality ensures that the microcontroller can properly read inputs and set output pins.
*   **Switch Control:** Pressing the switch successfully toggles the LEDs.
*   **Potentiometer Control:** Twisting the potentiometer dynamically adjusts the LED brightness or selection.

<p align="center">
  <img src="results/8.4.10.1.jpg" width="45%" />
  <img src="results/8.4.11.2.jpg" width="45%" />
</p>

### Firmware Testing (Section 8.6)
Using a bash script tool to communicate with the default control pipe.
*   The scripts (`led_test.sh` and `input_test.sh`) successfully send USB setup packets to the Teensy and toggle the LEDs or read the button state directly.

<p align="center">
  <img src="results/8.6.3.2.jpg" width="45%" />
  <img src="results/8.6.3.3.jpg" width="45%" />
</p>

### Driver Testing (Section 8.7)
Interacting directly with the Linux kernel module.
*   Writing values (0-255) to the `sysfs` attributes (e.g., `echo 255 > red`) directly controls the LED intensity. Reading from the `button` attribute returns the live physical state of the switch.

<p align="center">
  <img src="results/8.7.jpg" width="80%" />
</p>

### Final Application (Section 8.8)
The completed system in action.
*   **Audio Playback & Visualization:** The application analyzes the WAV file and maps frequency bands to the Red, Yellow, and Green LEDs, making them flash in sync with the music.
*   **Hardware Control:** The physical button pauses and resumes the playback, and the potentiometer scales the volume dynamically.

<p align="center">
  <img src="results/8.8.3.1.jpg" width="30%" />
  <img src="results/8.8.3.2.jpg" width="30%" />
  <img src="results/8.8.3.3.jpg" width="30%" />
</p>
