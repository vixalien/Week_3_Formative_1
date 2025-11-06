# Formative 3 - System Programming & Assembly

System-level programming, disassembly, assembly language, Python C extensions, and secure encryption.

## Projects

1. **ELF Disassembler** - Binary disassembly tool using objdump
2. **ATM System** - x86 Assembly ATM with modular procedures
3. **IoT Monitoring** - C extension with real-time Python dashboard
4. **Diary Encryption** - Shared library for encrypted diary management

## Build & Run

```bash
# Build all
make

# Build individual programs
make 1_elf_disassembler
make 2_atm
make 3_sensor_module
make 4_diary_manager

# Clean
make clean
```

## Features

### 1. ELF Disassembler (objdump integration)
- Accepts ELF executable path as argument
- Uses objdump to disassemble .text section
- Saves output to `<filename>_disassembly.txt`
- Validates file existence and readability
- Error handling for invalid ELF files

**Compile & Run:**
```bash
make 1_elf_disassembler
./1_elf_disassembler /bin/ls
cat ls_disassembly.txt
```

### 2. ATM System (x86 Assembly)
- Modular procedures for each function
- Initial balance: 1000 units
- Functions:
  - Check Balance - display current balance
  - Deposit - add funds with input validation
  - Withdraw - remove funds with insufficient balance check
  - Exit - terminate program
- Integer/string conversion routines
- Input validation and error messages

**Compile & Run:**
```bash
make 2_atm
./2_atm
```

### 3. IoT Monitoring (C Extension + Python)
- C extension simulates sensor readings every 2 seconds for 30 seconds
- Sensors: Temperature (20-30°C), Humidity (30-80%), Battery Level (50-100%)
- Python module fetches data from C extension
- Generates matplotlib graphs for all three sensors
- Saves visualization to iot_monitoring.png
- Statistics summary after monitoring

**Compile & Run:**
```bash
# Install Python packages (if needed)
pip3 install matplotlib setuptools

make 3_sensor_module
python3 3_monitor.py
# Graph updates in real-time and saves to iot_monitoring.png
```

### 4. Diary Encryption (Shared Library)
- Shared library (4_libcrypto.so) with encrypt/decrypt functions
- Symmetric key encryption (XOR cipher, key=4)
- Password-protected diary viewing (default: 1234)
- In-memory encrypted storage
- Features:
  - Add encrypted entries
  - View plaintext entries after password verification
  - Display encrypted memory in hex format
- Password input hidden with terminal control

**Compile & Run:**
```bash
make 4_diary_manager
LD_LIBRARY_PATH=. ./4_diary_manager
# Default password: 1234
```

## Implementation Details

- **1_elf_disassembler.c**: System calls to objdump, file validation, output formatting
- **2_atm.asm**: 32-bit x86 assembly with modular procedures and syscalls
- **3_sensor_module.c**: Python C API extension for sensor simulation
- **3_monitor.py**: matplotlib animation with real-time data fetching
- **3_setup.py**: Python extension build configuration
- **4_libcrypto.c/.h**: Encryption/decryption shared library
- **4_diary_manager.c**: CLI diary manager with memory storage

## Requirements

- C99 compiler (gcc)
- NASM assembler (32-bit support)
- Python 3.6+ with development headers
- matplotlib Python package
- objdump utility
- gcc-multilib (for 32-bit assembly)

## Setup

### Install dependencies (Ubuntu/Debian)
```bash
sudo apt-get install gcc nasm gcc-multilib python3-dev python3-pip
pip3 install matplotlib
```

### Build Python extension
```bash
make 3_sensor_module
```

### Run with shared library
```bash
LD_LIBRARY_PATH=. ./4_diary_manager
```

## Files Generated

- `*_disassembly.txt` - ELF disassembly output
- `sensor_module*.so` - Python C extension module
- `iot_monitoring.png` - IoT sensor graphs

## Architecture

- **Question 1**: C program with system() calls and file I/O
- **Question 2**: 32-bit x86 assembly (elf32) with Linux syscalls
- **Question 3**: Python/C integration using PyObject API
- **Question 4**: Shared library with dynamic linking
