# ESP32-C6 Super Mini Wi-Fi Switch  
  
This repository contains the initial setup for a Matter-capable Wi‑Fi wall switch using the Super Mini ESP32‑C6 board. The device controls a dumb LED light via a relay and exposes an On/Off Light device to Matter controllers.  
  
## Hardware Overview  
- **Board:** Super Mini ESP32‑C6 (Wi‑Fi + BLE, Matter-ready)  
- **Relay GPIO:** GPIO18 (avoid GPIO8/9/15/20/21)  
- **Relay Type:** choose an SSR (silent) or mechanical relay. For mechanical modules, note if the input is active‑LOW.  
- **Power:** use an isolated 5 V supply (e.g., HLK-PM01) and ensure proper AC/LV isolation with fuses and creepage distances.  
  
## Wiring (220 V AC)  
- **AC live** → Relay COM → Relay NO → LED → AC neutral.  
- **ESP32‑C6 GPIO18** → Relay IN  
- **ESP32‑C6 GND** → Relay GND  
- **Relay VCC** → 5 V from isolated supply  
  
## Firmware Notes  
This project is based on the `esp-matter` example for `light`. Set these menuconfig options:  
- `CONFIG_OPENTHREAD_ENABLED = n`  
- `CONFIG_ENABLE_WIFI_STATION = y`  
- `CONFIG_USE_MINIMAL_MDNS = y`  
  
In your driver code, map the Matter On/Off state to the relay:  
```c  
#define RELAY_GPIO 18  
  
void app_driver_light_set(bool on)  
{  
    // For active-low relay, invert the logic:  
    gpio_set_level(RELAY_GPIO, on ? 0 : 1);  
}  
```  
  
After flashing with `idf.py flash monitor`, the device prints a Matter QR code and setup code for commissioning. Pair it with a Matter controller (e.g., SmartThings Station).
