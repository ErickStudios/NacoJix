#include "stdint.h"

// ldp x ; loads function param 00 xx xx
// lin n ; load inmmediate      01 xx xx xx xx 
// add / sub / div / mul / ts   02 opr
// dup / drop / swap            03 xx
// fun f b n ; inits function   04 bf nn
// brk                          05
// dar n                        06 nn

typedef struct {
    uint8_t opcode;
    uint8_t operand;
} Instruction;

static int strcmp(const char* str1, const char* str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }

    return (unsigned char)*str1 - (unsigned char)*str2;
}

Instruction memoramicIdentific(const char* me) {
    if (!me) return (Instruction){0xFF, 0xFF};

    if (!strcmp(me, "ldp")) return (Instruction){0x00, 255};
    if (!strcmp(me, "lin")) return (Instruction){0x01, 255};

    if (!strcmp(me, "add")) return (Instruction){0x02, 0};
    if (!strcmp(me, "sub")) return (Instruction){0x02, 1};
    if (!strcmp(me, "div")) return (Instruction){0x02, 2};
    if (!strcmp(me, "mul")) return (Instruction){0x02, 3};
    if (!strcmp(me, "tes")) return (Instruction){0x02, 4};

    if (!strcmp(me, "dup")) return (Instruction){0x03, 0};
    if (!strcmp(me, "drp")) return (Instruction){0x03, 1};
    if (!strcmp(me, "swp")) return (Instruction){0x03, 2};

    if (!strcmp(me, "fun"))  return (Instruction){0x04, 255};
    if (!strcmp(me, "brk"))  return (Instruction){0x05, 255};
    if (!strcmp(me, "dar"))  return (Instruction){0x06, 255};

    return (Instruction){0xFF, 0xFF};
}

inline static int8_t isSpace(char c) {
    return (c == ' ' || c == '\t');
}

static int32_t hexValue(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';

    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;

    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;

    return -1;
}

int32_t sweejix_encode_instruction(char* line, char* out) {
    while (isSpace(*line))
        line++;

    if (*line == '#') return -1;
    Instruction id = memoramicIdentific(line);
    line+=3;
    while (isSpace(*line))
        line++;

    struct psi {
        enum lenof {
            lenof_byte,     // 1 byte
            lenof_halfword, // 2 bytes
            lenof_word      // 4 bytes
        } lenof;
        int32_t val;
    } Params[10] = {};
    int32_t ParamIndex = 0;
    while (*line) {
        if (*line == '#') break;

        enum lenof l;
        char i = *line++;
        
        if (ParamIndex >= 10)
            return -1;

        if (i == 'b') l = lenof_byte;
        else if (i == 'm') l = lenof_halfword;
        else if (i == 'w') l = lenof_word;

        int32_t x = 0;
        if (*line == 'x') {
            line++;
            char start = *line;
            if (start == '-') line++;

            int32_t digit;

            while ((digit = hexValue(*line)) >= 0) {
                x = (x * 16) + digit;
                line++;
            }

            if (start == '-') 
            x = -x;
        }
        else {
            char start = *line;
            if (start == '-') line++;

            while (*line >= '0' && *line <= '9') {
                x = (x * 10) + ((*line++) - '0');
            }

            if (start == '-') 
            x = -x;
        }

        Params[ParamIndex].val = x;
        Params[ParamIndex].lenof = l;
        ParamIndex++;

        while (isSpace(*line))
            line++;
    }

    int32_t indOut = 0;
    out[indOut++] = id.opcode;
    if (id.operand != 255) out[indOut++] = id.operand;

    for (int32_t pid = 0; pid < ParamIndex; pid++) {
        struct psi* x = &Params[pid];
        
        if (x->lenof == lenof_byte) {
            out[indOut++] = (char)(x->val & 0xFF);
        }
        else if (x->lenof == lenof_halfword) {
            out[indOut++] = (char)(x->val & 0xFF);
            out[indOut++] = (char)((x->val >> 8) & 0xFF);
        }
        else if (x->lenof == lenof_word) {
            out[indOut++] = (char)(x->val & 0xFF);
            out[indOut++] = (char)((x->val >> 8) & 0xFF);
            out[indOut++] = (char)((x->val >> 16) & 0xFF);
            out[indOut++] = (char)((x->val >> 24) & 0xFF);
        }
    }

    return indOut;
}