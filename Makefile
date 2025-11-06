CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
ASM = nasm
LD = ld
ASMFLAGS = -f elf32
LDFLAGS = -m elf_i386

all: 1_elf_disassembler 2_atm 4_diary_manager 4_libcrypto.so

1_elf_disassembler: 1_elf_disassembler.c
	$(CC) $(CFLAGS) -o 1_elf_disassembler 1_elf_disassembler.c

2_atm: 2_atm.o
	$(LD) $(LDFLAGS) -o 2_atm 2_atm.o

2_atm.o: 2_atm.asm
	$(ASM) $(ASMFLAGS) 2_atm.asm -o 2_atm.o

4_libcrypto.so: 4_libcrypto.c 4_libcrypto.h
	$(CC) $(CFLAGS) -fPIC -shared -o 4_libcrypto.so 4_libcrypto.c

4_diary_manager: 4_diary_manager.c 4_libcrypto.so
	$(CC) $(CFLAGS) -o 4_diary_manager 4_diary_manager.c 4_libcrypto.so

3_sensor_module:
	python3 3_setup.py build_ext --inplace

clean:
	rm -f 1_elf_disassembler \
	      2_atm 2_atm.o \
	      4_diary_manager 4_libcrypto.so \
	      *_disassembly.txt \
	      sensor_module*.so \
	      iot_monitoring.png
	rm -rf build/

.PHONY: all clean 3_sensor_module
