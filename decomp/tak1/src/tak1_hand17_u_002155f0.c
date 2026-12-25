/* Derived from libgcc frame.c (execute_cfa_insn) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Where each register of one stack frame was saved; addresses are 32-bit game addresses. */
typedef struct {
    s32 cfa;
    s32 eh_ptr;
    s64 cfa_offset;
    s64 args_size;
    s64 reg_or_offset[80];
    u16 cfa_reg;
    u16 retaddr_column;
    s8 saved[80];
} FrameState;

/* A frame state and the one put aside by "remember state". */
typedef struct {
    FrameState s;
    s32 saved_state;
} State;

typedef struct {
    s32 augmentation;
    s32 eh_ptr;
    s32 code_align;
    s32 data_align;
    u32 ra_regno;
} CieInfo;

typedef struct { u32 v; } __attribute__((packed)) Unaligned4;
typedef struct { u16 v; } __attribute__((packed)) Unaligned2;

enum { REG_UNSAVED, REG_SAVED_OFFSET, REG_SAVED_REG };

extern u8 *av1_fn_00214df0(u8 *p, void *value);
extern s32 av1_fn_00383240(u32 size);
extern void av1_fn_00383290(s32 memory);
extern void av1_fn_003830d0(void) __attribute__((noreturn));

/* Carries out one DWARF call-frame instruction on the frame state and returns the address of the next one. */
u8 *func_002155F0(u8 *p, State *state, const CieInfo *info, u32 *pc) {
    s32 offset;
    u32 reg;
    u32 reg2;
    u32 insn = *p++;

    if (insn & 0x40) {
        *pc += (insn & 0x3f) * info->code_align;
    } else if (insn & 0x80) {
        reg = insn & 0x3f;
        p = av1_fn_00214df0(p, &offset);
        offset *= info->data_align;
        state->s.saved[reg] = REG_SAVED_OFFSET;
        state->s.reg_or_offset[reg] = offset;
    } else if (insn & 0xc0) {
        reg = insn & 0x3f;
        state->s.saved[reg] = REG_UNSAVED;
    } else {
        switch (insn) {
        case 0x00: /* nothing, undefined, same value */
        case 0x07:
        case 0x08:
            break;
        case 0x01: /* set location */
            *pc = ((const Unaligned4 *)p)->v;
            p += 4;
            break;
        case 0x02: /* advance location, by the size of the operand */
            *pc += *p;
            p += 1;
            break;
        case 0x03:
            *pc += ((const Unaligned2 *)p)->v;
            p += 2;
            break;
        case 0x04:
            *pc += ((const Unaligned4 *)p)->v;
            p += 4;
            break;
        case 0x05: /* offset, extended */
            p = av1_fn_00214df0(p, &reg);
            p = av1_fn_00214df0(p, &offset);
            offset *= info->data_align;
            state->s.saved[reg] = REG_SAVED_OFFSET;
            state->s.reg_or_offset[reg] = offset;
            break;
        case 0x06: /* restore, extended */
            p = av1_fn_00214df0(p, &reg);
            state->s.saved[reg] = REG_UNSAVED;
            break;
        case 0x09: /* saved in another register */
            p = av1_fn_00214df0(p, &reg);
            p = av1_fn_00214df0(p, &reg2);
            state->s.saved[reg] = REG_SAVED_REG;
            state->s.reg_or_offset[reg] = reg2;
            break;
        case 0x0c: /* frame address: register and offset */
            p = av1_fn_00214df0(p, &reg);
            p = av1_fn_00214df0(p, &offset);
            state->s.cfa_reg = reg;
            state->s.cfa_offset = offset;
            break;
        case 0x0d: /* frame address: register */
            p = av1_fn_00214df0(p, &reg);
            state->s.cfa_reg = reg;
            break;
        case 0x0e: /* frame address: offset */
            p = av1_fn_00214df0(p, &offset);
            state->s.cfa_offset = offset;
            break;
        case 0x0a: { /* remember state */
            s32 save = av1_fn_00383240(sizeof(State));

            *(State *)PS2_PTR(save) = *state;
            state->saved_state = save;
            break;
        }
        case 0x0b: { /* restore state */
            s32 save = state->saved_state;

            *state = *(const State *)PS2_PTR(save);
            av1_fn_00383290(save);
            break;
        }
        case 0x2d: /* GNU: register window saved */
            for (reg = 16; reg < 32; ++reg) {
                state->s.saved[reg] = REG_SAVED_OFFSET;
                state->s.reg_or_offset[reg] = (reg - 16) * sizeof(u32);
            }
            break;
        case 0x2e: /* GNU: size of the arguments */
            p = av1_fn_00214df0(p, &offset);
            state->s.args_size = offset;
            break;
        default:
            av1_fn_003830d0();
        }
    }
    return p;
}
