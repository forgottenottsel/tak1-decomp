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
    s32 fn;
} Vt_353d68;

typedef struct Node_353d68 {
    u8 pad0[0x48];
    s32 f48; /* struct Node_353d68 * */
    s32 f4c; /* struct Node_353d68 * */
    s32 vt; /* Vt_353d68 * */
} Node_353d68;

typedef struct {
    s32 f0; /* Node_353d68 * */
    s32 f4; /* Node_353d68 * */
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
    s32 vt64;
} Obj_353d68;

void func_00353D68(void *obj, s32 flags) {
    Obj_353d68 *o = (Obj_353d68 *)obj;
    List_353d68 *list;
    o->vt64 = PS2_ADDR(av1_g_0041a1b0);
    av1_fn_002174f0((const char *)av1_g_00419cd0, o->f4, o->f5c, o->f58, o->f60);
    list = &o->f48;
    if (list->f8 != 0U && o->f48.f0 != 0) {
        do {
            Node_353d68 *n = (Node_353d68 *)PS2_PTR(list->f0);
            list->f0 = n->f4c;
            if (((Node_353d68 *)PS2_PTR(list->f4)) == n) {
                list->f4 = n->f48;
            } else {
                ((struct Node_353d68 *)PS2_PTR(n->f4c))->f48 = n->f48;
            }
            if (list->f8 != 0U) {
                if (n != NULL) {
                    PS2_CALLFN(void, (void *, s32), ((Vt_353d68 *)PS2_PTR(n->vt))->fn)((u8 *)n + ((Vt_353d68 *)PS2_PTR(n->vt))->d8, 3);
                }
            } else {
                n->f48 = 0;
                n->f4c = 0;
            }
            list->fc--;
        } while (list->f0 != 0);
    }
    if ((flags & 1) != 0) {
        av1_fn_0021d2b8(o);
    }
}
