#include "ps2_types.h"

extern void av1_s9w3s3_fn_00362138(void);
extern void av1_s9w3s3_fn_003621d8(void);
extern void av1_s9w3s3_fn_0038d258(const char *fmt, ...);

extern u16 av1_s9w3s3_g_0042cfb0[6];
extern s32 av1_s9w3s3_g_0042cfb4[3];
extern u8 av1_s9w3s3_gp_0042bed0[8];
extern u8 *av1_s9w3s3_gp_0042beac;
extern u8 av1_s9w3s3_g_0041c370[];
extern u8 av1_s9w3s3_g_0041c430[];
extern u8 av1_s9w3s3_g_0041c450[];
extern u8 av1_s9w3s3_g_0041c478[];

s32 av1_s9w3s3_00361ae0(u32 arg0) {
    struct av1_node {
        u32 addr;
        u32 size;
        s32 next;
    };
    s32 i;
    s32 idx;
    struct av1_node *cur;
    struct av1_node *prev;

    av1_s9w3s3_fn_00362138();
    if (av1_s9w3s3_gp_0042beac == NULL) {
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c430);
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c370);
        av1_s9w3s3_fn_003621d8();
        return -1;
    } else if (av1_s9w3s3_g_0042cfb0[0] == 0) {
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_gp_0042bed0);
        av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c450);
        av1_s9w3s3_fn_003621d8();
        return -1;
    }

    cur = (struct av1_node *)av1_s9w3s3_gp_0042beac;
    prev = (struct av1_node *)av1_s9w3s3_gp_0042beac;
    idx = cur->next;
    cur += idx;
    for (i = 0; i < (s32)av1_s9w3s3_g_0042cfb0[0]; i++) {
        if (cur->addr > arg0) {
            av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_gp_0042bed0);
            av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c478, arg0);
            av1_s9w3s3_fn_003621d8();
            return -1;
        }
        if (cur->addr == arg0) {
            av1_s9w3s3_g_0042cfb0[0] -= 1;
            prev->next = cur->next;
            cur->next = av1_s9w3s3_g_0042cfb4[0];
            av1_s9w3s3_g_0042cfb4[0] = idx;
            av1_s9w3s3_fn_003621d8();
            return 0;
        }
        prev = cur;
        idx = cur->next;
        cur = (struct av1_node *)av1_s9w3s3_gp_0042beac;
        cur += idx;
    }

    av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_gp_0042bed0);
    av1_s9w3s3_fn_0038d258((const char *)av1_s9w3s3_g_0041c478, arg0);
    av1_s9w3s3_fn_003621d8();
    return -1;
}
