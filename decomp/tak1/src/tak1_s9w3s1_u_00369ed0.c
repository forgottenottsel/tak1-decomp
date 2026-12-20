#include "ps2_types.h"

extern void av1_s9w3s1_fn_0035da78(s32 a0);
extern void av1_s9w3s1_fn_0035fa28(void *out);
extern void av1_s9w3s1_fn_0036a058(s32 *a0, s32 *a1, s32 *a2, s32 *a3, void *t0, s32 t1);
extern s32 av1_s9w3s1_fn_0036a118(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);

s32 av1_s9w3s1_00369ed0(u8 *arg0) {
    s32 buf[4];
    s32 sp10;
#if !defined(__mips__)
    s32 sp14 = 0;
#else
    s32 sp14;
#endif
    s32 sp18;
#if !defined(__mips__)
    s32 sp1c = 0;
#else
    s32 sp1c;
#endif
    s32 res;
    s32 v38;
    s32 v3c;
    s32 rem;
    s32 space;
    s32 aligned;
    s32 t2;
    s32 t0;
    s32 part1;
    s32 part2;

    res = 0;
    switch (*(s32 *)arg0) {
        case 0:
            return 0;
        case 1:
            sp10 = *(s32 *)(arg0 + 0x44) + (*(s32 *)(arg0 + 0x54) % *(s32 *)(arg0 + 0x48));
            sp14 = *(s32 *)(arg0 + 0x48) - *(s32 *)(arg0 + 0x54);
            sp18 = 0;
            sp1c = 0;
            break;
        case 2:
            av1_s9w3s1_fn_0035da78(0);
            av1_s9w3s1_fn_0035fa28(buf);
            av1_s9w3s1_fn_0036a058(&sp10, &sp14, &sp18, &sp1c, arg0, buf[2] - *(s32 *)(arg0 + 0x44));
            break;
        default:
            break;
    }

    v38 = *(s32 *)(arg0 + 0x38);
    v3c = *(s32 *)(arg0 + 0x3c);
    rem = (*(s32 *)(arg0 + 0x34) - v38 + v3c) % v3c;
    space = v3c - rem;
    aligned = (v38 / 0x400) * 0x400;
    t2 = *(s32 *)(arg0 + 0x30);
    t0 = t2 + rem;
    part1 = (space < aligned) ? space : aligned;
    part2 = aligned - part1;
    if ((sp14 + sp1c) >= 0x400 && (part1 + part2) >= 0x400) {
        res = av1_s9w3s1_fn_0036a118(sp10, sp14, sp18, sp1c, t0, part1, t2, part2);
    }
    *(s32 *)(arg0 + 0x38) -= res;
    *(s32 *)(arg0 + 0x54) += res;
    *(s32 *)(arg0 + 0x4c) = (*(s32 *)(arg0 + 0x4c) + res) % *(s32 *)(arg0 + 0x48);
    return res;
}
