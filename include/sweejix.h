#ifndef _SWEEJIX_
#define _SWEEJIX_
#include <stdint.h>

typedef struct {
    int32_t* stack;
    uint32_t stack_size;
    uint32_t sp;

    uint8_t* code;
    uint32_t code_size;
    uint32_t pc;

    uint32_t bp;
    int32_t f;
} JIX_VM;


void sweejix_execute_context(JIX_VM* vm);
#endif