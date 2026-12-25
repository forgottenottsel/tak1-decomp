#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 head; s32 r[2]; } Ls;
typedef struct { u8 b[0x970]; } Pt;
typedef struct { u8 b[24]; } Em;
typedef struct { Pt *pts; Ls act; Ls fr; s32 pad; s32 n; Em *em; s32 m; u8 on; u8 init; u8 rest[0x72]; } Pl;
extern s32 av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0021f030(void *a0, s32 a1);
extern void av1_fn_0021f078(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_fn_00298cc0(void *a0);
extern void av1_fn_00380e38(void *a0, s32 a1, s32 a2);
extern u8 av1_g_00440f30[];

void func_002AD908(s32 n, s32 m) {
    s32 i;
    s32 p;
    av1_fn_00380e38(av1_g_00440f30, 0, 0xa0);
    ((Pl *)(void *)av1_g_00440f30)->n = n;
    ((Pl *)(void *)av1_g_00440f30)->pts = (Pt *)PS2_PTR(av1_fn_0021ca78(n * (s32)sizeof(Pt), 16, 0));
    av1_fn_0021f030(&((Pl *)(void *)av1_g_00440f30)->act, 0);
    av1_fn_0021f078(&((Pl *)(void *)av1_g_00440f30)->act, ((Pl *)(void *)av1_g_00440f30)->pts, ((Pl *)(void *)av1_g_00440f30)->n, 0x970);
    av1_fn_0021f030(&((Pl *)(void *)av1_g_00440f30)->fr, 0);
    for (p = ((Pl *)(void *)av1_g_00440f30)->act.head; p != 0; p = *(s32 *)PS2_PTR(p)) *(s32 *)PS2_PTR(p + 4) = 0;
    ((Pl *)(void *)av1_g_00440f30)->m = m;
    ((Pl *)(void *)av1_g_00440f30)->em = (Em *)PS2_PTR(av1_fn_0021ca78(m * (s32)sizeof(Em), 16, 0));
    for (i = 0; i < ((Pl *)(void *)av1_g_00440f30)->m; i++) av1_fn_00298cc0(&((Pl *)(void *)av1_g_00440f30)->em[i]);
    ((Pl *)(void *)av1_g_00440f30)->on = 1;
    ((Pl *)(void *)av1_g_00440f30)->init = 1;
}
