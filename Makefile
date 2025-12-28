# Makefile for 8051 Automatic Traffic Control System
# Compiler: SDCC (Small Device C Compiler)

# Project Name
PROJECT = traffic_control

# Compiler and Flags
CC = sdcc
CFLAGS = -mmcs51 --model-small

# Source Files
SOURCES = main.c lcd.c delay.c

# Object Files
OBJECTS = $(SOURCES:.c=.rel)

# Output Files
HEX = $(PROJECT).hex
IHX = $(PROJECT).ihx

# Default Target
all: $(HEX)

# Link object files to create Intel HEX file
$(IHX): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(IHX) $(OBJECTS)

# Compile C source files to object files
%.rel: %.c
	$(CC) $(CFLAGS) -c $<

# Convert IHX to HEX
$(HEX): $(IHX)
	@echo "Build complete: $(HEX)"
	@echo "Ready to flash to 8051 microcontroller"

# Clean build files
clean:
	rm -f *.rel *.lst *.map *.mem *.rst *.sym *.asm *.lk *.ihx *.hex

# Program to microcontroller (adjust for your programmer)
flash: $(HEX)
	@echo "Please use your programmer software to flash $(HEX)"
	@echo "Example: ec2drv -p $(HEX)"

# Help
help:
	@echo "Makefile for 8051 Traffic Control System"
	@echo ""
	@echo "Targets:"
	@echo "  all     - Build the project (default)"
	@echo "  clean   - Remove all build files"
	@echo "  flash   - Flash to microcontroller"
	@echo "  help    - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - SDCC compiler must be installed"
	@echo "  - Add SDCC to your PATH"

.PHONY: all clean flash help
