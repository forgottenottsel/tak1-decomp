#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Ent_1fe2e8 { f32 f[8]; s32 n[2]; } Ent_1fe2e8;

extern s32 av1_fn_002c6b10(s32 file, void *buf, s32 len);
extern s32 av1_fn_00382258(void *buf, void *fmt, ...);
extern s32 av1_fn_00385298(s32 a, void *b);
extern u8 av1_g_003fdc28[];
extern u8 av1_g_003fdc40[];
extern u8 av1_g_003fdc58[];
extern u8 av1_g_00421050[];
extern u8 av1_g_00426fc0[];
extern u8 av1_g_00426fd0[];
extern u8 av1_g_00426fd8[];
extern u8 av1_g_00426fe8[];
extern u8 av1_g_00426ff8[];
extern u8 av1_g_00427008[];
extern u8 av1_g_00427018[];
extern u8 av1_g_00427028[];

/* Parses one "<keyword>\n<value>" pair into entry `idx`. */
s32 func_001FE2E8(s32 self, s32 tok, s32 idx) {
    u8 buf[80];
    Ent_1fe2e8 v;
    if (av1_fn_00385298(tok, av1_g_00426fc0) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[0]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[0] = v.f[0];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_00426fd8) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[1]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[1] = v.f[1];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_00426fe8) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[2]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[2] = v.f[2];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_003fdc28) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[3]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[3] = v.f[3];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_003fdc40) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[4]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[4] = v.f[4];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_00426ff8) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[5]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[5] = v.f[5];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_003fdc58) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[6]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[6] = v.f[6];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_00427008) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00426fd0, &v.f[7]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].f[7] = v.f[7];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_00427018) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00421050, &v.n[0]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].n[0] = v.n[0];
        return 1;
    } else if (av1_fn_00385298(tok, av1_g_00427028) == 0) {
        if (av1_fn_002c6b10(*(s32 *)PS2_PTR(self), buf, 80) <= 0) return 0;
        if (av1_fn_00382258(buf, av1_g_00421050, &v.n[1]) != 1) return 0;
        ((Ent_1fe2e8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 44)))[idx].n[1] = v.n[1];
        return 1;
    }
    return 0;
}
