#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_00381438(const char *s);
extern s32 func_003821d0(char *str, const char *fmt, ...);
extern u8 g_004107b0[];
extern void *func_0021d208(s32 a0);
extern void func_0021d2b8(void *a0);
extern void func_00380c84(void *dst, const void *src, s32 len);
extern void func_00380d34(void *dst, const void *src, s32 len);
extern void func_00380e38(void *dst, s32 val, u32 len);

typedef struct Elem {
    u8 b[4];
} Elem;

typedef struct Light {
    u8 pad00[0x60];
    f32 f60;
    u8 pad64[0xc];
    u32 f70;
    char name[0x40];
} Light;

typedef struct Array {
    s32 data; /* Light ** */
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero_init;
    u8 pad11[7];
} Array;

typedef struct Mgr {
    s32 f00;
    s32 count;
    u8 pad08[0x10];
    Array arr;
    s32 next_id;
} Mgr;

static inline void array_insert(Array *arr, s32 idx, Light *const *val) {
    if (idx < 0 || idx > arr->count) {
        idx = arr->count;
    }

    if (arr->count == arr->cap) {
        s32 old_bytes = arr->count * 4;
        s32 new_bytes = (arr->count + arr->grow) * 4;
        Light **new_data = (Light **)func_0021d208(new_bytes);
        if (new_data == 0) {
            return;
        }
        if (arr->data != 0) {
            func_00380c84(new_data, (Light **)PS2_PTR(arr->data), old_bytes);
            if (arr->data != 0) {
                func_0021d2b8((Light **)PS2_PTR(arr->data));
            }
        }
        arr->data = PS2_ADDR(new_data);
        arr->cap += arr->grow;
        if (arr->zero_init != 0) {
            func_00380e38((u8 *)new_data + old_bytes, 0, (u32)(new_bytes - old_bytes));
        }
    }

    {
        Light **slot = &((Light **)PS2_PTR(arr->data))[idx];
        s32 tail = arr->count - idx;
        if (tail != 0) {
            func_00380d34(slot + 1, slot, tail * 4);
        }
        *(Elem *)slot = *(const Elem *)val;
        arr->count++;
    }
}

void func_0028FC58(Mgr *self, Light *light) {
    char buf[32];
    s32 len;

    func_003821d0(buf, (const char *)g_004107b0, self->next_id);
    func_00380e38(light->name, 0, 0x40);
    len = func_00381438(buf);
    func_00380c84(light->name, buf, len);
    light->f60 = 1.0f;
    light->f70 &= ~1u;

    array_insert(&self->arr, self->count, &light);
    *(Light **)((u8 *)PS2_PTR(self->arr.data) + (self->count << 2)) = light;
    self->count++;
}
