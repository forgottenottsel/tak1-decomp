#include "ps2_types.h"

extern s32 av1_c2_fn_00286bd8(void *a0, const void *a1, s32 a2);
extern s32 av1_c2_fn_002be098();
extern s32 av1_c2_fn_002fec78(void *a0, const char *a1, void *a2);
extern s32 av1_c2_fn_00381438(const char *s);
extern s32 av1_c2_fn_003821d0(char *a0, const char *a1, ...);
extern s32 av1_c2_fn_003831b8(void *a0);
extern s32 av1_c2_fn_00385298(const char *s1, const char *s2);
extern u8 av1_c2_g_00401a78[];
extern u8 av1_c2_g_00401a90[];
extern u8 av1_c2_g_00401ab0[];
extern u8 av1_c2_g_00408d90[];
extern u8 av1_c2_g_00408e68[];
extern u8 av1_c2_g_0040d028[];
extern u8 av1_c2_g_0040d0b8[];
extern u8 av1_c2_g_0040f0a0[];
extern u8 av1_c2_g_00410208[];
extern u8 av1_c2_g_00410220[];
extern u8 av1_c2_g_00410500[];
extern u8 av1_c2_g_004146e0[];
extern u8 av1_c2_g_004146f8[];
extern u8 av1_c2_g_00415040[];
extern u8 av1_c2_g_00424168[];
extern u8 av1_c2_g_0042b758[];
extern u8 av1_c2_g_0042b768[];
extern u8 av1_c2_g_0042cf10[];
extern void *av1_c2_fn_0021d208(s32 a0);
extern void *av1_c2_fn_002867a0(const char *a0, s32 a1, s32 a2);
extern void *av1_c2_fn_002be150(void *a0, s32 a1, u8 *out);
extern void *av1_c2_fn_0030baa0(void *g, void *p, s32 zero);
extern void av1_c2_fn_00209e58(void *a0);
extern void av1_c2_fn_0020a648(void *a0, s32 a1, s32 *a2, s32 *a3);
extern void av1_c2_fn_0021d2b8(void *a0);
extern void av1_c2_fn_0021d348(void *a0);
extern void av1_c2_fn_00282b58(void *a0);
extern void av1_c2_fn_00286720(void *a0, s32 a1);
extern void av1_c2_fn_002bdf98(void *a0, s32 a1, s32 a2);
extern void av1_c2_fn_002d8620(const char *a0);
extern void av1_c2_fn_002fdfb8(void *a0);
extern void av1_c2_fn_0030ba38(void *g, void *x, s32 zero);
extern void av1_c2_fn_0030ba40(void *g);
extern void av1_c2_fn_0030ba48(void *g, void *p);
extern void av1_c2_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_c2_fn_0038131c(char *dst, const char *src);

void av1_c2_0020a648(void *a0, const char *a1, void **a2, s32 *a3) {
    char **new_arr = (char **)av1_c2_fn_0021d208((*a3 + 1) * 4);
    s32 i = 0;
    s32 n = *a3;
    (void)a0;
    if (n > 0) {
        char **old_arr = (char **)*a2;
        for (i = 0; i < n; i++) {
            new_arr[i] = old_arr[i];
        }
    }
    {
#if defined(__mips__)
        char **slot = (char **)((u32)(i * 4) + (u32)new_arr);
#else
        char **slot = &new_arr[i];
#endif
        *slot = (char *)av1_c2_fn_0021d208(av1_c2_fn_00381438(a1) + 1);
        av1_c2_fn_0038131c(*slot, a1);
    }
    if (*a2 != 0) av1_c2_fn_0021d348(*a2);
    *a2 = new_arr;
    *a3 = *a3 + 1;
}
void av1_c2_002832a8(void *a0, const char *a1, void **a2, s32 *a3) {
    char **new_arr = (char **)av1_c2_fn_0021d208((*a3 + 1) * 4);
    s32 i = 0;
    s32 n = *a3;
    (void)a0;
    if (n > 0) {
        char **old_arr = (char **)*a2;
        for (i = 0; i < n; i++) {
            new_arr[i] = old_arr[i];
        }
    }
    {
#if defined(__mips__)
        char **slot = (char **)((u32)(i * 4) + (u32)new_arr);
#else
        char **slot = &new_arr[i];
#endif
        *slot = (char *)av1_c2_fn_0021d208(av1_c2_fn_00381438(a1) + 1);
        av1_c2_fn_0038131c(*slot, a1);
    }
    if (*a2 != 0) av1_c2_fn_0021d348(*a2);
    *a2 = new_arr;
    *a3 = *a3 + 1;
}
void av1_c2_002fe728(void *a0, const char *a1, void **a2, s32 *a3) {
    char **new_arr = (char **)av1_c2_fn_0021d208((*a3 + 1) * 4);
    s32 i = 0;
    s32 n = *a3;
    (void)a0;
    if (n > 0) {
        char **old_arr = (char **)*a2;
        for (i = 0; i < n; i++) {
            new_arr[i] = old_arr[i];
        }
    }
    {
#if defined(__mips__)
        char **slot = (char **)((u32)(i * 4) + (u32)new_arr);
#else
        char **slot = &new_arr[i];
#endif
        *slot = (char *)av1_c2_fn_0021d208(av1_c2_fn_00381438(a1) + 1);
        av1_c2_fn_0038131c(*slot, a1);
    }
    if (*a2 != 0) av1_c2_fn_0021d348(*a2);
    *a2 = new_arr;
    *a3 = *a3 + 1;
}
struct Obj209D38 {
    void *vtbl;     /* 0x00 */
    void *f04;      /* 0x04 */
    s32 count1;     /* 0x08 */
    s32 count2;     /* 0x0c */
    void **arr1;    /* 0x10 */
    void **arr2;    /* 0x14 */
    void *f18;      /* 0x18 */
};

void av1_c2_00209d38(struct Obj209D38 *a0, s32 a1) {
    s32 i;

    a0->vtbl = av1_c2_g_00401ab0;
    av1_c2_fn_0021d2b8(a0->f18);
    for (i = 0; i < a0->count1; i++) {
        av1_c2_fn_0021d2b8(a0->arr1[i]);
    }
    if (a0->arr1 != 0) {
        av1_c2_fn_0021d348(a0->arr1);
    }
    a0->arr1 = 0;
    a0->count1 = 0;
    for (i = 0; i < a0->count2; i++) {
        av1_c2_fn_0021d2b8(a0->arr2[i]);
    }
    if (a0->arr2 != 0) {
        av1_c2_fn_0021d348(a0->arr2);
    }
    a0->arr2 = 0;
    a0->count2 = 0;
    if (a0->f04 != 0) {
        av1_c2_fn_0021d348(a0->f04);
        a0->f04 = 0;
    }
    if (a1 & 1) {
        av1_c2_fn_0021d2b8(a0);
    }
}
s32 av1_c2_001f2d68(s32 a0) {
    switch (a0) {
        case 0xf000:
            return 0x1400;
        case 0xf100:
            return 0x1500;
        case 0x1400:
            return 0x1600;
        case 0x0000:
        case 0x0100:
        case 0x0102:
        case 0x0200:
        case 0x0300:
        case 0x1900:
        case 0x1d00:
        case 0x2300:
            return -1;
    }
    return -1;
}
s32 av1_c2_001f2e30(s32 a0) {
    switch (a0) {
        case 0xf000:
            return 0x1700;
        case 0xf100:
            return 0x1800;
        case 0x1400:
            return 0x1900;
        case 0x0000:
        case 0x0100:
        case 0x0102:
        case 0x0200:
        case 0x0300:
        case 0x1900:
        case 0x1d00:
        case 0x2300:
            return -1;
    }
    return -1;
}
s32 av1_c2_001f2ef8(s32 a0) {
    switch (a0) {
        case 0xf000:
            return 0x1500;
        case 0xf100:
            return 0x1600;
        case 0x1400:
            return 0x1700;
        case 0x0000:
        case 0x0100:
        case 0x0102:
        case 0x0200:
        case 0x0300:
        case 0x1900:
        case 0x1d00:
        case 0x2300:
            return -1;
    }
    return -1;
}
void av1_c2_0017cc08(void *a0, s32 a1) {
    u8 flag;
    void *p1;
    void *p2;
    void *p3;
    s32 res;

    p1 = av1_c2_fn_002be150(a0, a1, &flag);
    p2 = av1_c2_fn_002be150(a0, a1, &flag);
    av1_c2_fn_0030ba38(av1_c2_g_0042cf10, *(void **)(*(u8 **)((u8 *)a0 + 0xc8) + 0x220), 0);
    av1_c2_fn_0030ba40(av1_c2_g_0042cf10);
    av1_c2_fn_0030ba48(av1_c2_g_0042cf10, p2);
    p3 = av1_c2_fn_0030baa0(av1_c2_g_0042cf10, p1, 0);
    if (p3 != 0) {
        res = av1_c2_fn_003831b8(p3);
    } else {
        res = 0;
    }
    if (flag != 0) {
        if (p2 != 0) {
            av1_c2_fn_0021d348(p2);
        }
        if (p1 != 0) {
            av1_c2_fn_0021d348(p1);
        }
    }
    av1_c2_fn_002bdf98(a0, a1, res);
}
void av1_c2_0017ce00(void *a0, s32 a1) {
    u8 flag;
    void *p1;
    void *p2;
    void *p3;
    s32 res;

    p1 = av1_c2_fn_002be150(a0, a1, &flag);
    p2 = av1_c2_fn_002be150(a0, a1, &flag);
    av1_c2_fn_0030ba38(av1_c2_g_0042cf10, *(void **)(*(u8 **)((u8 *)a0 + 0xc8) + 0x220), 0);
    av1_c2_fn_0030ba40(av1_c2_g_0042cf10);
    av1_c2_fn_0030ba48(av1_c2_g_0042cf10, p2);
    p3 = av1_c2_fn_0030baa0(av1_c2_g_0042cf10, p1, 0);
    if (p3 != 0) {
        res = av1_c2_fn_003831b8(p3);
    } else {
        res = 0;
    }
    if (flag != 0) {
        if (p2 != 0) {
            av1_c2_fn_0021d348(p2);
        }
        if (p1 != 0) {
            av1_c2_fn_0021d348(p1);
        }
    }
    av1_c2_fn_002bdf98(a0, a1, res);
}
struct Sub2676C0 {
    void *f00; void *f04; s32 count1; s32 count2; void **arr1; void **arr2;
};
struct Obj2676C0 { u8 pad[0xc]; struct Sub2676C0 sub; };
void av1_c2_002676c0(struct Obj2676C0 *a0) {
    struct Sub2676C0 *s = &a0->sub;
    s32 i;
    for (i = 0; i < s->count1; i++) av1_c2_fn_0021d2b8(s->arr1[i]);
    if (s->arr1 != 0) av1_c2_fn_0021d348(s->arr1);
    s->arr1 = 0;
    s->count1 = 0;
    for (i = 0; i < s->count2; i++) av1_c2_fn_0021d2b8(s->arr2[i]);
    if (s->arr2 != 0) av1_c2_fn_0021d348(s->arr2);
    s->arr2 = 0;
    s->count2 = 0;
    {
        struct Sub2676C0 *s2 = &a0->sub;
        if (s2->f04 != 0) {
            av1_c2_fn_0021d348(s2->f04);
            s2->f04 = 0;
        }
    }
}
struct Sub2FDB80 {
    void *f00; void *f04; s32 count1; s32 count2; void **arr1; void **arr2;
};
struct Obj2FDB80 { u8 pad[0xc]; struct Sub2FDB80 sub; };
void av1_c2_002fdb80(struct Obj2FDB80 *a0) {
    struct Sub2FDB80 *s = &a0->sub;
    s32 i;
    for (i = 0; i < s->count1; i++) av1_c2_fn_0021d2b8(s->arr1[i]);
    if (s->arr1 != 0) av1_c2_fn_0021d348(s->arr1);
    s->arr1 = 0;
    s->count1 = 0;
    for (i = 0; i < s->count2; i++) av1_c2_fn_0021d2b8(s->arr2[i]);
    if (s->arr2 != 0) av1_c2_fn_0021d348(s->arr2);
    s->arr2 = 0;
    s->count2 = 0;
    {
        struct Sub2FDB80 *s2 = &a0->sub;
        if (s2->f04 != 0) {
            av1_c2_fn_0021d348(s2->f04);
            s2->f04 = 0;
        }
    }
}
struct List20C508 {
    u8 *buf;    /* 0x00 */
    u32 f04;
    u32 f08;
    u32 f0c;    /* 0x0c */
    u32 f10;    /* 0x10 */
};

struct Node20C508 {
    struct List20C508 *list; /* 0x00 */
    u32 f04;                 /* 0x04 */
    u32 f08;                 /* 0x08 */
    u32 f0c;                 /* 0x0c */
    u8 *vtbl;                /* 0x10 */
    u8 pad14[0x20];
    struct Node20C508 *next; /* 0x34 */
    u8 pad38[4];
    u8 flag;                 /* 0x3c */
};

struct Obj20C508 {
    u8 pad00[0x10];
    u8 *vtbl;                /* 0x10 */
    u8 pad14[0x0c];
    struct Node20C508 *head; /* 0x20 */
};

typedef void (*vfn_20c508_t)(void *, s32);

void av1_c2_0020c508(struct Obj20C508 *a0, s32 a1) {
    struct Node20C508 *node;

    a0->vtbl = av1_c2_g_00408d90;
    while (a0->head != 0) {
        node = a0->head;
        if (node->flag != 0) {
            a0->head = node->next;
            if (node != 0) {
                if (node->list != 0) {
                    u8 *vt = node->vtbl;
                    struct List20C508 *list;
                    (*(vfn_20c508_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 2);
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
                    (*(vfn_20c508_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 3);
                }
            }
        } else {
            a0->head = node->next;
        }
    }
    a0->vtbl = av1_c2_g_00408e68;
    if (a1 & 1) {
        av1_c2_fn_0021d2b8(a0);
    }
}
struct List249E50 {
    u8 *buf;    /* 0x00 */
    u32 f04;
    u32 f08;
    u32 f0c;    /* 0x0c */
    u32 f10;    /* 0x10 */
};

struct Node249E50 {
    struct List249E50 *list; /* 0x00 */
    u32 f04;                 /* 0x04 */
    u32 f08;                 /* 0x08 */
    u32 f0c;                 /* 0x0c */
    u8 *vtbl;                /* 0x10 */
    u8 pad14[0x20];
    struct Node249E50 *next; /* 0x34 */
    u8 pad38[1];
    u8 flag;                 /* 0x39 */
};

struct Obj249E50 {
    u8 pad00[0x10];
    u8 *vtbl;                /* 0x10 */
    u8 pad14[0x14];
    struct Node249E50 *head; /* 0x28 */
};

typedef void (*vfn_249e50_t)(void *, s32);

void av1_c2_00249e50(struct Obj249E50 *a0, s32 a1) {
    struct Node249E50 *node;

    a0->vtbl = av1_c2_g_0040f0a0;
    while (a0->head != 0) {
        node = a0->head;
        if (node->flag != 0) {
            a0->head = node->next;
            if (node != 0) {
                if (node->list != 0) {
                    u8 *vt = node->vtbl;
                    struct List249E50 *list;
                    (*(vfn_249e50_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 2);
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
                    (*(vfn_249e50_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 3);
                }
            }
        } else {
            a0->head = node->next;
        }
    }
    a0->vtbl = av1_c2_g_00408e68;
    if (a1 & 1) {
        av1_c2_fn_0021d2b8(a0);
    }
}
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

av1_ptr_2e4ca0_t av1_c2_002e4ca0(void *a0, struct Local2E4CA0 *a1, s32 a2, s32 a3) {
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
        if (a2 == cur->f20 && a3 == cur->f24) {
            cur->f38 = 0;
            tail->f38 = cur;
            tail = cur;
        }
    }

    res = local.res;
    dtor_2e4ca0(&local);
    return res;
}
struct List2F13B8 {
    u8 *buf; u32 f04; u32 f08; u32 f0c; u32 f10;
};

struct Node2F13B8 {
    struct List2F13B8 *list;
    u32 f04; u32 f08; u32 f0c;
    u8 *vtbl;
    u8 pad14[0x0c];
    s32 f20;
    s32 f24;
    u8 pad28[0x0c];
    struct Node2F13B8 *next;
    struct Node2F13B8 *f38;
};

struct Local2F13B8 {
    u32 f00;
    u8 pad04[0x0c];
    u8 *vtbl;
    u8 pad14[0x0c];
    s32 f20;
    s32 f24;
    struct Node2F13B8 *head;
    s32 f2c;
    s32 f30;
    s32 f34;
    struct Node2F13B8 *res;
    u8 f3c;
};

typedef void (*vfn_2f13b8_t)(void *, s32);
typedef void *av1_ptr_2f13b8_t;

static inline void dtor_2f13b8(struct Local2F13B8 *s) {
    struct Node2F13B8 *node;
    s->vtbl = av1_c2_g_0040f0a0;
    while (s->head != 0) {
        node = s->head;
        if (*((u8 *)node + 0x39) != 0) {
            s->head = node->next;
            if (node != 0) {
                if (node->list != 0) {
                    u8 *vt = node->vtbl;
                    struct List2F13B8 *list;
                    (*(vfn_2f13b8_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 2);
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
                    (*(vfn_2f13b8_t *)(vt + 0x0c))((u8 *)node + *(s16 *)(vt + 0x08), 3);
                }
            }
        } else {
            s->head = node->next;
        }
    }
    s->vtbl = av1_c2_g_00408e68;
}

av1_ptr_2f13b8_t av1_c2_002f13b8(void *a0, struct Local2F13B8 *a1, s32 a2, s32 a3) {
    struct Local2F13B8 local;
    struct Node2F13B8 *tail;
    struct Node2F13B8 *cur;
    struct Node2F13B8 *res;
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

    tail = (struct Node2F13B8 *)&local;
#if defined(__mips__)
    for (cur = (struct Node2F13B8 *)(s32)a1->f20; cur != 0; cur = cur->next) {
#else
    for (cur = (struct Node2F13B8 *)(uintptr_t)(u32)a1->f20; cur != 0; cur = cur->next) {
#endif
        if (a2 == cur->f20 && a3 == cur->f24) {
            cur->f38 = 0;
            tail->f38 = cur;
            tail = cur;
        }
    }

    res = local.res;
    dtor_2f13b8(&local);
    return res;
}
struct Sub130E00 {
    u8 b[0x200];
};

struct Obj130E00 {
    u8 pad0[0x1c0];
    struct Sub130E00 arr[4];
};

typedef void (*vfn_130e00_t)(void *, s32, u8, s8, s8);

void av1_c2_00130e00(struct Obj130E00 *a0, s32 a1, s32 a2, u8 a3, s8 t0, s8 t1) {
#if defined(__mips__)
    u8 *vt = *(u8 **)((u32)(a1 * 0x200) + (u32)a0 + 0x360);
#else
    u8 *vt = *(u8 **)((u8 *)a0 + a1 * 0x200 + 0x360);
#endif
    (*(vfn_130e00_t *)(vt + 0x1f4))((u8 *)&a0->arr[a1] + *(s16 *)(vt + 0x1f0), a2, a3, t0, t1);
}
struct Sub33DE78 {
    u8 b[0x200];
};

struct Obj33DE78 {
    u8 pad0[0x6100];
    struct Sub33DE78 arr[4];
};

typedef void (*vfn_33de78_t)(void *, s32, u8, s8, s8);

void av1_c2_0033de78(struct Obj33DE78 *a0, s32 a1, s32 a2, u8 a3, s8 t0, s8 t1) {
#if defined(__mips__)
    u8 *vt = *(u8 **)((u32)(a1 * 0x200) + (u32)a0 + 0x62a0);
#else
    u8 *vt = *(u8 **)((u8 *)a0 + a1 * 0x200 + 0x62a0);
#endif
    (*(vfn_33de78_t *)(vt + 0x1f4))((u8 *)&a0->arr[a1] + *(s16 *)(vt + 0x1f0), a2, a3, t0, t1);
}
struct Sub1C3850 { u32 flags; s32 f04; s32 f08; };
struct Obj1C3850 { u8 pad000[0x21c]; struct Sub1C3850 arr[6]; u8 pad264[0xcc]; s32 cur; };

s32 av1_c2_001c3850(struct Obj1C3850 *a0, s32 a1, u8 *a2) {
    s32 cur = a0->cur;
    s32 found = 0;
    s32 i;
    for (i = 1; i < 6; i++) {
        cur += a1;
        if (cur >= 6) { cur = 1; *a2 = 1; }
        if (cur <= 0) { *a2 = 1; cur = 5; }
        if ((((const struct Sub1C3850 *)av1_c2_g_0040d028)[cur].flags & 0x2000) &&
            a0->arr[cur].flags != 0) {
            found = 1;
            break;
        }
    }
    return found ? cur : 0;
}
struct Sub1C38E0 {
    u32 flags;
    s32 f04;
    s32 f08;
};

struct Obj1C38E0 {
    u8 pad000[0x264];
    struct Sub1C38E0 arr[14];
    u8 pad30c[0x28];
    s32 cur;
};

s32 av1_c2_001c38e0(struct Obj1C38E0 *a0, s32 a1, u8 *a2) {
    s32 cur = a0->cur;
    s32 found = 0;
    s32 i;

    for (i = 1; i < 14; i++) {
        cur += a1;
        if (cur >= 14) {
            cur = 1;
            *a2 = 1;
        }
        if (cur <= 0) {
            *a2 = 1;
            cur = 13;
        }
        if ((((const struct Sub1C38E0 *)av1_c2_g_0040d0b8)[cur].flags & 0x2000) &&
            a0->arr[cur].flags != 0) {
            found = 1;
            break;
        }
    }
    return found ? cur : 0;
}
void av1_c2_0017cd00(void *a0, s32 a1) {
    u8 flag;
    void *p1;
    void *p2;
    const char *p3;
    s32 res;

    p1 = av1_c2_fn_002be150(a0, a1, &flag);
    p2 = av1_c2_fn_002be150(a0, a1, &flag);
    av1_c2_fn_0030ba38(av1_c2_g_0042cf10, *(void **)(*(u8 **)((u8 *)a0 + 0xc8) + 0x220), 0);
    av1_c2_fn_0030ba40(av1_c2_g_0042cf10);
    av1_c2_fn_0030ba48(av1_c2_g_0042cf10, p2);
    p3 = (const char *)av1_c2_fn_0030baa0(av1_c2_g_0042cf10, p1, 0);
    if (p3 != 0) {
        res = av1_c2_fn_00385298(p3, (const char *)av1_c2_g_00424168) == 0;
    } else {
        res = 0;
    }
    if (flag != 0) {
        if (p2 != 0) {
            av1_c2_fn_0021d348(p2);
        }
        if (p1 != 0) {
            av1_c2_fn_0021d348(p1);
        }
    }
    av1_c2_fn_002bdf98(a0, a1, res);
}
s32 av1_c2_00326fe8(u8 *a0, void *a1) {
    const char *s;

    av1_c2_fn_0030ba38(av1_c2_g_0042cf10, *(void **)(a0 + 0x220), *(s32 *)(a0 + 0x21c));
    av1_c2_fn_0030ba40(av1_c2_g_0042cf10);
    av1_c2_fn_0030ba48(av1_c2_g_0042cf10, av1_c2_g_0042b758);
#if defined(__mips__)
    s = av1_c2_fn_0030baa0(av1_c2_g_0042cf10, av1_c2_g_00415040, av1_c2_g_0042b768);
#else
    s = (const char *)av1_c2_fn_0030baa0(av1_c2_g_0042cf10, av1_c2_g_00415040, (s32)(uintptr_t)av1_c2_g_0042b768);
#endif
    if (s == 0 || *s == '\0') {
        return 1;
    }
    return av1_c2_fn_002fec78(*(void **)(a0 + 0xa4), s, a1);
}
struct Elem40 {
    u8 raw[40];
};

struct S20A730 {
    s32 f00;
    struct Elem40 *elems;
    s32 w;
    s32 h;
    s32 f10;
    s32 f14;
};

s32 av1_c2_0020a730(struct S20A730 *a0, s32 a1, s32 a2) {
    struct Elem40 *new_elems;
    s32 w_lim;
    s32 h_lim;
    s32 y;
    s32 x;

    if (a2 != 0) {
        av1_c2_fn_0020a648(a0, a1, &a0->f10, &a0->w);
    } else {
        av1_c2_fn_0020a648(a0, a1, &a0->f14, &a0->h);
    }

    new_elems = (struct Elem40 *)av1_c2_fn_0021d208(a0->w * a0->h * 40);
    w_lim = a0->w;
    h_lim = a0->h;
    if (a2 != 0) {
        w_lim--;
    } else {
        h_lim--;
    }

    for (y = 0; y < w_lim; y++) {
        for (x = 0; x < h_lim; x++) {
            new_elems[y * a0->h + x] = a0->elems[y * h_lim + x];
        }
    }

    if (a0->elems != 0) {
        av1_c2_fn_0021d348(a0->elems);
    }
    a0->elems = new_elems;
    return 1;
}
struct Vec17EE18 {
    s32 *data;
    s32 count;
};

void av1_c2_0017ee18(void *a0, s32 a1) {
    s32 val = av1_c2_fn_002be098();
#if defined(__mips__)
    struct Vec17EE18 *vec = (struct Vec17EE18 *)av1_c2_fn_002be098(a0, a1);
#else
    struct Vec17EE18 *vec = (struct Vec17EE18 *)(uintptr_t)(u32)av1_c2_fn_002be098(a0, a1);
#endif
    s32 i = 0;
    s32 ok = 0;

    for (; i < vec->count; i++) {
        if (val == *(s32 *)((u8 *)vec->data + (i << 2))) {
            ok = 1;
            break;
        }
    }
    av1_c2_fn_002bdf98(a0, a1, ok);
}
struct Vtbl2834A0 {
    u8 pad[8];
    s16 delta;
    u16 pad2;
    void (*dtor)(void *, s32);
};

struct Obj2834A0 {
    struct Vtbl2834A0 *vtbl;
};

struct Vec2834A0 {
    struct Obj2834A0 **data;
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero_init;
};

struct Wrap2834A0 {
    struct Vec2834A0 *vec;
    s32 active;
};

struct S2834A0 {
    void *vtbl;
    struct Wrap2834A0 wrap;
};

static inline struct Obj2834A0 **vec_at_2834a0(struct Vec2834A0 *vec, s32 idx) {
    if (idx < 0) {
        idx = vec->count - 1;
    } else if (idx >= vec->count) {
        return 0;
    }
    return &vec->data[idx];
}

static inline void wrap_clear_2834a0(struct Wrap2834A0 *w) {
    if (w->active != 0) {
        u32 n = (u32)w->vec->count;
        u32 i;
        for (i = 0; i < n; i++) {
            struct Obj2834A0 *obj = *vec_at_2834a0(w->vec, (s32)i);
            if (obj != 0) {
                struct Vtbl2834A0 *v = obj->vtbl;
                v->dtor((u8 *)obj + v->delta, 3);
            }
        }
    }
    {
        struct Vec2834A0 *vec = w->vec;
        if (vec->zero_init != 0) {
            if (vec->data != 0) {
                av1_c2_fn_00380e38(vec->data, 0, (u32)vec->cap * 4U);
            }
        }
        vec->count = 0;
    }
    {
        struct Vec2834A0 *vec = w->vec;
        if (vec != 0) {
            if (vec->data != 0) {
                av1_c2_fn_0021d2b8(vec->data);
            }
            av1_c2_fn_0021d2b8(vec);
        }
    }
}

void av1_c2_002834a0(struct S2834A0 *a0, u32 a1) {
    wrap_clear_2834a0(&a0->wrap);
    a0->vtbl = av1_c2_g_00410500;
    if (a1 & 1) {
        av1_c2_fn_0021d2b8(a0);
    }
}
struct VtblTable283040 {
    u8 pad0[0x48];
    s16 d48;
    u16 p4a;
    const char *(*get_name)(void *);
    s16 d50;
    u16 p52;
    s32 (*get_magic)(void *);
};

struct Table283040 {
    struct VtblTable283040 *vtbl;
    u16 *cells;
    s32 rows;
    s32 cols;
    const char **row_names;
    const char **col_names;
    const char *filename;
};

s32 av1_c2_00283040(struct Table283040 *a0) {
    char msg[112];
    s32 magic;
    s32 len;
    void *fp;
    s32 i;
    s32 j;

    if (a0->cells == 0) {
        av1_c2_fn_003821d0(msg, (const char *)av1_c2_g_00410208, a0->vtbl->get_name((u8 *)a0 + a0->vtbl->d48));
        av1_c2_fn_002d8620(msg);
        return 0;
    }
    av1_c2_fn_00282b58(a0);
    fp = av1_c2_fn_002867a0(a0->filename, 1, 0);
    if (fp == 0) {
        av1_c2_fn_003821d0(msg, (const char *)av1_c2_g_00410220, a0->filename);
        av1_c2_fn_002d8620(msg);
        return 0;
    }

    magic = a0->vtbl->get_magic((u8 *)a0 + a0->vtbl->d50);
    av1_c2_fn_00286bd8(fp, &magic, 4);
    av1_c2_fn_00286bd8(fp, &a0->rows, 4);
    av1_c2_fn_00286bd8(fp, &a0->cols, 4);

    for (i = 0; i < a0->rows; i++) {
        len = av1_c2_fn_00381438(a0->row_names[i]) + 1;
        av1_c2_fn_00286bd8(fp, &len, 4);
        av1_c2_fn_00286bd8(fp, a0->row_names[i], len);
    }
    for (i = 0; i < a0->cols; i++) {
        len = av1_c2_fn_00381438(a0->col_names[i]) + 1;
        av1_c2_fn_00286bd8(fp, &len, 4);
        av1_c2_fn_00286bd8(fp, a0->col_names[i], len);
    }
    len = 2;
    av1_c2_fn_00286bd8(fp, &len, 4);
    for (i = 0; i < a0->rows; i++) {
        for (j = 0; j < a0->cols; j++) {
            av1_c2_fn_00286bd8(fp, &a0->cells[i * a0->cols + j], 2);
        }
    }
    if (fp != 0) {
        av1_c2_fn_00286720(fp, 3);
    }
    return 1;
}
struct Vtbl282F70 {
    u8 pad0[0x10];
    s16 d10;
    u16 p12;
    void (*fn14)(void *, s32, s32, void *);
};

struct Table282F70 {
    struct Vtbl282F70 *vtbl;
    s32 f04;
    s32 cols;
    s32 rows;
};

struct Req282F70 {
    s32 f00;
    s32 row;
    s32 col;
    s32 is_row;
    u8 val[4];
};

s32 av1_c2_00282f70(struct Table282F70 *self, struct Req282F70 *req) {
    s32 i;
    if (req->is_row != 0) {
        for (i = 0; i < self->rows; i++) {
            struct Vtbl282F70 *vt = self->vtbl;
            vt->fn14((u8 *)self + vt->d10, req->row, i, req->val);
        }
    } else {
        for (i = 0; i < self->cols; i++) {
            struct Vtbl282F70 *vt = self->vtbl;
            vt->fn14((u8 *)self + vt->d10, i, req->col, req->val);
        }
    }
    return 1;
}
struct Vtbl20A2F8 {
    u8 pad0[0x10];
    s16 d10;
    u16 p12;
    void (*fn14)(void *, s32, s32, void *);
};

struct Table20A2F8 {
    struct Vtbl20A2F8 *vtbl;
    s32 f04;
    s32 cols;
    s32 rows;
};

struct Req20A2F8 {
    s32 f00;
    s32 row;
    s32 col;
    s32 is_row;
    u8 val[4];
};

s32 av1_c2_0020a2f8(struct Table20A2F8 *self, struct Req20A2F8 *req) {
    s32 i;
    if (req->is_row != 0) {
        for (i = 0; i < self->rows; i++) {
            struct Vtbl20A2F8 *vt = self->vtbl;
            vt->fn14((u8 *)self + vt->d10, req->row, i, req->val);
        }
    } else {
        for (i = 0; i < self->cols; i++) {
            struct Vtbl20A2F8 *vt = self->vtbl;
            vt->fn14((u8 *)self + vt->d10, i, req->col, req->val);
        }
    }
    return 1;
}
struct Elem12_2FE4A8 {
    u32 w[3];
};

struct VtblTable2FE4A8 {
    u8 pad0[0x48];
    s16 d48;
    u16 p4a;
    const char *(*get_name)(void *);
    s16 d50;
    u16 p52;
    s32 (*get_magic)(void *);
};

struct Table2FE4A8 {
    struct VtblTable2FE4A8 *vtbl;
    struct Elem12_2FE4A8 *cells;
    s32 rows;
    s32 cols;
    const char **row_names;
    const char **col_names;
    const char *filename;
};

s32 av1_c2_002fe4a8(struct Table2FE4A8 *a0) {
    char msg[112];
    s32 magic;
    s32 len;
    void *fp;
    s32 i;
    s32 j;

    if (a0->cells == 0) {
        av1_c2_fn_003821d0(msg, (const char *)av1_c2_g_004146e0, a0->vtbl->get_name((u8 *)a0 + a0->vtbl->d48));
        av1_c2_fn_002d8620(msg);
        return 0;
    }
    av1_c2_fn_002fdfb8(a0);
    fp = av1_c2_fn_002867a0(a0->filename, 1, 0);
    if (fp == 0) {
        av1_c2_fn_003821d0(msg, (const char *)av1_c2_g_004146f8, a0->filename);
        av1_c2_fn_002d8620(msg);
        return 0;
    }

    magic = a0->vtbl->get_magic((u8 *)a0 + a0->vtbl->d50);
    av1_c2_fn_00286bd8(fp, &magic, 4);
    av1_c2_fn_00286bd8(fp, &a0->rows, 4);
    av1_c2_fn_00286bd8(fp, &a0->cols, 4);

    for (i = 0; i < a0->rows; i++) {
        len = av1_c2_fn_00381438(a0->row_names[i]) + 1;
        av1_c2_fn_00286bd8(fp, &len, 4);
        av1_c2_fn_00286bd8(fp, a0->row_names[i], len);
    }
    for (i = 0; i < a0->cols; i++) {
        len = av1_c2_fn_00381438(a0->col_names[i]) + 1;
        av1_c2_fn_00286bd8(fp, &len, 4);
        av1_c2_fn_00286bd8(fp, a0->col_names[i], len);
    }
    len = 12;
    av1_c2_fn_00286bd8(fp, &len, 4);
    for (i = 0; i < a0->rows; i++) {
        for (j = 0; j < a0->cols; j++) {
            av1_c2_fn_00286bd8(fp, &a0->cells[i * a0->cols + j], 12);
        }
    }
    if (fp != 0) {
        av1_c2_fn_00286720(fp, 3);
    }
    return 1;
}
struct Elem40_20A3C8 {
    u8 raw[40];
};

struct VtblTable20A3C8 {
    u8 pad0[0x48];
    s16 d48;
    u16 p4a;
    const char *(*get_name)(void *);
    s16 d50;
    u16 p52;
    s32 (*get_magic)(void *);
};

struct Table20A3C8 {
    struct VtblTable20A3C8 *vtbl;
    struct Elem40_20A3C8 *cells;
    s32 rows;
    s32 cols;
    const char **row_names;
    const char **col_names;
    const char *filename;
};

s32 av1_c2_0020a3c8(struct Table20A3C8 *a0) {
    char msg[112];
    s32 magic;
    s32 len;
    void *fp;
    s32 i;
    s32 j;

    if (a0->cells == 0) {
        av1_c2_fn_003821d0(msg, (const char *)av1_c2_g_00401a78, a0->vtbl->get_name((u8 *)a0 + a0->vtbl->d48));
        av1_c2_fn_002d8620(msg);
        return 0;
    }
    av1_c2_fn_00209e58(a0);
    fp = av1_c2_fn_002867a0(a0->filename, 1, 0);
    if (fp == 0) {
        av1_c2_fn_003821d0(msg, (const char *)av1_c2_g_00401a90, a0->filename);
        av1_c2_fn_002d8620(msg);
        return 0;
    }

    magic = a0->vtbl->get_magic((u8 *)a0 + a0->vtbl->d50);
    av1_c2_fn_00286bd8(fp, &magic, 4);
    av1_c2_fn_00286bd8(fp, &a0->rows, 4);
    av1_c2_fn_00286bd8(fp, &a0->cols, 4);

    for (i = 0; i < a0->rows; i++) {
        len = av1_c2_fn_00381438(a0->row_names[i]) + 1;
        av1_c2_fn_00286bd8(fp, &len, 4);
        av1_c2_fn_00286bd8(fp, a0->row_names[i], len);
    }
    for (i = 0; i < a0->cols; i++) {
        len = av1_c2_fn_00381438(a0->col_names[i]) + 1;
        av1_c2_fn_00286bd8(fp, &len, 4);
        av1_c2_fn_00286bd8(fp, a0->col_names[i], len);
    }
    len = 40;
    av1_c2_fn_00286bd8(fp, &len, 4);
    for (i = 0; i < a0->rows; i++) {
        for (j = 0; j < a0->cols; j++) {
            av1_c2_fn_00286bd8(fp, &a0->cells[i * a0->cols + j], 40);
        }
    }
    if (fp != 0) {
        av1_c2_fn_00286720(fp, 3);
    }
    return 1;
}
struct Vtbl282890 {
    u8 pad0[0x60];
    s16 d60;
    u16 p62;
    void (*fn64)(void *);
    s16 d68;
    u16 p6a;
    void (*fn6c)(void *);
};

struct S282890 {
    struct Vtbl282890 *vtbl;
    u8 pad[0x18];
    u8 init;
};

void av1_c2_00282890(struct S282890 *a0) {
    if (a0->init != 0) {
        a0->vtbl->fn64((u8 *)a0 + a0->vtbl->d60);
    } else {
        a0->init = 1;
        a0->vtbl->fn64((u8 *)a0 + a0->vtbl->d60);
        a0->vtbl->fn6c((u8 *)a0 + a0->vtbl->d68);
    }
}
struct Vtbl209F30 {
    u8 pad0[0x60];
    s16 d60;
    u16 p62;
    void (*fn64)(void *);
    s16 d68;
    u16 p6a;
    void (*fn6c)(void *);
};

struct S209F30 {
    struct Vtbl209F30 *vtbl;
    u8 pad[0x18];
    u8 init;
};

void av1_c2_00209f30(struct S209F30 *a0) {
    if (a0->init != 0) {
        a0->vtbl->fn64((u8 *)a0 + a0->vtbl->d60);
    } else {
        a0->init = 1;
        a0->vtbl->fn64((u8 *)a0 + a0->vtbl->d60);
        a0->vtbl->fn6c((u8 *)a0 + a0->vtbl->d68);
    }
}
struct Vtbl2FDF40 {
    u8 pad0[0x60];
    s16 d60;
    u16 p62;
    void (*fn64)(void *);
    s16 d68;
    u16 p6a;
    void (*fn6c)(void *);
};

struct S2FDF40 {
    struct Vtbl2FDF40 *vtbl;
    u8 pad[0x18];
    u8 init;
};

void av1_c2_002fdf40(struct S2FDF40 *a0) {
    if (a0->init != 0) {
        a0->vtbl->fn64((u8 *)a0 + a0->vtbl->d60);
    } else {
        a0->init = 1;
        a0->vtbl->fn64((u8 *)a0 + a0->vtbl->d60);
        a0->vtbl->fn6c((u8 *)a0 + a0->vtbl->d68);
    }
}
