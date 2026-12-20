#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_004412d0[];

struct M_29f7c0 {
u8 pad0[12];
s32 head;
u8 pad10[24];
s32 arr;
s32 count;
};
#define G ((struct M_29f7c0 *)av1_g_004412d0)

s32 func_0029F7C0(s32 a0, s32 mask) {
s32 n;
s32 cur;
(void)a0;
G->count = 0;
n = G->head;
while (n != 0) {
cur = n;
n = *(s32 *)PS2_PTR(n + 132);
if ((*(u16 *)PS2_PTR(cur + 2) & 0x200) && (*(u16 *)PS2_PTR(cur + 2) & mask)) {
((s32 *)PS2_PTR(G->arr))[G->count++] = cur;
}
}
return G->count;
}
