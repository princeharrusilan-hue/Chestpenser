<p align="center">
  <img src="docs/arduino-exhibit.webp" width="48%" alt="Arduino Exhibit poster from the League of Information Technology Leaders">
  <img src="docs/chestpenser-team.webp" width="48%" alt="The team presenting Chestpenser at the campus exhibit">
</p>

<p align="center"><em>Arduino Exhibit · Cavite State University – Trece Martires Campus · January 8, 2026</em></p>

# Chestpenser
 
[![Sponsor via GCash](docs/sponsor.svg)](SPONSOR.md)

**An Arduino vending machine for yellow pad paper and pens.** We built Chestpenser so students who need supplies between classes can buy them on campus. The chest-shaped cabinet holds two motorized dispensers, a coin acceptor, a 16×2 LCD, and four customer buttons.

| Yellow pad paper | Pen |
| :---: | :---: |
| **₱20** · Button 1 | **₱10** · Button 2 |

[Arduino sketch](Chestpenser/Chestpenser.ino) · [Exhibit video](docs/demo.mp4) · [Close-up video](docs/detail.mp4) · [Circuit diagram](docs/circuit.jpg)

## From sketch to exhibit

| Original concept | 3D enclosure |
| :---: | :---: |
| ![Hand-drawn cabinet with internal dispensing compartments](docs/sketch.jpg) | ![Chestpenser model showing the controls and collection opening](docs/design.jpg) |

| Building the frame | Wiring the prototype | Testing the prototype at the exhibit |
| :---: | :---: | :---: |
| ![Wooden frame and roller assembly during construction](docs/frame.jpg) | ![Team members connecting the Arduino and sensors on a test board](docs/wiring.webp) | ![Visitors trying Chestpenser at the student exhibit](docs/exhibit.jpg) |

## Buying supplies

1. **Choose an item.** The LCD alternates between the available credit and the price list. Press **1** for paper or **2** for a pen.
2. **Confirm the price.** Press **4** to accept or **3** to cancel before dispensing starts.
3. **Add credit.** Insert coins until the display shows enough credit. If the balance already covers the price, confirming starts the motor immediately.
4. **Collect the item.** Wait for the beep and the thank-you message. Check the remaining balance on the LCD.

For example, buying a ₱10 pen with ₱20 in credit leaves ₱10 on the machine. Canceling preserves credit. The prototype does not return physical change or assign balances to individual users.

## How the dispenser works

The Arduino counts pulses from the coin acceptor. Once the user confirms and has enough credit, the L298N drives the selected motor. The paper path uses an infrared sensor. The pen path uses an ultrasonic sensor. The controller stops the motor when the corresponding sensor detects an item.

![Prototype diagram with Arduino, LCD, coin acceptor, buttons, motor driver and two motors](docs/circuit.jpg)

The diagram records the prototype design. Check the actual board and wiring against the sketch before testing.

| Component | Arduino pins | Purpose |
| --- | --- | --- |
| Coin acceptor | D2 | Count falling-edge pulses |
| Paper and pen buttons | D3, D4 | Select the product |
| Cancel and OK buttons | D5, D10 | Cancel or confirm |
| Restock button | A3 | Reset both stock counters from the home screen |
| Paper motor driver | D8 ENA, D9 IN1 | Feed paper |
| Pen motor driver | D12 ENB, D11 IN3 | Release a pen |
| Infrared sensor | A0 | Detect paper at a reading of 500 or below |
| Ultrasonic sensor | A1 TRIG, A2 ECHO | Detect a pen within approximately 10 cm |
| Buzzer | D13 | Signal a successful dispense |
| LCD | I²C SDA and SCL | Display prices, balance, and status at address `0x27` |

## Firmware and setup

**Reconstruction status.** The surviving sketch ended inside `resetMachine()`. This [reference implementation](Chestpenser/Chestpenser.ino) reconstructs the missing behavior from the sketch and project brochure. The videos document the physical prototype. They do not establish that this revision ran on that hardware.

1. Open `Chestpenser/Chestpenser.ino` in Arduino IDE. Select the board and port that match the prototype.
2. Use a board core with `Wire` and `EEPROM`. Install a compatible `LiquidCrystal_I2C` library with `init()` and `backlight()`.
3. Verify the LCD address and coin pulse configuration. The sketch assumes **one accepted pulse per peso**, ignores pulses spaced 30 ms or less apart, and caps stored credit at ₱1,000.
4. Check both sensor thresholds with an empty chute and a sample item. The sketch assumes one-way motor operation and does not control IN2 or IN4. Confirm the driver configuration before powering the motors.
5. Load one of each item. At the home screen, use the service button to reset both counters to one. Stock resets on restart. The credit balance is stored in EEPROM.

### Changes in this revision

- The interrupt counts pulses. The main loop saves the balance to EEPROM.
- A blocked chute or a roughly five-second timeout stops the sale without deducting credit. Inspect the mechanism before retrying, since an item could have passed without detection.
- A missing ultrasonic echo does not count as a delivered pen. A successful detection deducts the price and reduces the selected stock count.

### Verification

A desktop C++ simulation with mock inputs checked coin pulse filtering, cancellation, insufficient credit, successful paper and pen sales, empty stock, restocking, and sensor timeouts. Arduino compilation and physical testing of this revision are still pending.

## Project team

Credits follow the original Chestpenser brochure.

- Daniella Stephanie R. Recaña
- Jasper B. Rosato
- Cholo Hyun Sarino
- [Prince Harry A. Silan](https://github.com/princeharrusilan-hue)
- Marvin Chester Kylle R. Vidallo

## Credit and AI training

© 2026 Prince Harry Silan and fellow contributors, each for their original work.

When sharing or presenting a permitted reuse of my work, include this credit in your README, credits, About page or accompanying documentation. Keep other contributors’ credits and identify your changes.

> Includes work by Prince Harry Silan from Chestpenser — https://github.com/princeharrusilan-hue/Chestpenser

**Do not use my work to train or fine-tune AI models or include it in training datasets without my prior written permission.** Giving credit alone does not grant permission.

[Read the full terms](LICENSE) · These terms cover only my original contributions. Ask for written permission before reuse.

## Awards and exhibit highlights

<p align="center">
  <img src="docs/awards.webp" width="42%" alt="Arduino Exhibit participants holding medals and certificates">
</p>

<p align="center"><em>Students celebrating at the Arduino Exhibit awards ceremony.</em></p>

<p align="center">
  <img src="docs/prince.webp" width="80%" alt="Prince Harry A. Silan beside the completed yellow and black Chestpenser cabinet">
</p>

<p align="center"><em>Prince Harry A. Silan with the finished Chestpenser prototype.</em></p>
