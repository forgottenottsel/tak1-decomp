#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00419eb8[];
extern void av1_fn_00351520(void *self);
extern void av1_fn_003622e0(u8 *self, s32 flags);
extern void av1_fn_0034fff0(void *a0, s32 flags);

typedef struct {
    u8 pad0[8];
    s16 d8;
    u16 pada;
    void (*fn)(void *, s32);
} Vt_351410;

typedef struct Node_351410 {
    u8 pad0[0x28];
    Vt_351410 *vt;
    u8 pad2c[0x70 - 0x2c];
    struct Node_351410 *f70;
    struct Node_351410 *f74;
} Node_351410;

typedef struct {
    Node_351410 *f0;
    Node_351410 *f4;
    u8 f8;
    u8 pad9[3];
    s32 fc;
} List_351410;

typedef struct {
    u8 pad0[0x3c];
    void *vt3c;
    u8 pad40[0xf4 - 0x40];
    u8 ff4[0x218 - 0xf4];
    List_351410 f218;
} Obj_351410;

void func_00351410(void *obj, s32 flags) {
    Obj_351410 *o = (Obj_351410 *)obj;
    List_351410 *list;
    o->vt3c = av1_g_00419eb8;
    av1_fn_00351520(o);
    list = &o->f218;
    if (list->f8 != 0U && o->f218.f0 != NULL) {
        do {
            Node_351410 *n = list->f0;
            list->f0 = n->f74;
            if (list->f4 == n) {
                list->f4 = n->f70;
            } else {
                n->f74->f70 = n->f70;
            }
            if (list->f8 != 0U) {
                if (n != NULL) {
                    n->vt->fn((u8 *)n + n->vt->d8, 3);
                }
            } else {
                n->f70 = NULL;
                n->f74 = NULL;
            }
            list->fc--;
        } while (list->f0 != NULL);
    }
    av1_fn_003622e0(o->ff4, 2);
    av1_fn_0034fff0(o, flags);
}
