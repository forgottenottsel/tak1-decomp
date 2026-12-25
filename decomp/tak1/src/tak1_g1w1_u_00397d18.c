#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00440f70[];
extern u8 av1_g_00441148[];
extern u8 av1_g_70002300[];
extern s32 av1_fn_002af1c8(s32 a0);
extern s32 av1_fn_0028ab60(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, s32 t2);
extern s32 av1_fn_003956d0(void);
extern void av1_fn_003941a0(u32 val);
extern void av1_fn_00394cb8(u32 v);
extern void av1_fn_00257c30(void);
extern void av1_fn_00256f20(void *a0);
extern void av1_fn_00394d68(f32 f12, void *a0);
extern void av1_fn_00257cf8(void);

typedef struct Node {
    s32 obj; /* u8 * */
    u8 pad[0x0c];
    s32 next; /* struct Node * */
} Node;

typedef struct Scene {
    u8 pad00[0x8dc];
    s32 count[4];
    s32 mode[4];
} Scene;

void func_00397D18(Scene *a0, s32 a1, void *a2, u8 *a3) {
    s32 start, end, step, i;
    Node *node;
    if (av1_fn_002af1c8(a1) == 0) return;
    switch (a0->mode[a1]) {
    default:
    case 0:
        end = -1;
        start = a0->count[a1] - 1;
        step = -1;
        break;
    case 1:
        start = 0;
        end = a0->count[a1];
        step = 1;
        break;
    }
    for (i = start; i != end; i += step) {
        Node **tbl = ((Node ***)av1_g_00440f70)[a1];
        node = tbl[i];
        for (node = tbl[i]; node != (Node *)0; ) { Node *cur = node; node = (struct Node *)PS2_PTR(cur->next); { u8 *obj = (u8 *)PS2_PTR(cur->obj);
            if (obj != a3) {
                if (av1_g_00441148[0x25] == 0 || (obj[1] & 0x80u) == 0u) {
                    s32 vis = 1;
                    if (a2 != (void *)0) {
                        vis = av1_fn_0028ab60(a2, (void *)0, obj + 0x50, obj + 0x60, (void *)0, (void *)0, (*(u16 *)(obj + 2) >> 9) & 1);
                    }
                    if (vis != 0) {
                        if (av1_fn_003956d0() != 0) { av1_fn_003941a0(0u); av1_fn_00394cb8(2u); av1_fn_00257c30(); av1_fn_00256f20(obj + 0x10); } { f32 *m = (f32 *)av1_g_70002300; av1_fn_00394d68(-(m[2] * *(f32 *)(obj + 0x40) + m[6] * *(f32 *)(obj + 0x44) + m[10] * *(f32 *)(obj + 0x48) + m[14]), obj); }
                        if (av1_fn_003956d0() != 0) {
                            av1_fn_003941a0(0u);
                            av1_fn_00394cb8(2u);
                            av1_fn_00257cf8();
                        }
                    }
                }
            }
        }}
    }
}
