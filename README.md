Arduino IDE by default does not detect your nice!nano board. Fortunately, only a few steps are required to get it functional.
selimmeric has a simple and detailed guide as to how:
https://github.com/selimmeric/Adafruit_nRF52_Arduino_Nice-NanoV2

I'll show step-by-step here anyways, as it took myself some friction to learn as well.

1. Upon a fresh install of Arduino IDE, look at the top left corner. Go to "File" > "Preferences"
On the last option, there should be "Additional boards manager URL". There should also be a button to the right, which looks confusingly like a copy action button, click on it.

You should be prompted with a window. Add the two following lines in:

https://adafruit.github.io/arduino-board-index/package_adafruit_index.json

https://raw.githubusercontent.com/pdcook/nRFMicro-Arduino-Core/main/package_nRFMicro_index.json

Click Ok, then Ok again.

2. Connect your nice!nano board.

On your left sidebar, on the 2nd icon that looks like a sim card, click it to reveal BOARDS MANAGER.
Install the following two boards:
Arduino nRF52 Boards by Arduino
Adafruit nRF52 by Adafruit

3. On the top of Arduino IDE, you shall see a dropdown menu for configurating your board type. Here, hopefully you'd have the option to select "Adafruit feather nRF52840 Express", also select your COM port, for which there should only be one option.

If all goes well, you should be able to start coding now :)
Just don't forget to always click the "Upload" button to update your code onto your board!
