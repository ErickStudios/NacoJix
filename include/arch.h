
#ifndef ID_ARCH_X86
#define ID_ARCH_X86 0x80386
#define ID_RISCV32 0x415CB

typedef enum {
    X86_386 =  ID_ARCH_X86,
    RISCV_32 = ID_RISCV32,
} ArchDescriptor;

extern ArchDescriptor* globalIdentifiedArch;

#endif