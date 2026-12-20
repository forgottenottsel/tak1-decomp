#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0041e8a9[];
extern s32 av1_fn_003307b8(s32 a0, s32 a1);
extern s32 av1_fn_00330810(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_003310b8(s32 a0);
extern void av1_fn_00380e38(s32 dst, s32 val, u32 len);
extern u8 av1_gp_0042b800;
extern u8 av1_gp_0042b801;
extern s32 av1_fn_00330938(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_00330a60(s32 a0, s32 a1, s32 a2);

s32 func_00330BA8(s32 parent, s32 ppa, u32 len) {
    s32 *pp = (s32 *)PS2_PTR(ppa);
    s32 node = 0;
    s32 p = *pp;
    while ((u32)(p - *pp) < len) {
        u8 c = *(u8 *)PS2_PTR(p);
        if (av1_g_0041e8a9[c] & 8) {
            p++;
            continue;
        }
        if (c == '<' && *(u8 *)PS2_PTR(p + 1) == '?') {
            p += av1_fn_003307b8(p, len - (p - ppa));
            continue;
        }
        if (node != 0 && *(u8 *)PS2_PTR(p) == '<' && *(u8 *)PS2_PTR(p + 1) == '/') {
            p += av1_fn_00330810(node, p, len - (p - *pp));
            *pp = p;
            return node;
        }
        if (node == 0 && *(u8 *)PS2_PTR(p) == '<' && *(u8 *)PS2_PTR(p + 1) != '/') {
            s32 n;
            node = av1_fn_003310b8(0x1c);
            av1_fn_00380e38(node, 0, 0x1c);
            *(s32 *)PS2_PTR(node + 0x10) = parent;
            if (av1_gp_0042b800 != 0) *(u8 *)PS2_PTR(node + 4) |= 0x80;
            if (parent != 0) {
                s32 last = 0;
                if (*(s32 *)PS2_PTR(node + 0xc) != 0) {
                    s32 q;
                    last = *(s32 *)PS2_PTR(node + 0xc);
                    while ((q = *(s32 *)PS2_PTR(last + 0x18)) != 0) last = q;
                }
                if (last != 0) {
                    *(s32 *)PS2_PTR(last + 0x18) = node;
                    *(s32 *)PS2_PTR(node + 0x18) = 0;
                } else {
                    *(s32 *)PS2_PTR(node + 0x18) = *(s32 *)PS2_PTR(parent + 0xc);
                    *(s32 *)PS2_PTR(parent + 0xc) = node;
                }
            }
            av1_gp_0042b801 = 0;
            p += av1_fn_00330938(node, p, len - (p - *pp));
            if (av1_gp_0042b801 == 0) {
                n = av1_fn_00330a60(node, p, len - (p - *pp));
            } else {
                n = -1;
            }
            if (n < 0) n = 0;
            if (av1_gp_0042b801 != 0) {
                av1_gp_0042b801 = 0;
                *pp = p;
                return node;
            }
            p += n;
        }
    }
    return 0;
}
