#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_g_004283ac;
extern const char av1_g_00429b38[];
extern const char av1_g_00429b48[];
extern const char av1_g_00429b50[];
extern const char av1_g_00429b60[];
extern const char av1_g_00429b70[];
extern const char av1_g_00410b80[];
extern const char av1_g_00410b98[];
extern const char av1_g_00410bb0[];
extern u8 av1_g_002c2a48[];
extern u8 av1_g_00105498[];
extern u8 av1_g_00298200[];
extern u8 av1_g_00298228[];
extern void av1_fn_0022a950(void *a0, const char *a1);
extern void av1_fn_0022ad28(void *a0, const char *a1, const char *a2);
extern void av1_fn_0022af58(void *a0, const char *a1);
extern void av1_fn_0022b828(void *menu, const char *page, const char *name, f32 *value, const char *unit,
                            void *get, void *set, s32 t3, s32 sp0, s32 sp8);

typedef struct { s32 pad[3]; f32 d[6]; } Cam;
#define ITEM(name, val) \
    av1_fn_0022b828(av1_g_004283ac, page, name, val, av1_g_00429b48, av1_g_002c2a48, av1_g_00105498, 0, -1, 0)

void func_00297DF0(u8 *self, const char *page) {
    Cam *c = (Cam *)(void *)self;

    c->d[0] = 100.0f;
    c->d[1] = 400.0f;
    c->d[2] = 900.0f;
    c->d[3] = 100.0f;
    c->d[4] = 2500.0f;
    c->d[5] = 0.42f;
    av1_fn_0022a950(av1_g_004283ac, page);
    av1_fn_0022ad28(av1_g_004283ac, page, page);
    ITEM(av1_g_00429b38, &c->d[0]);
    ITEM(av1_g_00429b50, &c->d[1]);
    ITEM(av1_g_00429b60, &c->d[2]);
    ITEM(av1_g_00410b80, &c->d[3]);
    ITEM(av1_g_00410b98, &c->d[4]);
    av1_fn_0022b828(av1_g_004283ac, page, av1_g_00410bb0, &c->d[5], av1_g_00429b70, av1_g_00298200, av1_g_00298228, 0, -1, 0);
    av1_fn_0022af58(av1_g_004283ac, page);
    av1_fn_0022a950(av1_g_004283ac, page);
}
