/* Derived from libgcc frame.c (__frame_state_for) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    char *augmentation;
    void *eh_ptr;
    s32 code_align;
    s32 data_align;
    u32 ra_regno;
} CieInfo;

typedef struct {
    void *cfa;
    void *eh_ptr;
    s32 cfa_offset;
    s32 args_size;
    s64 reg_or_offset[81];
    u16 cfa_reg;
    u16 retaddr_column;
    char saved[81];
} FrameState;

typedef struct {
    FrameState s;
    void *saved_state;
} FrameStateInt;

typedef struct {
    u32 length;
    s32 cie_delta;
    s32 pc_begin; /* address */
    u32 pc_range;
} Fde;

static __inline__ void *get_cie(Fde *f) {
    return (u8 *)&f->cie_delta - f->cie_delta;
}

static __inline__ Fde *next_fde(Fde *f) {
    return (Fde *)((u8 *)f + f->length + sizeof(f->length));
}

extern void *av1_fn_00215400(void *pc);                /* find_fde */
extern void *av1_fn_002154e8(void *f, void *c);        /* extract_cie_info */
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len); /* memset */
extern void *av1_fn_002155f0(void *insn, void *state, void *info, void *pc); /* execute_cfa_insn */
extern void *av1_fn_00214df0(void *p, void *val);      /* decode_uleb128 */

/* Works out the state of the stack frame that contains pc_target; returns 0 if nothing is known about it. */
void *func_00215A28(void *pc_target, void *state_in) {
    Fde *f;
    u8 *insn;
    u8 *end;
    CieInfo info;
    FrameStateInt state;
    s32 i;
    u8 *pc;

    f = (Fde *)av1_fn_00215400(pc_target);
    if (f == 0) {
        return 0;
    }

    insn = (u8 *)av1_fn_002154e8(f, &info);
    if (insn == 0) {
        return 0;
    }

    av1_fn_00380e38(&state, 0, sizeof(state));
    state.s.retaddr_column = (u16)info.ra_regno;
    state.s.eh_ptr = info.eh_ptr;

    end = (u8 *)next_fde((Fde *)get_cie(f));
    while (insn < end) {
        insn = (u8 *)av1_fn_002155f0(insn, &state, &info, 0);
    }

    insn = (u8 *)(f + 1);

    if (info.augmentation[0] == 'z') {
        insn = (u8 *)av1_fn_00214df0(insn, &i);
        insn += i;
    }

    end = (u8 *)next_fde(f);
    pc = (u8 *)PS2_PTR(f->pc_begin);
    while (insn < end && pc <= (u8 *)pc_target) {
        insn = (u8 *)av1_fn_002155f0(insn, &state, &info, &pc);
    }

    *(FrameState *)state_in = state.s;
    return state_in;
}
