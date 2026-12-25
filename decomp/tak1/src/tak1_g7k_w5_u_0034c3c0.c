#include "ps2_types.h"

extern void *av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_00380c84(void *dst, const void *src, s32 len);

struct SubA_34c3c0 {
    u32 f0;
    u32 f4;
    u8 pad8[0x14 - 0x8];
};

struct SubB_34c3c0 {
    u32 f0;
    u32 f4;
    s32 count;
    u32 fc;
    u32 f10;
};

struct Data_34c3c0 {
    u8 pad0[0xc];
    s32 count_a;
    s32 count_b;
    u32 f14;
    struct SubA_34c3c0 *arr_a;
    struct SubB_34c3c0 *arr_b;
};

struct Self_34c3c0 {
    u8 pad0[0x8];
    struct Data_34c3c0 *data;
};

static inline void fixup_field(u32 *p) {
    if (*p != 0) {
        *p = *p + (u32)(size_t)p + 1;
    }
}

s32 func_0034C3C0(struct Self_34c3c0 *self, const void *src, s32 size) {
    s32 i;

    if (self->data != 0) {
        av1_fn_0021d348(self->data);
    }
    self->data = (struct Data_34c3c0 *)av1_fn_0021d208(size);
    if (self->data == 0) {
        return 0;
    }
    av1_fn_00380c84(self->data, src, size);
    if (self->data->f14 != 0) {
        self->data->f14 = (u32)(size_t)((u8 *)&self->data->f14 + self->data->f14 + 1);
    }
    if (self->data->arr_a != 0) {
        self->data->arr_a = (struct SubA_34c3c0 *)((u8 *)&self->data->arr_a + (u32)(size_t)self->data->arr_a + 1);
    }
    if (self->data->arr_b != 0) {
        self->data->arr_b = (struct SubB_34c3c0 *)((u8 *)&self->data->arr_b + (u32)(size_t)self->data->arr_b + 1);
    }
    for (i = 0; i < self->data->count_a; i++) {
        fixup_field(&self->data->arr_a[i].f0);
        if (self->data->arr_a[i].f4 != 0) {
            self->data->arr_a[i].f4 = (u32)(size_t)((u8 *)&self->data->arr_a[i].f4 + self->data->arr_a[i].f4 + 1);
        }
    }
    for (i = 0; i < self->data->count_b; i++) {
        s32 j;
        fixup_field(&self->data->arr_b[i].f0);
        if (self->data->arr_b[i].f10 != 0) {
            self->data->arr_b[i].f10 = (u32)(size_t)((u8 *)&self->data->arr_b[i].f10 + self->data->arr_b[i].f10 + 1);
        }
        for (j = 0; j < self->data->arr_b[i].count; j++) {
            fixup_field(&((u32 *)(size_t)self->data->arr_b[i].f10)[j]);
        }
    }
    return 1;
}
