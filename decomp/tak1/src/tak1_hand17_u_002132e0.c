/* Derived from libgcc libgcc2.c (throw_helper) (GCC 2.95), reconstructed from the retail binary.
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

/* The exception being thrown. */
typedef struct {
    s32 handler_label;
    s32 dynamic_handler_chain;
    s32 info;
    s32 table_index;
} EhContext;

#define REG_SAVED_REG 2
#define FRAME_REGISTERS 79
#define NEW_EH_RUNTIME 0xfffffffeU

extern void *av1_fn_00213248(s32 pc, void *udata, void *caller_udata);
extern s32 av1_fn_00212ff8(s32 pc, s32 table, s32 eh_info, s32 rethrow, s32 *cleanup);
extern s32 av1_fn_00212f20(s32 pc, s32 table);
extern void *av1_fn_00213140(u32 reg, void *udata, void *sub_udata);
extern void av1_fn_002131c8(u32 reg, void *udata, void *target_udata);
extern void av1_fn_002132d8(void);
extern void av1_fn_00212a78(void);

static __inline__ s32 get_return_addr(FrameState *udata, FrameState *sub_udata) {
    const s64 *address = av1_fn_00213140(udata->retaddr_column, udata, sub_udata);

    return (s32)*address;
}

/* This processor has no register windows. */
static __inline__ s32 in_reg_window(s32 reg, const FrameState *udata) {
    (void)reg;
    (void)udata;
    return 0;
}

/* Finds the handler of an exception thrown at `pc` and unwinds to its frame. Returns the handler;
 * *udata_p becomes the state of the frame that the handler's function called. */
s32 func_002132E0(EhContext *eh, s32 pc, FrameState *my_udata, FrameState **udata_p) {
    FrameState ustruct;
    FrameState saved_ustruct;
    FrameState *udata = *udata_p;
    FrameState *sub_udata = &ustruct;
    s32 saved_pc = pc;
    s32 handler = 0;
    s32 handler_p;
    s32 pc_p;
    s32 new_eh_model;
    s32 cleanup = 0;
    s32 only_cleanup = 0;
    s32 rethrow = 0;
    s32 saved_state = 0;
    s32 eh_info = eh->info;

#if !defined(__mips__)
    handler_p = 0;
    pc_p = 0;
#endif
    if (eh->table_index != 0) rethrow = 1;

    for (;;) {
        FrameState *p = udata;

        udata = av1_fn_00213248(pc, udata, sub_udata);
        sub_udata = p;
        if (udata == 0) break;

        if (udata->eh_ptr == 0) new_eh_model = 0;
        else new_eh_model = *(const u32 *)PS2_PTR(udata->eh_ptr) == NEW_EH_RUNTIME;

        if (rethrow) {
            rethrow = 0;
            handler = av1_fn_00212ff8(eh->table_index, udata->eh_ptr, eh_info, 1, &cleanup);
            eh->table_index = 0;
        } else if (new_eh_model) {
            handler = av1_fn_00212ff8(pc, udata->eh_ptr, eh_info, 0, &cleanup);
        } else {
            handler = av1_fn_00212f20(pc, udata->eh_ptr);
        }

        /* A cleanup is only remembered; the search goes on for a real handler. */
        if (handler != 0) {
            if (cleanup) {
                if (!saved_state) {
                    saved_ustruct = *udata;
                    handler_p = handler;
                    pc_p = pc;
                    saved_state = 1;
                    only_cleanup = 1;
                }
            } else {
                only_cleanup = 0;
                break;
            }
        }
        pc = get_return_addr(udata, sub_udata) - 1;
    }

    if (saved_state) {
        udata = &saved_ustruct;
        handler = handler_p;
        pc = pc_p;
        if (only_cleanup) av1_fn_002132d8();
    }
    if (handler == 0) av1_fn_00212a78();
    eh->handler_label = handler;

    if (pc == saved_pc) {
        udata = my_udata;
    } else {
        s32 i;
        s32 handler_pc = pc;

        /* Start again from the throw and copy the registers saved on the way. */
        pc = saved_pc;
        *udata = *my_udata;
        while (pc != handler_pc) {
            FrameState *p = udata;

            udata = av1_fn_00213248(pc, udata, sub_udata);
            sub_udata = p;
            for (i = 0; i < FRAME_REGISTERS; ++i) {
                if (i != udata->retaddr_column && udata->saved[i]) av1_fn_002131c8(i, udata, my_udata);
            }
            pc = get_return_addr(udata, sub_udata) - 1;
        }
        if (udata->saved[udata->retaddr_column] == REG_SAVED_REG) {
            i = udata->reg_or_offset[udata->retaddr_column];
            if (in_reg_window(i, udata)) av1_fn_002131c8(i, udata, my_udata);
        }
    }
    *udata_p = udata;
    return handler;
}
