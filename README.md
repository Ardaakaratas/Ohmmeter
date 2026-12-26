# LCD Ohmmeter 

A simple, solderless **Arduino Ohmmeter** that measures unknown resistor values using a voltage divider circuit and displays the result on a **16x2 I2C LCD** with a custom `Ω` symbol.

## Video

https://github.com/user-attachments/assets/308398b8-9d97-4b17-b7ec-b46e5b897bf2

## Features

- **No soldering required** — built completely on a breadboard with jumper wires.
- **Custom `Ω` character** rendered directly on the 16x2 LCD.
- **Auto unit formatting** — automatically switches between `Ω`, `kΩ`, and `MΩ`.
- **Noise filtering** — averages 20 analog readings for stable measurements.
- **Clean standby screen** — displays a clean waiting prompt (`Direnc Takiniz / Bekliyor...`) without any `Ohm` text when no resistor is inserted.
- **Supply-voltage independent** — calculates resistance directly from the ADC ratio so small USB 5V fluctuations do not skew the reading.
- **Serial Monitor output** — mirrors live readings at `9600` baud for easy debugging.

---

## Components Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| Arduino Uno (or Nano) | 1 | Any 5V AVR Arduino works |
| 16x2 LCD with I2C Backpack | 1 | 4-pin module (`GND`, `VCC`, `SDA`, `SCL`) |
| Reference Resistor (`R1`) | 1 | `330 Ω` used in this build *(changeable in code)* |
| Breadboard | 1 | Standard half or full-size |
| Jumper Wires | ~7 | Male-to-male and female-to-male |
| Unknown Resistor (`Rx`) | 1+ | The resistor you want to measure |

---

## Circuit Diagram

```text
Arduino 5V  ──▶ Breadboard (+) Rail ── [ R1 (330 Ω) ] ──┬── [ Rx (Unknown) ] ──▶ Breadboard (-) Rail ──▶ Arduino GND
                                                        │
                                                        └──▶ Arduino A0
```

### Step-by-Step Wiring

1. **Power the Breadboard Rails**
   - Connect Arduino **`5V`** → Breadboard **`+` (red)** rail.
   - Connect Arduino **`GND`** → Breadboard **`-` (blue)** rail.

2. **Connect the 4-Pin I2C LCD (Arduino Uno / Nano)**

   | LCD Pin | Connection |
   | :--- | :--- |
   | `GND` | Breadboard `-` (blue) rail |
   | `VCC` | Breadboard `+` (red) rail |
   | `SDA` | Arduino `A4` |
   | `SCL` | Arduino `A5` |

3. **Connect the Reference Resistor (`R1 = 330 Ω`)**
   - Plug one leg of `R1` into the Breadboard **`+` (red)** rail.
   - Plug the other leg of `R1` into an empty row on the breadboard (e.g. **Row 10**).
   - Connect a jumper wire from that **same row (Row 10)** to Arduino **`A0`**.

4. **Insert the Unknown Resistor (`Rx`) to Measure**
   - Plug one leg of `Rx` into that **same row (Row 10)** alongside `R1` and the `A0` jumper wire.
   - Plug the other leg of `Rx` into the Breadboard **`-` (blue)** rail.
   - *(Resistors are non-polarized, so orientation does not matter.)*

---

## How It Works

`R1` (known) and `Rx` (unknown) form a **voltage divider** between `5V` and `GND`. The midpoint voltage is read by Arduino's 10-bit ADC (`0`–`1023`) on pin `A0`:

$$V_{A0} = V_{in} \cdot \frac{R_x}{R_1 + R_x}$$

Because Arduino's ADC uses $V_{in}$ as its reference voltage by default, $V_{in}$ cancels out completely:

$$R_x = R_1 \cdot \frac{\text{ADC}}{1023 - \text{ADC}}$$

When no resistor is inserted, `A0` is pulled up to `5V` (`ADC ≈ 1023`), and the sketch displays the clean standby screen.

---

## Software Setup & Upload

1. Open **`arduino_ohmmeter/arduino_ohmmeter.ino`** in the **Arduino IDE**.
2. Open **Library Manager** and install **`LiquidCrystal I2C`** by *Frank de Brabander*.
3. *(Optional)* If you use a different reference resistor instead of `330 Ω`, update this line in the code:
   ```cpp
   const float R1 = 330.0; // Change to your reference resistor value in Ohms
   ```
4. Select your board (e.g. **Arduino Uno**) and USB **Port**, then click **Upload**.

---

## Troubleshooting & Accuracy Tips

- **Backlight is on, but no text appears:** Slowly turn the small blue potentiometer (contrast trimmer) on the back of the I2C module with a screwdriver.
- **Still no text:** Change the I2C address in the code from `0x27` to `0x3F` and re-upload.
- **Best accuracy range:** A single `330 Ω` reference resistor is most accurate between roughly **`50 Ω` and `3.3 kΩ`**. For higher resistances (e.g. `10 kΩ` – `100 kΩ`), swap `R1` to a `10 kΩ` resistor and update `const float R1 = 10000.0;`.
- **Precision tip:** Measure your reference resistor `R1` with a multimeter and enter its exact measured value in the code to eliminate resistor tolerance error.
