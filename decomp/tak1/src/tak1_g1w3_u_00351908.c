#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_00350218(void *a0);
extern void func_003511b0(void *a0, void *a1, void *a2, u32 a3);
extern void func_00351d90(void *a0, ps2_u128 a1, u32 a2);
extern void func_00351ff0(void *a0, ps2_u128 a1, void *a2, u32 a3);
extern void func_003623b0(void *a0, u32 a1);

typedef u32 (*vf_u32)(u8 *);
typedef s32 (*vf_s32)(u8 *);
typedef u8 *(*vf_ptr_i)(u8 *, s32);

struct Node {
    u8 pad[0x74];
    s32 next; /* struct Node * */
};

struct Obj {
    u8 pad0[0x20];
    s32 sub; /* u8 * */
    u8 pad1[0xac];
    u8 flag_d0;
    u8 pad2[0x23];
    u8 m_f4[0xb4];
    u8 arr[0x70];
    s32 head; /* struct Node * */
    u8 pad3[0xc];
    u32 next_time;
    u8 paused;
};

static inline u32 get_time(u8 *sub) {
    u8 *vt = *(u8 **)(sub + 0x20);
    return (*(vf_u32 *)(vt + 0x4c))(sub + *(s16 *)(vt + 0x48));
}

static inline s32 get_count(u8 *sub) {
    u8 *vt = *(u8 **)(sub + 0x20);
    return (*(vf_s32 *)(vt + 0xb4))(sub + *(s16 *)(vt + 0xb0));
}

static inline u8 *get_item(u8 *sub, s32 i) {
    u8 *vt = *(u8 **)(sub + 0x20);
    return (*(vf_ptr_i *)(vt + 0xbc))(sub + *(s16 *)(vt + 0xb8), i);
}

void func_00351908(struct Obj *o) {
    if (o->flag_d0 != 0) {
        o->flag_d0 = 0;
        return;
    }
    if (o->paused == 0) {
        u32 t;
        func_00350218(o);
        t = get_time((u8 *)PS2_PTR(o->sub));
        func_003623b0(o->m_f4, t);
        if (t >= o->next_time) {
            s32 i;
            struct Node *n;
            o->next_time = t + 100;
            if (get_count((u8 *)PS2_PTR(o->sub)) == 1) {
                u8 *p = get_item((u8 *)PS2_PTR(o->sub), 0);
                func_00351d90(o, PS2_LQ(p + 0x10), t);
            }
            for (i = 0; i < get_count((u8 *)PS2_PTR(o->sub)); i++) {
                u8 *e = get_item((u8 *)PS2_PTR(o->sub), i);
                func_00351ff0(o, PS2_LQ(e + 0x10), o->arr + i * 0x1c, t);
            }
            for (n = (struct Node *)PS2_PTR(o->head); n != 0; n = (struct Node *)PS2_PTR(n->next)) {
                func_003511b0(n, (u8 *)PS2_PTR(o->sub), o, t);
            }
        }
    }
}
