#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32);
extern void av1_fn_0034ecc8(s32);

void func_0034E128(s32 a0) {
    s32 *list;
    s32 n;
    av1_fn_0034ecc8(a0);
    list = (s32 *)PS2_PTR(a0 + 160);
    while (list[0] != 0) {
        n = list[0];
        list[0] = *(s32 *)PS2_PTR(n + 112);
        if (list[1] == n) {
            list[1] = *(s32 *)PS2_PTR(n + 108);
        } else {
            *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(n + 112) + 108) = *(s32 *)PS2_PTR(n + 108);
        }
        if (*(u8 *)&list[2] != 0) {
            av1_fn_0021d2b8(n);
        } else {
            *(s32 *)PS2_PTR(n + 112) = 0;
            *(s32 *)PS2_PTR(n + 108) = 0;
        }
        list[3]--;
    }
    *(s32 *)PS2_PTR(a0 + 140) = 0;
    *(s32 *)PS2_PTR(a0 + 80) = 2;
    *(s8 *)PS2_PTR(a0 + 132) = 0;
}
s32 func_0038A8D8(s32 a0, s32 a1) {
s32 a2 = 0;
s32 a3 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a2;
(void)a3;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
v1 = *(s32 *)PS2_PTR(a1 + 16);
v0 = *(s32 *)PS2_PTR(a0 + 16);
v0 = v0 - v1;
{ int c3 = (v0 == 0);
v1 = v1 << 2;
if (c3) goto L_0038a904; }
return v0;
L_0038a8f4:;
a0 = (u32)v0 < (u32)a0;
v1 = 1;
v0 = -1;
if (a0 == 0) v0 = v1;
return v0;
L_0038a904:;
a3 = a0 + 20;
a2 = a3 + v1;
v0 = a1 + 20;
{ s32 t_32 = v0 + v1; v1 = t_32; }
a2 = a2 + -4;
L_0038a918:;
v1 = v1 + -4;
v0 = *(s32 *)PS2_PTR(a2 + 0);
a0 = *(s32 *)PS2_PTR(v1 + 0);
if (v0 != a0) goto L_0038a8f4;
v0 = (u32)a3 < (u32)a2;
{ int c22 = (v0 != 0);
a2 = a2 + -4;
if (c22) goto L_0038a918; }
v0 = 0;
return v0;
return 0;
}
