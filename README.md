# Automatic Traffic Control System - 8051 Microcontroller

An intelligent traffic light control system implemented using the 8051 microcontroller with LCD display and precise timing control.

## 🚦 Features

- **Automated Traffic Control**: 6-phase traffic light sequencing
- **LCD Display**: Real-time status display with countdown timer
- **Safety Clearance**: All-red phase between transitions
- **Configurable Timing**: Easy to modify green, yellow, and red light durations
- **Professional Code**: Well-documented with clear structure

## 📋 Hardware Requirements

### Components
- 8051 Microcontroller (AT89C51/AT89S52)
- 16x2 LCD Display
- 6 LEDs (2 Red, 2 Yellow, 2 Green)
- 6 Current Limiting Resistors (220Ω)
- Crystal Oscillator (11.0592 MHz)
- 2 Ceramic Capacitors (22pF)
- Power Supply (5V)
- Breadboard and Connecting Wires

### Circuit Connections

#### Traffic Lights (Port 1)
```
P1.0 → North-South Red LED
P1.1 → North-South Yellow LED
P1.2 → North-South Green LED
P1.3 → East-West Red LED
P1.4 → East-West Yellow LED
P1.5 → East-West Green LED
```

#### LCD Display
```
Port 2 (P2.0-P2.7) → LCD Data Lines (D0-D7)
P3.0 → LCD RS (Register Select)
P3.1 → LCD RW (Read/Write)
P3.2 → LCD EN (Enable)
```

#### Power and Ground
```
VCC (Pin 40) → +5V
GND (Pin 20) → Ground
XTAL1 (Pin 19) → Crystal Oscillator
XTAL2 (Pin 18) → Crystal Oscillator
```

## 🛠️ Software Requirements

### Compiler
- **SDCC** (Small Device C Compiler) - Free and open source
  - Download: http://sdcc.sourceforge.net/
  - Installation: 
    ```bash
    # Windows: Download installer from website
    # Linux: sudo apt-get install sdcc
    ```

### Alternative Compilers
- Keil µVision (Commercial)
- IAR Embedded Workbench (Commercial)

### Programming Tools
- EC2/EC3 Programmer
- USB ASP Programmer
- Any compatible 8051 programmer

## 📚 Project Structure

```
automatic-traffic-control-system/
├── main.c          # Main program with traffic control logic
├── lcd.c           # LCD driver implementation
├── lcd.h           # LCD driver header
├── delay.c         # Delay function implementation
├── delay.h         # Delay function header
├── Makefile        # Build configuration
└── README.md       # This file
```

## 🚀 Building the Project

### Using Makefile (Recommended)

1. **Build the project**:
   ```bash
   make
   ```

2. **Clean build files**:
   ```bash
   make clean
   ```

3. **View help**:
   ```bash
   make help
   ```

### Manual Compilation with SDCC

```bash
# Compile source files
sdcc -mmcs51 --model-small -c main.c
sdcc -mmcs51 --model-small -c lcd.c
sdcc -mmcs51 --model-small -c delay.c

# Link object files
sdcc -mmcs51 --model-small -o traffic_control.ihx main.rel lcd.rel delay.rel
```

The output file `traffic_control.hex` can be flashed to the microcontroller.

## 📤 Flashing to Microcontroller

1. Connect your programmer to the 8051 microcontroller
2. Use your programmer software to flash the HEX file:
   ```bash
   # Example for EC2 programmer
   ec2drv -p traffic_control.hex
   
   # Example for USB ASP
   avrdude -c usbasp -p at89s52 -U flash:w:traffic_control.hex
   ```

## ⚙️ Configuration

### Timing Settings
Edit the timing constants in `main.c`:

```c
#define GREEN_TIME   15  // Green light duration (seconds)
#define YELLOW_TIME  3   // Yellow light duration (seconds)
#define ALL_RED_TIME 2   // Safety clearance time (seconds)
```

### Crystal Frequency
If using a different crystal frequency, adjust the delay functions in `delay.c`.

## 🔄 Traffic Light Sequence

The system operates in a 6-phase cycle:

1. **Phase 1**: North-South GREEN, East-West RED (15s)
2. **Phase 2**: North-South YELLOW, East-West RED (3s)
3. **Phase 3**: ALL RED - Safety clearance (2s)
4. **Phase 4**: East-West GREEN, North-South RED (15s)
5. **Phase 5**: East-West YELLOW, North-South RED (3s)
6. **Phase 6**: ALL RED - Safety clearance (2s)

Then the cycle repeats.

## 📺 LCD Display Format

```
Row 1: N-S: GREEN   
Row 2: E-W: RED     15s
```

The display shows:
- Current status of both traffic directions
- Countdown timer in seconds

## 🐛 Troubleshooting

### LCD Not Displaying
- Check all LCD connections
- Verify contrast adjustment (potentiometer)
- Ensure power supply is 5V

### LEDs Not Working
- Check current limiting resistors
- Verify Port 1 connections
- Test LEDs individually

### Timing Issues
- Verify crystal oscillator frequency
- Check capacitor values (22pF)
- Adjust delay functions if needed

### Compilation Errors
- Ensure SDCC is in PATH
- Check for syntax errors in code
- Verify all header files are present

## 📈 Future Enhancements

- [ ] Add pedestrian crossing button
- [ ] Implement emergency vehicle override
- [ ] Add night mode with blinking yellow
- [ ] Include traffic density sensors
- [ ] Add wireless control via Bluetooth/RF
- [ ] Implement multiple intersection coordination

## 📝 License

This project is open source and available for educational purposes.

## 👨‍💻 Author

Created for embedded systems learning and development.

## 🤝 Contributing

Feel free to fork this project and submit improvements!

## 📞 Support

For questions or issues:
- Check the troubleshooting section
- Review the code comments
- Verify hardware connections

---

**Happy Coding! 🚦**
