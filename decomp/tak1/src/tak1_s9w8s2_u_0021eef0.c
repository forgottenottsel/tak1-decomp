#include "ps2_types.h"

extern s32 av1_s9w8s2_fn_002174f0(u8 *fmt, ...);
extern u8 *av1_s9w8s2_fn_0021d5a0(s32 a0);
extern s32 av1_s9w8s2_fn_0021e540(u8 *a0, u8 *a1);
extern u8 av1_s9w8s2_g_0040da08[];
extern u8 av1_s9w8s2_g_0040da48[];
extern u8 av1_s9w8s2_gp_00427e5a;

u8 av1_s9w8s2_0021eef0(s32 arg0) {
    struct node_s {
        struct node_s *next;
        u8 pad[6];
        u8 flags;
    };
    u8 *sp4;
    struct node_s **sp8;
    u8 spC;
    struct node_s *sp10;

    sp4 = av1_s9w8s2_fn_0021d5a0(arg0);
    if (sp4 == NULL) {
        av1_s9w8s2_fn_002174f0(av1_s9w8s2_g_0040da08, arg0);
        return 0;
    }
    sp8 = (struct node_s **)(sp4 + 0xC);
    spC = 1;
    while (*sp8 != NULL) {
        if (((*sp8)->flags ^ 1) & 1) {
            sp10 = *sp8;
            *sp8 = sp10->next;
            if (av1_s9w8s2_gp_00427e5a == 0) {
                av1_s9w8s2_fn_002174f0(av1_s9w8s2_g_0040da48);
                spC = 0;
            }
            av1_s9w8s2_fn_0021e540(sp4, (u8 *)sp10);
            continue;
        }
        sp8 = &(*sp8)->next;
    }
    av1_s9w8s2_gp_00427e5a = 0;
    return (u8)((s32)spC + 0);
}
