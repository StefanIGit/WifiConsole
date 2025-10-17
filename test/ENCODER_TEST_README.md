# Rotary Encoder Test Program

This is a dedicated test program to verify that your 5-pin rotary encoder is working correctly with your LOLIN32 Lite board.

## What This Test Does

- **Turn encoder left/right**: Increments/decrements a counter
- **Push encoder button**: Resets counter to 0
- **Display**: Shows current counter value and pin states
- **Serial output**: Prints encoder movements and direction

## Hardware Setup

Connect your 5-pin encoder exactly as configured:

```
5-Pin Rotary Encoder     →    LOLIN32 Lite
──────────────────────────────────────────
SW (Switch/Button)       →    GPIO14
GND                      →    GND
A (Rotation Signal)      →    GPIO12
GND                      →    GND
B (Rotation Signal)      →    GPIO13

OLED Display            →    LOLIN32 Lite
──────────────────────────────────────────
VCC                     →    3.3V
GND                     →    GND
SDA                     →    GPIO23
SCL                     →    GPIO19
```

## How to Run the Test

### Option 1: Manual Switch
```bash
# Backup your current main program
mv src/main.cpp src/main_backup.cpp-off

# Copy test program to main
cp test/test_encoder.cpp src/main.cpp

# Build and upload
~/.platformio/penv/bin/pio run --target upload

# Monitor output
~/.platformio/penv/bin/pio device monitor
```

### Option 2: Using the Switch Script
```bash
# Switch to test mode
./switch_program.sh test

# Build and upload
~/.platformio/penv/bin/pio run --target upload

# Monitor output
~/.platformio/penv/bin/pio device monitor

# Switch back to main program when done
./switch_program.sh main
```

## Expected Behavior

### Display Output:
- **Title**: "Encoder Test"
- **Large Counter**: Current count value
- **Instructions**: "Turn: +/- Push: Reset"
- **Pin States**: Shows current state of A, B, SW pins (for debugging)

### Serial Output:
```
=== Rotary Encoder Test Program ===
Setup complete. Test your encoder:
- Turn left/right to change counter
- Push to reset counter

Encoder: CW, Count: 1
Encoder: CW, Count: 2
Encoder: CCW, Count: 1
Button pressed - Counter reset!
```

## Troubleshooting

### If encoder doesn't respond:
1. **Check connections**: Verify all pins are connected correctly
2. **Check pull-ups**: The test uses internal pull-ups, but external 10kΩ pull-ups to 3.3V might help
3. **Check pin states**: The display shows current pin states (A, B, SW)

### If direction is reversed:
- Swap the A and B pin connections (GPIO12 ↔ GPIO13)

### If button doesn't work:
- Check SW pin connection to GPIO14
- Try pressing and holding for a moment

### If display doesn't work:
- Verify I2C connections (SDA→GPIO23, SCL→GPIO19)
- Check display power (3.3V and GND)

## What the Test Reveals

This test will help identify:
- ✅ **Encoder rotation detection**: Counter should change when turning
- ✅ **Direction detection**: CW should increment, CCW should decrement
- ✅ **Button functionality**: Push should reset counter
- ✅ **Pin states**: Debug info shows if pins are reading correctly
- ✅ **Display communication**: Verifies OLED and I2C are working

## After Testing

Once you've verified the encoder works correctly:

```bash
# Restore your main program
./switch_program.sh main

# Or manually:
mv src/main_backup.cpp-off src/main.cpp
```

If the test reveals issues, we can adjust the pin configuration or add hardware pull-ups before modifying the main WifiConsole code.