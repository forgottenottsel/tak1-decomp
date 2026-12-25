#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void av1_s9w17s4_fn_0021d2b8(void *a0);
extern void av1_s9w17s4_fn_0021d348(void *a0);
extern void av1_s9w17s4_fn_0022ee80(u8 *arg0, s32 arg1);
extern void av1_s9w17s4_fn_00380e38(void *dst, s32 val, u32 len);
#ifdef __cplusplus
}
#endif

struct Av1Arr22a578 {
    u8 **data;
    s32 count;
    s32 cap;
    u8 padC[4];
    u8 flag10;
    inline u8 **get(s32 idx) {
        if (idx < 0) {
            idx = count - 1;
        } else if (idx >= count) {
            return 0;
        }
        return data + idx;
    }
    inline void clear() {
        if (flag10 != 0) {
            if (data != 0) {
                av1_s9w17s4_fn_00380e38(data, 0, (u32)cap << 2);
            }
        }
        count = 0;
    }
};

struct Av1Wrap22a578 {
    struct Av1Arr22a578 *arr;
    s32 active;
    inline void destroy() {
        struct Av1Arr22a578 *a;
        if (active != 0) {
            u32 n = (u32)arr->count;
            u32 i;
            for (i = 0; i < n; i++) {
                u8 *item = *arr->get((s32)i);
                if (item != 0) {
                    av1_s9w17s4_fn_0022ee80(item, 3);
                }
            }
        }
        arr->clear();
        a = arr;
        if (a != 0) {
            if (a->data != 0) {
                av1_s9w17s4_fn_0021d2b8(a->data);
            }
            av1_s9w17s4_fn_0021d2b8(a);
        }
    }
};

struct Av1Obj22a578 {
    u8 pad0[8];
    struct Av1Wrap22a578 f8;
    u8 pad10[4];
    void *f14;
    u8 pad18[4];
    void *f1c;
    u8 pad20[4];
    void *f24;
};

#ifdef __cplusplus
extern "C" {
#endif

void av1_s9w17s4_0022a578(void *arg0, s32 flags) {
    struct Av1Obj22a578 *self = (struct Av1Obj22a578 *)arg0;

    if (self->f14 != 0) {
        av1_s9w17s4_fn_0021d348(self->f14);
    }
    if (self->f1c != 0) {
        av1_s9w17s4_fn_0021d348(self->f1c);
    }
    if (self->f24 != 0) {
        av1_s9w17s4_fn_0021d348(self->f24);
    }
    self->f8.destroy();
    if (flags & 1) {
        av1_s9w17s4_fn_0021d2b8(self);
    }
}

#ifdef __cplusplus
}
#endif
