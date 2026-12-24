CXX = g++
CXXFLAGS = -std=c++17 -O2
ASM = nasm
ASMFLAGS = -f macho64

all: kernel_asm.o
	$(CXX) $(CXXFLAGS) main.cpp gps_mac.mm kernel_asm.o -o os_kernel

kernel_asm.o: kernel_asm.asm
	$(ASM) $(ASMFLAGS) kernel_asm.asm -o kernel_asm.o

clean:
	rm -f *.o os_kernel
