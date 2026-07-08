# Documentation for Adafruit Feather RP2040
### Used in the steering wheel

Open feather.ino in Arduino IDE.

Inside Arduino go to File -> Preferences: scroll to Additional boards manager URLs and add this link in.

```https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json```

If you have another URL already there, split them with a comma (`,`)

Go to Tools > Board > Boards Manager and in Boards Manager, search for RP2040. Install **Raspberry Pi Pico/RP2040/RP2350 by Earle F Philhower, III**

Go to Tools > Board > Raspberry Pi/Pico/RP2040/RP2350 and choose Adafruit Feather RP2040 CAN

In the sidebar on the left, go to Library Manager and search for `Adafruit MCP2515`. Click install and choose install all.

After installing click on the tick at the top left to verify the code compiles correctly.

Adafruit Feather should use  CS_PIN 19, you can check the expected pin by looking on the bottom of the board.

This 
[Adafruit Feather Guide](https://learn.adafruit.com/adafruit-rp2040-can-bus-feather)
should have everything else you need for using the feather.

[Feather Setup in Arduino IDE](https://learn.adafruit.com/adafruit-rp2040-can-bus-feather/arduino-ide-setup) if you need help setting it up.

use led_finder to find led's.

use button_finder to find buttons/switches.