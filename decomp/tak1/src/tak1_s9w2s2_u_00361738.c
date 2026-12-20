#include "ps2_types.h"

extern u16 av1_s9w2s2_g_0042cfb0[];
extern s32 av1_s9w2s2_g_0042cfb4[];
extern s32 av1_s9w2s2_g_0042cfb8[];
extern s32 av1_s9w2s2_gp_0042beb0;
extern s32 av1_s9w2s2_gp_0042bec0;
extern u8 *av1_s9w2s2_gp_0042beac;
extern u8 av1_s9w2s2_g_0041c350[];
extern u8 av1_s9w2s2_g_0041c370[];
extern u8 av1_s9w2s2_g_0041c3a0[];
extern u8 av1_s9w2s2_g_0041c3c0[];
extern u8 av1_s9w2s2_g_0041c3e0[];
extern s32 av1_s9w2s2_fn_00361168(s32 a0);
extern void av1_s9w2s2_fn_00362138(void);
extern void av1_s9w2s2_fn_003621d8(void);
extern void av1_s9w2s2_fn_0038d258(const void *fmt, ...);

typedef struct {
    u32 addr;
    s32 size;
    s32 next;
} av1_s9w2s2_blk_t;

s32 av1_s9w2s2_00361738(s32 arg0) {
    s32 j;
    s32 i;
    s32 idx;
    u32 best_gap;
    u32 end;
    u32 next_start;
    u32 gap;
    u32 ret_addr;
    s32 size;
    u32 bank_end;
    u32 cand;
    u32 bank_top;
    av1_s9w2s2_blk_t *cur;
    av1_s9w2s2_blk_t *nxt;
    av1_s9w2s2_blk_t *best_blk;

    ret_addr = 0;
    best_blk = NULL;
    av1_s9w2s2_fn_00362138();
    gap = 0;
    size = av1_s9w2s2_fn_00361168(arg0);
    if (size == -1) {
        av1_s9w2s2_fn_0038d258(av1_s9w2s2_g_0041c350);
        av1_s9w2s2_fn_0038d258(av1_s9w2s2_g_0041c3c0);
        av1_s9w2s2_fn_003621d8();
        return -1;
    }

    if (av1_s9w2s2_gp_0042beac == NULL) {
        av1_s9w2s2_fn_0038d258(av1_s9w2s2_g_0041c350);
        av1_s9w2s2_fn_0038d258(av1_s9w2s2_g_0041c370);
        av1_s9w2s2_fn_003621d8();
        return -1;
    } else if ((s32)av1_s9w2s2_g_0042cfb0[0] == av1_s9w2s2_g_0042cfb8[0]) {
        av1_s9w2s2_fn_0038d258(av1_s9w2s2_g_0041c3a0);
        av1_s9w2s2_fn_0038d258(&av1_s9w2s2_gp_0042beb0);
        av1_s9w2s2_fn_003621d8();
        return -1;
    }

    bank_top = 0x200000;
    best_gap = 0;
    for (i = 0; i < 16; i++) {
        cur = (av1_s9w2s2_blk_t *)av1_s9w2s2_gp_0042beac;
        for (j = 0; j < (s32)av1_s9w2s2_g_0042cfb0[0] + 1; j++) {
            bank_end = bank_top - 1;
            cand = bank_top - (u32)size;
            nxt = (av1_s9w2s2_blk_t *)av1_s9w2s2_gp_0042beac;
            nxt += cur->next;
            end = cur->addr + (u32)cur->size;
            next_start = nxt->addr;
            gap = next_start - end;
            if (next_start > bank_end && end <= cand) {
                if (gap == (u32)size) {
                    best_blk = cur;
                    ret_addr = cand;
                    break;
                }
                if (gap > best_gap) {
                    best_gap = gap;
                    best_blk = cur;
                    ret_addr = cand;
                }
            }
            cur = nxt;
        }
        if (gap == (u32)size) {
            break;
        }
        bank_top += (u32)-0x20000;
    }

    if (ret_addr == 0) {
        av1_s9w2s2_fn_0038d258(av1_s9w2s2_g_0041c3e0);
        av1_s9w2s2_fn_0038d258(&av1_s9w2s2_gp_0042bec0);
        av1_s9w2s2_fn_003621d8();
        return -2;
    }

    nxt = (av1_s9w2s2_blk_t *)av1_s9w2s2_gp_0042beac;
    nxt += av1_s9w2s2_g_0042cfb4[0];
    idx = av1_s9w2s2_g_0042cfb4[0];
    av1_s9w2s2_g_0042cfb4[0] = nxt->next;
    nxt->size = size;
    nxt->addr = ret_addr;
    nxt->next = best_blk->next;
    best_blk->next = idx;
    av1_s9w2s2_g_0042cfb0[0]++;
    av1_s9w2s2_fn_003621d8();
    return (s32)ret_addr;
}
