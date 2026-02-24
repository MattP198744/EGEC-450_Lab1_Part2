# HD44780 LCD Driver Configuration for STM32F0

## Overview
This HD44780 LCD driver has been configured for STM32F0 microcontroller using HAL (Hardware Abstraction Layer) functions. The driver operates in 4-bit mode to minimize GPIO usage.

## Hardware Connections

### LCD Pin Connections
The LCD should be connected to your STM32F0 as follows:

| LCD Pin | Function | STM32F0 Pin | Description |
|---------|----------|-------------|-------------|
| VSS     | Ground   | GND         | Ground connection |
| VDD     | Power    | 3.3V        | Power supply |
| V0      | Contrast | Potentiometer | Contrast adjustment (connect to middle pin of 10kΩ pot) |
| RS      | Register Select | PB0 (GPIO_PIN_0) | Command/Data selection |
| EN      | Enable   | PB1 (GPIO_PIN_1) | Enable signal |
| D4      | Data 4   | PA4 (GPIO_PIN_4) | Data bit 4 |
| D5      | Data 5   | PA5 (GPIO_PIN_5) | Data bit 5 |
| D6      | Data 6   | PA6 (GPIO_PIN_6) | Data bit 6 |
| D7      | Data 7   | PA7 (GPIO_PIN_7) | Data bit 7 |
| A       | Backlight+ | 3.3V (through 220Ω resistor) | Backlight positive |
| K       | Backlight- | GND | Backlight negative |

**Note:** Pins D0-D3 are not connected when using 4-bit mode.

## Key Features

### 1. 4-bit Communication Mode
- Uses only 6 GPIO pins instead of 11
- Data is sent in two 4-bit nibbles (upper then lower)
- More efficient for microcontrollers with limited GPIO

### 2. Proper HD44780 Initialization Sequence
The driver follows the standard HD44780 initialization:
1. Power-on delay (50ms)
2. Initial 8-bit mode commands
3. Switch to 4-bit mode
4. Configure display parameters
5. Clear display and set entry mode

### 3. Standard LCD Functions
- `LCD_Init()` - Initialize the LCD
- `LCD_Clear()` - Clear the display
- `LCD_SetCursor(row, col)` - Set cursor position
- `LCD_WriteChar(char)` - Write a single character
- `LCD_WriteString(string)` - Write a string

## Usage Example

```c
#include "LCD.h"

int main(void) {
    // Initialize system
    HAL_Init();
    SystemClock_Config();
    
    // Initialize LCD
    LCD_Init();
    
    // Display text
    LCD_Clear();
    LCD_SetCursor(0, 0);  // First line, first column
    LCD_WriteString("Hello World!");
    LCD_SetCursor(1, 0);  // Second line, first column
    LCD_WriteString("STM32F0 LCD");
    
    while(1) {
        // Your main application code
    }
}
```

## Timing Considerations

The driver includes proper timing delays:
- **Power-on delay**: 50ms
- **Initialization delays**: 5ms, 160μs
- **Command delay**: 50μs
- **Character delay**: 50μs
- **Clear display delay**: 2ms

## Customization

### Pin Configuration
To change pin assignments, modify the definitions in `LCD.h`:

```c
// Change these according to your hardware connections
#define LCD_DATA_PORT           GPIOA
#define LCD_DATA_PINS           (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define LCD_CONTROL_PORT        GPIOB
#define LCD_RS_PIN              GPIO_PIN_0
#define LCD_EN_PIN              GPIO_PIN_1
```

### Display Configuration
The LCD is configured for:
- 4-bit mode
- 2 lines
- 5x8 dot character font
- Cursor increment (left to right)
- Display on, cursor off, blink off

## Troubleshooting

### Common Issues
1. **Nothing displayed**: Check power connections and contrast adjustment
2. **Garbled text**: Verify data pin connections (PA4-PA7)
3. **No response**: Check control pins (PB0, PB1) and enable signal
4. **Timing issues**: Ensure system clock is properly configured

### Debug Tips
- Use an oscilloscope to verify signal timing
- Check that GPIO clocks are enabled
- Verify pin mode configuration (output, push-pull)
- Ensure proper initialization sequence

## Files Modified/Created
- `Core/Inc/LCD.h` - Header file with definitions and prototypes
- `Core/Src/LCD.c` - LCD driver implementation
- `Core/Src/main.c` - Updated with proper includes and example usage
- `CMakeLists.txt` - Updated to include LCD.c in build

The driver is now ready for use with standard HD44780-compatible LCD displays!