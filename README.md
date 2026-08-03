
<!-- Setup section -->

<h1>Setup</h1>

<p>
  Before cloning this project, I recommend installing and using the Arduino IDE for the easiest possible setup. <br>
  This will make installing the libraries and injecting the program much faster.
</p>

<h2>Required Arduino Libraries</h2>
<ul>
  <li><a href="https://docs.arduino.cc/libraries/preferences/#Compatibility">Preferences Library</a></li>
  <li><a href="https://github.com/adafruit/Adafruit-ST7735-Library/blob/master/Adafruit_ST7789.h">Adafruit ST7789 Library</a></li>
  <li><a href="https://github.com/adafruit/Adafruit-gfx-library">Adafruit GFX Library</a></li>
</ul>

<h2>Hardware</h2>
<ul>
  <li><a href="https://www.digikey.com/en/products/detail/seeed-technology-co-ltd/113991054/16652880"><strong>Seeed Esp32C3</strong></a></li>
  <li><a href="https://www.axiometa.io/products/d-pad?_pos=1&_sid=625893eb1&_ss=r"><strong>Axiometa d-pad button module</strong></a></li>
  <li><a href="https://www.axiometa.io/products/two-pad?_pos=1&_psq=two&_psid=579180b8f&_ss=e"><strong>Axiometa two-pad button module</strong></a></li>
  <li><a href="https://www.digikey.com/en/products/detail/adafruit-industries-llc/4311/10313914"><strong>Adafruit IPS TFT Display</strong></a></li>
</ul>

<h2>Circuit Path</h2>

<p>Pins in a row should be connected in parallel.</p>

| Chip | Display | D-pad | Two-pad |
| ---- | ------- | ----- | ------- |
| GND  |   GND   | GND   | GND     |
| 3v3  | VIN     | VIN   | VIN     |
| D10  | MOSI    |       |         |
| D8   | SCK     |       |         |
| D5   | D/C     |       |         |
| D4   | RST     |       |         |
| D3   | CS      |       |         |
| D2   |         | B2    |         |
| D1   |         | B1    |         |
| D0   |         |       | A       |
