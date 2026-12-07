
// ldp x ; loads function param 00 xx xx
// lin n ; load inmmediate      01 xx xx xx xx 
// add / sub / div / mul / ts   02 opr
// dup / drop / swap            03 xx
// fun f b n ; inits function   04 bf nn
// brk                          05
// drap n                       06 nn

#include "../../include/sweejix.h"
#include "../../include/jix.h"

static uint16_t read_u16(const uint8_t* p) {
    return (uint16_t)p[0]
         | ((uint16_t)p[1] << 8);
}

static int32_t read_i32(const uint8_t* p) {
    uint32_t n =
        (uint32_t)p[0] |
        ((uint32_t)p[1] << 8) |
        ((uint32_t)p[2] << 16) |
        ((uint32_t)p[3] << 24);

    int64_t signed_n = n <= INT32_MAX
        ? (int64_t)n
        : (int64_t)n - 0x100000000LL;

    return (int32_t)signed_n;
}

void sweejix_execute_context(JIX_VM* vm) {
    unsigned char opcode = vm->code[vm->pc];

    if (opcode == 0x00) {
        uint16_t psid = read_u16(&vm->code[vm->pc + 1]);
        vm->stack[vm->sp++] = vm->stack[vm->bp + psid];
        vm->pc += 3;
    } // ldp x
    else if (opcode == 0x01) {
        vm->stack[vm->sp++] = read_i32(&vm->code[vm->pc + 1]);
        vm->pc += 5;
    } // lin x
    else if (opcode == 0x02) {
        unsigned char opr = vm->code[vm->pc + 1];
        int32_t b = vm->stack[--vm->sp];
        int32_t a = vm->stack[--vm->sp];
        int32_t n = a;

        switch (opr) {
            case 0: n += b; break;
            case 1: n -= b; break;
            case 2: n *= b; break;
            case 3: n /= b; break;
            case 4: n &= b; break;
            case 5: n |= b; break;
            case 6: n ^= b; break;
            case 7: vm->f = n - b; break;
            default: break;
        }; if (opr != 7) 
            vm->stack[vm->sp++] = n; // Operation maker

        vm->pc += 2;
    } // built in math
    else if (opcode == 0x03) {
        unsigned char opr = vm->code[vm->pc + 1];

        if (opr == 0x00) {
            int32_t duper = vm->stack[vm->sp - 1];
            vm->stack[vm->sp++] = duper;
        } // dup
        else if (opr == 0x01) {
            vm->sp--;
        } // drop
        else if (opr == 0x02) {
            int32_t a = vm->stack[vm->sp - 1];
            int32_t b = vm->stack[vm->sp - 2];

            vm->stack[vm->sp - 1] = b;
            vm->stack[vm->sp - 2] = a;
        } // swap

        vm->pc += 2;
    } // operations of stack
    else if (opcode == 0x04) {
        uint32_t sp_end_frame = vm->sp;
        uint32_t new_bp = (sp_end_frame - 1 /* fun addr */) - vm->code[vm->pc + 2];

        char psr[] = {
            1,
            vm->f == 0,
            vm->f < 0,
            vm->f > 0,
            0,0,0,0,
            0,0,0,0,0,0,0,0
        };

        if (psr[vm->code[vm->pc + 1] & 0xF]) {
            if (vm->code[vm->pc + 1] & 0xF0) {
                vm->stack[vm->sp++] = vm->bp;
                vm->bp = new_bp;
                vm->stack[vm->sp++] = vm->pc;
            } // if branch
            vm->pc = vm->stack[sp_end_frame];
        } // If flag is trigged
        else {
            vm->pc += 3;
        }
    } // fn flags brflag params
    else if (opcode == 0x05) {
        vm->pc = vm->stack[--vm->sp];
        vm->bp = vm->stack[--vm->sp];
        vm->pc += 3;
    } // Return Break
    else if (opcode == 0x06) {
        vm->sp -= vm->code[vm->pc + 1];
        vm->pc += 2;
    }
}