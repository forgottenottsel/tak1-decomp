#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0041a1b0[];
extern u8 av1_g_00419cd0[];
extern void av1_fn_002174f0(const char *fmt, ...);
extern void av1_fn_0021d2b8(void *a0);

typedef struct {
    u8 pad0[8];
    s16 d8;
    u16 pada;
    void (*fn)(void *, s32);
} Vt_353d68;

typedef struct Node_353d68 {
    u8 pad0[0x48];
    struct Node_353d68 *f48;
    struct Node_353d68 *f4c;
    Vt_353d68 *vt;
} Node_353d68;

typedef struct {
    Node_353d68 *f0;
    Node_353d68 *f4;
    u8 f8;
    u8 pad9[3];
    s32 fc;
} List_353d68;

typedef struct {
    u32 pad0;
    u8 f4[0x48 - 4];
    List_353d68 f48;
    s32 f58;
    s32 f5c;
    s32 f60;
    void *vt64;
} Obj_353d68;

void func_00353D68(void *obj, s32 flags) {
    Obj_353d68 *o = (Obj_353d68 *)obj;
    List_353d68 *list;
    o->vt64 = av1_g_0041a1b0;
    av1_fn_002174f0((const char *)av1_g_00419cd0, o->f4, o->f5c, o->f58, o->f60);
    list = &o->f48;
    if (list->f8 != 0U && o->f48.f0 != NULL) {
        do {
            Node_353d68 *n = list->f0;
            list->f0 = n->f4c;
            if (list->f4 == n) {
                list->f4 = n->f48;
            } else {
                n->f4c->f48 = n->f48;
            }
            if (list->f8 != 0U) {
                if (n != NULL) {
                    n->vt->fn((u8 *)n + n->vt->d8, 3);
                }
            } else {
                n->f48 = NULL;
                n->f4c = NULL;
            }
            list->fc--;
        } while (list->f0 != NULL);
    }
    if ((flags & 1) != 0) {
        av1_fn_0021d2b8(o);
    }
}
