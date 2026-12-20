#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_c2_g_0040f0a0[];
extern u8 av1_c2_g_00408e68[];

struct List2E4CA0 {
    u8 *buf; u32 f04; u32 f08; u32 f0c; u32 f10;
};

struct Node2E4CA0 {
    struct List2E4CA0 *list;
    u32 f04; u32 f08; u32 f0c;
    u8 *vtbl;
    u8 pad14[0x0c];
    s32 f20;
    s32 f24;
    u8 pad28[0x0c];
    struct Node2E4CA0 *next;
    struct Node2E4CA0 *f38;
};

struct Local2E4CA0 {
    u32 f00;
    u8 pad04[0x0c];
    u8 *vtbl;
    u8 pad14[0x0c];
    s32 f20;
    s32 f24;
    struct Node2E4CA0 *head;
    s32 f2c;
    s32 f30;
    s32 f34;
    struct Node2E4CA0 *res;
    u8 f3c;
};

typedef void (*vfn_2e4ca0_t)(void *, s32);
typedef void *av1_ptr_2e4ca0_t;

static inline void dtor_2e4ca0(struct Local2E4CA0 *s) {
    struct Node2E4CA0 *node;
    s->vtbl = av1_c2_g_0040f0a0;
    while (s->head != 0) {
        node = s->head;
        if (*((u8 *)node + 0x39) != 0) {
            s->head = node->next;
            if (node != 0) {
                if (node->list != 0) {
                    u8 *vt = node->vtbl;
                    struct List2E4CA0 *list;
                    (*(vfn_2e4ca0_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 2);
                    list = node->list;
                    if (node->f0c == list->f0c) {
                        u32 prev = node->f04;
                        list->f10 = prev;
                        if (prev == 0xffffffffU) {
                            list->f0c = 0;
                        } else {
                            u8 *slot = list->buf + prev;
                            u32 next_tail = *(u32 *)(slot + 0xc);
                            list->f0c = next_tail;
                            *(u32 *)(slot + 8) = next_tail;
                        }
                    } else {
                        *(u32 *)(list->buf + node->f08 + 4) = node->f04;
                        if (node->f04 != 0xffffffffU) {
                            *(u32 *)(list->buf + node->f04 + 8) = node->f08;
                        }
                    }
                } else {
                    u8 *vt = node->vtbl;
                    (*(vfn_2e4ca0_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 3);
                }
            }
        } else {
            s->head = node->next;
        }
    }
    s->vtbl = av1_c2_g_00408e68;
}

av1_ptr_2e4ca0_t func_002E4AE0(void *a0, struct Local2E4CA0 *a1, s32 a2, s32 a3) {
    struct Local2E4CA0 local;
    struct Node2E4CA0 *tail;
    struct Node2E4CA0 *cur;
    struct Node2E4CA0 *res;
    (void)a0;

    local.f00 = 0;
    local.vtbl = av1_c2_g_0040f0a0;
    local.f20 = 0;
    local.f24 = 0;
    local.head = 0;
    local.f2c = 0;
    local.f30 = 0;
    local.f34 = 0;
    local.f3c = 0;
    local.res = 0;

    tail = (struct Node2E4CA0 *)&local;
#if defined(__mips__)
    for (cur = (struct Node2E4CA0 *)(s32)a1->f20; cur != 0; cur = cur->next) {
#else
    for (cur = (struct Node2E4CA0 *)(uintptr_t)(u32)a1->f20; cur != 0; cur = cur->next) {
#endif
        if ((a2 == cur->f20 && a3 == cur->f24) || (a2 == cur->f24 && a3 == cur->f20)) {
            cur->f38 = 0;
            tail->f38 = cur;
            tail = cur;
        }
    }

    res = local.res;
    dtor_2e4ca0(&local);
    return res;
}
