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
    s32 fn;
} Vt_351410;

typedef struct Node_351410 {
    u8 pad0[0x28];
    s32 vt; /* Vt_351410 * */
    u8 pad2c[0x70 - 0x2c];
    s32 f70; /* struct Node_351410 * */
    s32 f74; /* struct Node_351410 * */
} Node_351410;

typedef struct {
    s32 f0; /* Node_351410 * */
    s32 f4; /* Node_351410 * */
    u8 f8;
    u8 pad9[3];
    s32 fc;
} List_351410;

typedef struct {
    u8 pad0[0x3c];
    s32 vt3c;
    u8 pad40[0xf4 - 0x40];
    u8 ff4[0x218 - 0xf4];
    List_351410 f218;
} Obj_351410;

void func_00351410(void *obj, s32 flags) {
    Obj_351410 *o = (Obj_351410 *)obj;
    List_351410 *list;
    o->vt3c = PS2_ADDR(av1_g_00419eb8);
    av1_fn_00351520(o);
    list = &o->f218;
    if (list->f8 != 0U && o->f218.f0 != 0) {
        do {
            Node_351410 *n = (Node_351410 *)PS2_PTR(list->f0);
            list->f0 = n->f74;
            if (((Node_351410 *)PS2_PTR(list->f4)) == n) {
                list->f4 = n->f70;
            } else {
                ((struct Node_351410 *)PS2_PTR(n->f74))->f70 = n->f70;
            }
            if (list->f8 != 0U) {
                if (n != NULL) {
                    PS2_CALLFN(void, (void *, s32), ((Vt_351410 *)PS2_PTR(n->vt))->fn)((u8 *)n + ((Vt_351410 *)PS2_PTR(n->vt))->d8, 3);
                }
            } else {
                n->f70 = 0;
                n->f74 = 0;
            }
            list->fc--;
        } while (list->f0 != 0);
    }
    av1_fn_003622e0(o->ff4, 2);
    av1_fn_0034fff0(o, flags);
}
