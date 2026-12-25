#include "ps2_types.h"

extern s16 av1_fn_00253a88(s32 a0, f32 scale);
extern u16 av1_fn_00253ca0(void);
extern u16 av1_fn_00253cb0(void);
extern u16 av1_fn_00253cd0(void *a0, s32 a1);
extern u16 av1_fn_00254670(void);
extern void *av1_fn_00253cc0(void);
extern void func_0021d2b8(void *a0);
extern void func_0024ce68(void);
extern void func_00257f38(void);
extern void func_0034fa28(u8 *self, u32 flags);
extern void func_00358580(u8 *a0, s32 a1);

void func_0029AA40(u8 *a0) {
    s16 id;
    switch (*(u16 *)(a0 + 6)) {
    case 0xfffe:
        id = (s16)av1_fn_00253cb0();
        if (id == 0) {
            id = (s16)av1_fn_00254670();
        }
        *(s16 *)(a0 + 8) = id;
        *(s16 *)(a0 + 6) = id;
        break;
    case 0xfffd:
        id = (s16)av1_fn_00253ca0();
        if (id == 0) {
            id = (s16)av1_fn_00254670();
        }
        *(s16 *)(a0 + 8) = id;
        *(s16 *)(a0 + 6) = id;
        break;
    case 0xfffc:
        id = av1_fn_00253a88(0, 1.0f);
        if (id == 0) {
            id = (s16)av1_fn_00254670();
        }
        *(s16 *)(a0 + 8) = id;
        *(s16 *)(a0 + 6) = id;
        break;
    case 0xffff:
        *(u16 *)(a0 + 6) = av1_fn_00254670();
        *(u16 *)(a0 + 8) = av1_fn_00254670();
        break;
    default:
        *(u16 *)(a0 + 6) = av1_fn_00253cd0(av1_fn_00253cc0(), *(u16 *)(a0 + 6));
        *(u16 *)(a0 + 8) = av1_fn_00253cd0(av1_fn_00253cc0(), *(u16 *)(a0 + 8));
        break;
    }
}
void func_0034FCF8(u8 *self, s32 flags) {
    u8 *list;
    u8 *node;

    list = self + 0x14;
    func_00358580(*(u8 **)self, *(s32 *)(self + 4));
    if (list[8] != 0) {
        while (*(u8 **)list != (u8 *)0) {
            node = *(u8 **)list;
            *(u8 **)list = *(u8 **)(node + 0x28);
            if (*(u8 **)(list + 4) == node) {
                *(u8 **)(list + 4) = *(u8 **)(node + 0x24);
            } else {
                *(u8 **)(*(u8 **)(node + 0x28) + 0x24) = *(u8 **)(node + 0x24);
            }
            if (list[8] != 0) {
                if (node != (u8 *)0) {
                    func_0034fa28(node, 3);
                }
            } else {
                *(u8 **)(node + 0x28) = (u8 *)0;
                *(u8 **)(node + 0x24) = (u8 *)0;
            }
            *(s32 *)(list + 0xc) -= 1;
        }
    }
    if (flags & 1) {
        func_0021d2b8(self);
    }
}
void func_00368150(u8 *a0, s32 a1) {
    u8 *list = a0 + 4;
    u8 *node;

    func_00257f38();
    func_0024ce68();
    if (*(u8 *)(list + 8) != 0) {
        while (*(u8 **)list != 0) {
            node = *(u8 **)list;
            *(u8 **)list = *(u8 **)(node + 0x88);
            if (*(u8 **)(list + 4) == node) {
                *(u8 **)(list + 4) = *(u8 **)(node + 0x84);
            } else {
                *(u8 **)(*(u8 **)(node + 0x88) + 0x84) = *(u8 **)(node + 0x84);
            }
            if (*(u8 *)(list + 8) != 0) {
                func_0021d2b8(node);
            } else {
                *(u8 **)(node + 0x88) = 0;
                *(u8 **)(node + 0x84) = 0;
            }
            *(s32 *)(list + 0xc) -= 1;
        }
    }
    if (a1 & 1) {
        func_0021d2b8(a0);
    }
}
