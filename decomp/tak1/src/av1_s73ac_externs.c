#include "ps2_types.h"

#if !defined(__mips__)
#include <stdarg.h>
#include <string.h>

typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S73U128;

typedef struct {
    u8 *ptr;
    u8 pad[12];
} Av1S73LuiPtr;

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S73AcPtr32Slot;

#define AV1_S73AC_PTR32_CAP 4096U
static Av1S73AcPtr32Slot av1_s73ac_ptr32_table[AV1_S73AC_PTR32_CAP];
static u32 av1_s73ac_ptr32_cursor = 0U;

static void av1_s73ac_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S73AC_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S73AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S73AC_PTR32_CAP - 1U);
        if (av1_s73ac_ptr32_table[slot].key == key || av1_s73ac_ptr32_table[slot].key == 0U) {
            av1_s73ac_ptr32_table[slot].key = key;
            av1_s73ac_ptr32_table[slot].p32 = p32;
            av1_s73ac_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s73ac_ptr32_cursor & (AV1_S73AC_PTR32_CAP - 1U);
        av1_s73ac_ptr32_cursor++;
        av1_s73ac_ptr32_table[slot].key = key;
        av1_s73ac_ptr32_table[slot].p32 = p32;
        av1_s73ac_ptr32_table[slot].val = val;
    }
}

static int av1_s73ac_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src;
    uintptr_t key;
    u32 raw32 = 0U;
    u32 idx;
    u32 probe;
    if (base == NULL || out_val == NULL || out_raw32 == NULL) {
        return 0;
    }
    src = (const u8 *)base + (s64)off;
    key = (uintptr_t)src;
    idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S73AC_PTR32_CAP - 1U);
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    if (raw32 == 0U) {
        return 0;
    }
    for (probe = 0U; probe < AV1_S73AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S73AC_PTR32_CAP - 1U);
        if (av1_s73ac_ptr32_table[slot].key == key) {
            if (av1_s73ac_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s73ac_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s73ac_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s73ac_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73ac_ptr32_read(const void *base, s32 off);
void *av1_s73ac_ptr_read(const void *base, s32 off);

void av1_s73ac_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (val != NULL) ? (((u32)(uintptr_t)val) | 1U) : 0U;
    memcpy(dst, &p32, sizeof(p32));
    av1_s73ac_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s73ac_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s73ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

void *av1_s73ac_ptr_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s73ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

typedef struct {
    void *a;
    u8 b;
} Av1S73Tbl8;

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad2[0xc];
} Av1S73Entry32;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Av1S73Flag12;

typedef struct {
    u32 a;
    u32 b;
} Av1S73Blk8;

typedef struct {
    u32 w[9];
} Av1S73Cfg36;

typedef struct {
    u8 flag;
    u8 pad[15];
    u8 data[32];
} Av1S73Entry48;

typedef struct {
    const void *name;
    u32 f4;
    s32 id;
} Av1S73NameId12;

typedef struct {
    s32 a;
    s32 b;
    f32 c;
} Av1S73Scale12;

typedef struct {
    u32 f0;
    void *f4;
    u32 pad[5];
} Av1S73Entry28;

s32 av1_s73ac_0010d060(void *a0, void *a1, s32 a2, void *a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }
s32 av1_s73ac_0011ecc8(void) { return 0; }
void av1_s73ac_0011f118(void) { }
s32 av1_s73ac_00122298(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s73ac_00122c08(void *a0, void *a1, u8 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00122d18(void *a0, void *a1, u8 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00122e28(void *a0, void *a1, u8 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_001232b0(void *a0, s32 a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s73ac_001233c8(void *a0, s32 a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s73ac_00123770(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void av1_s73ac_001237a0(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
s32 av1_s73ac_00123850(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }
s32 av1_s73ac_001238f8(void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
void av1_s73ac_00123920(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00124080(void *a0, s32 a1, f32 f0, s32 a2) { (void)a0; (void)a1; (void)f0; (void)a2; }
void av1_s73ac_00123948_unused(void) { }
s32 av1_s73ac_00123948(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s73ac_00124220(void *a0, const void *a1, s32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
void av1_s73ac_00124280(void *a0) { (void)a0; }
void av1_s73ac_0012da80(void *a0) { (void)a0; }
void *av1_s73ac_00136bf0(void) { return NULL; }
void *av1_s73ac_00136bf8(void *a0, Av1S73U128 a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s73ac_00136e80(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_00137c18(void *a0, s32 a1, f32 f0) { (void)a0; (void)a1; (void)f0; }
void av1_s73ac_00138808(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_0013dc50(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_0013dd08(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00141040(void *a0, s32 a1) { (void)a0; (void)a1; }
u8 av1_s73ac_0014e660(void *a0, Av1S73U128 a1) { (void)a0; (void)a1; return 0U; }
void av1_s73ac_0014fbf8(void *a0) { (void)a0; }
void *av1_s73ac_00151690(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s73ac_00151640(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_001584a8(void *a0, void *a1, s32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
void av1_s73ac_0018e4b8(void *a0) { (void)a0; }
void av1_s73ac_00182e08(void *a0) { (void)a0; }
void av1_s73ac_00183c70(void *a0) { (void)a0; }
void av1_s73ac_00185ed8(void *a0) { (void)a0; }
s32 av1_s73ac_0018e1c0(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void av1_s73ac_0018fa18(void *a0) { (void)a0; }
void av1_s73ac_001781a0(void) { }
void av1_s73ac_00190578(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_001943b8(void *a0) { (void)a0; }
void *av1_s73ac_001939e8(void *a0) { (void)a0; return NULL; }
void av1_s73ac_00193ce8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_00193e08(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s73ac_001947b0(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s73ac_001947e8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_00195de0(void) { }
void av1_s73ac_00195de8(void) { }
void av1_s73ac_00196fa8(void) { }
s32 av1_s73ac_00199388(void *a0) { (void)a0; return 0; }
s32 av1_s73ac_0019d738(void *a0) { (void)a0; return 0; }
void *av1_s73ac_0019d7a0(void *a0) { (void)a0; return NULL; }
void av1_s73ac_0019e330(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_001a0b38(void *a0) { (void)a0; }
void av1_s73ac_001a4280(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_001a4f18(void *a0) { (void)a0; }
void av1_s73ac_001a9fa8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_001a42e0(void) { }
void av1_s73ac_001aff00(void *a0) { (void)a0; }
void av1_s73ac_001afee8(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_001b0088(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_001b1bd8(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_001b1d10(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s73ac_001b9470(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s73ac_001b3588(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_001b3750(void *a0) { (void)a0; }
s32 av1_s73ac_001b46e8(void *a0, f32 *f0, f32 *f1) { (void)a0; (void)f0; (void)f1; return 0; }
void av1_s73ac_001b9458(void *a0, void *a1) { (void)a0; (void)a1; }
u8 av1_s73ac_001b9440(void *a0) { (void)a0; return 0U; }
void *av1_s73ac_001b94d0(void *a0) { (void)a0; return NULL; }
void av1_s73ac_001be1d8(void *a0, const void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s73ac_001be208(void *a0, const void *a1, s32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
void av1_s73ac_001be388(void *a0) { (void)a0; }
void av1_s73ac_001be4d0(void *a0) { (void)a0; }
s32 av1_s73ac_001bfbb0(void *a0, void *a1, s32 a2, s32 *a3, s32 a4, f32 f0, f32 f1) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)f0; (void)f1; return 0; }
s32 av1_s73ac_001c0c98(void *a0) { (void)a0; return 0; }
void *av1_s73ac_001c1950(Av1S73U128 a0) { (void)a0; return NULL; }
void av1_s73ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s73ac_001c28c8(void *a0) { (void)a0; }
void av1_s73ac_001c2a80(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_001c2b60(void *a0) { (void)a0; }
void av1_s73ac_001c39d0(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_001c3ad8(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s73ac_001c4338(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s73ac_001c48a8(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_001c2518(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_001c44f0(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s73ac_001c4ad8(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s73ac_001c5f80(void *a0) { (void)a0; return NULL; }
void av1_s73ac_001d7678(void *a0) { (void)a0; }
void av1_s73ac_001dbb08(void *a0) { (void)a0; }
void av1_s73ac_001f4060(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_001f40b0(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_001f6588(void *a0) { (void)a0; }
void av1_s73ac_001f66d0(void *a0) { (void)a0; }
void av1_s73ac_001f67a8(void *a0) { (void)a0; }
void av1_s73ac_001f76e0(void *a0) { (void)a0; }
void av1_s73ac_001f9048(void *a0) { (void)a0; }
void av1_s73ac_001fea10(void *a0) { (void)a0; }
void av1_s73ac_001feeb8(void *a0) { (void)a0; }
void av1_s73ac_00203660(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_002083b8(void *a0) { (void)a0; }
void *av1_s73ac_0021ca78(s32 sz, s32 align, s32 flags) { (void)sz; (void)align; (void)flags; return NULL; }
f32 av1_s73ac_002249d0(f32 f0) { (void)f0; return 0.0f; }
f32 av1_s73ac_002249e0(void *a0, f32 f0) { (void)a0; (void)f0; return 0.0f; }
void av1_s73ac_002881e0(const void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00288230(const void *a0, Av1S73U128 a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00288420(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s73ac_0029d018(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73ac_002be650(void *a0, s32 a1, const void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s73ac_002c0568(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s73ac_002c26f0(s32 a0, void (*fn)(void), void *a2, s32 a3, s32 a4, s32 a5, void *a6) { (void)a0; (void)fn; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s73ac_002c3848(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s73ac_002c5ea0(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s73ac_002c6028(void *a0) { (void)a0; }
void av1_s73ac_002c6048(void *a0, s32 a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_002c6130(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s73ac_002c67e8(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s73ac_002c6af8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_002db940(void *a0) { (void)a0; }
void *av1_s73ac_002dcd88(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s73ac_002dcdb8(void *a0, u8 a1) { (void)a0; (void)a1; return NULL; }
void av1_s73ac_00355698(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_00380e38(void *dst, s32 c, s32 n) { (void)dst; (void)c; (void)n; }
s32 av1_s73ac_00381438(const void *s) { (void)s; return 0; }
void av1_s73ac_002a2f48_13(const void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, s32 a8) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)f0; (void)f1; (void)f2; (void)f3; (void)a8; }
void av1_s73ac_001c7368(void *a0) { (void)a0; }
void av1_s73ac_001c8f28(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_001d21d0(void *a0) { (void)a0; }
void av1_s73ac_001d3588(void *a0) { (void)a0; }
void av1_s73ac_001dc030(void *a0) { (void)a0; }
void av1_s73ac_001dc090(void *a0, void *a1, s32 a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s73ac_001dc768(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_001e0548(void *a0) { (void)a0; }
void av1_s73ac_001e16b0(void *a0) { (void)a0; }
s32 av1_s73ac_001e1768(void *a0) { (void)a0; return 0; }
void av1_s73ac_001e5fb0(void *a0) { (void)a0; }
void av1_s73ac_001e71c8(void *a0) { (void)a0; }
void av1_s73ac_001e72b8(void *a0) { (void)a0; }
void av1_s73ac_001f1d90(void *a0) { (void)a0; }
void av1_s73ac_001f22e8(void *a0) { (void)a0; }
void av1_s73ac_001f2348(void *a0, void *a1, f32 f0, f32 f1, f32 f2) { (void)a0; (void)a1; (void)f0; (void)f1; (void)f2; }
s32 av1_s73ac_001f4338(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s73ac_001f6f08(void *a0) { (void)a0; }
s32 av1_s73ac_001f7f20(void *a0) { (void)a0; return 0; }
void av1_s73ac_001f9218(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s73ac_001fe190_p(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
s32 av1_s73ac_00205dc8(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }
void av1_s73ac_00206b30(void *a0) { (void)a0; }
void av1_s73ac_00206bd0(void *a0) { (void)a0; }
void av1_s73ac_002084d0(void *a0) { (void)a0; }
void av1_s73ac_00208d90(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_00209d08(void *a0) { (void)a0; }
void av1_s73ac_002174f0(const char *fmt, ...) { (void)fmt; }
void av1_s73ac_0021d098(void *a0) { (void)a0; }
void *av1_s73ac_0021d158(s32 sz) { (void)sz; return NULL; }
void *av1_s73ac_0021d208(s32 sz) { (void)sz; return NULL; }
void av1_s73ac_0021d2b8(void *a0) { (void)a0; }
void av1_s73ac_0021d348(void *a0) { (void)a0; }
s32 av1_s73ac_0021ff30(void) { return 0; }
void av1_s73ac_00224250(void *a0) { (void)a0; }
void av1_s73ac_00224310(void *a0) { (void)a0; }
void av1_s73ac_00224a40(void *a0, s32 a1, f32 f0) { (void)a0; (void)a1; (void)f0; }
void av1_s73ac_00224a50(void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s73ac_00226b80(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s73ac_0022a780(void *a0, const char *fmt, ...) { (void)a0; (void)fmt; }
void av1_s73ac_0022a950(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_0022af58(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_0022bbe8(void *a0, void *a1, void *a2, void *a3, s32 a4, s32 a5, u32 a6, s32 a7) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; }
void av1_s73ac_00268f78(void *a0, s32 a1) { (void)a0; (void)a1; }
f32 av1_s73ac_0027b490(void *a0) { (void)a0; return 0.0f; }
void av1_s73ac_00287fe0(void *a0, void *a1, f32 f0, f32 f1) { (void)a0; (void)a1; (void)f0; (void)f1; }
void av1_s73ac_002880b0(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s73ac_00288208(void *a0, void *a1, void *a2, f32 f0, f32 f1) { (void)a0; (void)a1; (void)a2; (void)f0; (void)f1; }
s32 av1_s73ac_00288340(void *a0) { (void)a0; return 0; }
void av1_s73ac_002883d0(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_00288480(void *a0) { (void)a0; }
void av1_s73ac_0028e390(void *a0) { (void)a0; }
void av1_s73ac_0028e3a0(void *a0) { (void)a0; }
void av1_s73ac_0028eed8(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73ac_0029c5e0(void *a0, void *a1, void *a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; return NULL; }
void av1_s73ac_002a2f48(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)f0; (void)f1; (void)f2; (void)f3; }
void av1_s73ac_002a8ba0(void *a0) { (void)a0; }
void av1_s73ac_002aa0b8(void *a0) { (void)a0; }
void av1_s73ac_002b2da0(void *a0) { (void)a0; }
void *av1_s73ac_002b8c28(void *a0) { (void)a0; return NULL; }
void av1_s73ac_002bdf98(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_002bdfe0(void *a0, void *a1, f32 f0) { (void)a0; (void)a1; (void)f0; }
void *av1_s73ac_002be098(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
f32 av1_s73ac_002be0f8(void *a0) { (void)a0; return 0.0f; }
f32 av1_s73ac_002be0f8_p(void *a0, void *a1) { (void)a0; (void)a1; return 0.0f; }
void *av1_s73ac_002be150(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
s32 av1_s73ac_002be530(void *a0, void *a1, const void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s73ac_002bfd60(void *a0) { (void)a0; }
void av1_s73ac_002bf9a0(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_002c0900(void *a0, void *a1, const void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_002c3630(void *a0) { (void)a0; }
void av1_s73ac_002c3768(void *a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73ac_002c3920(void *a0, void *a1, void *a2, void *a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s73ac_002c3a80(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s73ac_002c4578(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_002c4b80(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s73ac_002c5ee0(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s73ac_002c6488(void) { }
void *av1_s73ac_002c6488_p(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void av1_s73ac_002c6828(void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s73ac_002df5d8(void *a0) { (void)a0; return NULL; }
void *av1_s73ac_002eeab8(void *a0) { (void)a0; return NULL; }
void av1_s73ac_002eea88(void *a0, void *a1) { (void)a0; (void)a1; }
f32 av1_s73ac_002d27d0(void *a0) { (void)a0; return 1.0f; }
void av1_s73ac_002dc8b8(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_002eff58(void *a0) { (void)a0; }
void av1_s73ac_002eff90(void *a0) { (void)a0; }
s32 av1_s73ac_002effe0(void *a0) { (void)a0; return 0; }
void av1_s73ac_0030b688(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_0030bc98(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_0030d218(void *a0) { (void)a0; }
void av1_s73ac_0030d7f8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_0030e3a8(void *a0) { (void)a0; }
void av1_s73ac_0030ed78(void) { }
u32 av1_s73ac_00310d88(void *a0) { (void)a0; return 0U; }
void av1_s73ac_0031e248(void *a0, void *a1, void *a2, void *a3, void *a4, f32 f0) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)f0; }
void av1_s73ac_00324b80(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_00324cb8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_0032b8f8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73ac_0032b900(void *a0) { (void)a0; }
void av1_s73ac_0032d7e0(void *a0) { (void)a0; }
void av1_s73ac_0032ee80(void *a0) { (void)a0; }
void av1_s73ac_0032f068(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_00343ab0(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73ac_0034b9a8(void *a0, const void *a1, s32 a2, f32 f0, f32 f1) { (void)a0; (void)a1; (void)a2; (void)f0; (void)f1; }
void av1_s73ac_0034df28(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s73ac_0034e128(void *a0) { (void)a0; }
void av1_s73ac_0034e1d8(void *a0) { (void)a0; }
s32 av1_s73ac_00366510(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s73ac_00380ef8(void *dst, const void *src) { (void)dst; (void)src; }
s32 av1_s73ac_003811d0(const void *a, const void *b) { (void)a; (void)b; return 0; }
void av1_s73ac_00381908(void *dst, const void *src, s32 n) { (void)dst; (void)src; (void)n; }
void av1_s73ac_003821d0(void *dst, const char *fmt, ...) { (void)dst; (void)fmt; }
s32 av1_s73ac_00385298(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s73ac_00385390(const void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }

void *av1_s73ac_arr_003ded38[64] = {NULL};
Av1S73Entry28 av1_s73ac_arr_003ded38_t[64] = {0};
void *av1_s73ac_arr_003e27c0[64] = {NULL};
Av1S73Scale12 av1_s73ac_arr_003e29b0[4] = {{0, 0, 0.0f}, {0, 0, 0.0f}, {0, 0, 0.0f}, {0, 0, 0.0f}};
Av1S73Entry32 av1_s73ac_arr_003e2d58[64] = {0};
void *av1_s73ac_arr_003e3450[64] = {NULL};
void *av1_s73ac_arr_003e3868[64] = {NULL};
void *av1_s73ac_arr_003e38b8[64] = {NULL};
u8 av1_s73ac_str_003f8fc0[64] = {0};
u8 av1_s73ac_str_003f8ff0[64] = {0};
u8 av1_s73ac_str_003f9388[64] = {0};
u8 av1_s73ac_str_003f93c0[64] = {0};
u8 av1_s73ac_str_003f96b8[64] = {0};
u8 av1_s73ac_str_003f96d0[64] = {0};
u8 av1_s73ac_str_003f96e8[64] = {0};
u8 av1_s73ac_str_003f94e8[64] = {0};
u8 av1_s73ac_str_003f3bd0[64] = {0};
u8 av1_s73ac_str_003fc358[64] = {0};
u8 av1_s73ac_str_003fc448[64] = {0};
u8 av1_s73ac_str_003fc460[64] = {0};
u8 av1_s73ac_str_003f9bc0[64] = {0};
Av1S73Cfg36 av1_s73ac_g_003fbfc8 = {0};
Av1S73Cfg36 av1_s73ac_g_003fc028 = {0};
Av1S73Tbl8 av1_s73ac_tbl_003fc0b0[64] = {0};
u8 av1_s73ac_vt_003fe3f8[64] = {0};
u8 av1_s73ac_vt_003fe4c0[64] = {0};
u8 av1_s73ac_vt_003fe4e0[64] = {0};
u8 av1_s73ac_vt_003fe588[64] = {0};
u8 av1_s73ac_vt_003fead8[64] = {0};
u8 av1_s73ac_vt_003feb80[64] = {0};
u8 av1_s73ac_vt_003feba0[64] = {0};
u8 av1_s73ac_vt_003fed68[64] = {0};
u8 av1_s73ac_vt_003fedb0[64] = {0};
u8 av1_s73ac_vt_003fedd0[64] = {0};
u8 av1_s73ac_vt_003fee78[64] = {0};
u8 av1_s73ac_vt_003ff2d0[64] = {0};
u8 av1_s73ac_vt_003ff2f0[64] = {0};
u8 av1_s73ac_vt_003ff398[64] = {0};
u8 av1_s73ac_vt_004001c0[64] = {0};
u8 av1_s73ac_vt_004001e0[64] = {0};
u8 av1_s73ac_vt_00400288[64] = {0};
u8 av1_s73ac_vt_00400450[64] = {0};
u8 av1_s73ac_vt_00400470[64] = {0};
u8 av1_s73ac_vt_00400518[64] = {0};
u8 av1_s73ac_vt_004006e0[64] = {0};
u8 av1_s73ac_vt_004007a8[64] = {0};
u8 av1_s73ac_vt_004007c8[64] = {0};
u8 av1_s73ac_vt_00400870[64] = {0};
u8 av1_s73ac_vt_00401620[64] = {0};
u8 av1_s73ac_vt_004017d8[64] = {0};
u8 av1_s73ac_vt_004019b0[64] = {0};
u8 av1_s73ac_vt_004019c0[64] = {0};
u8 av1_s73ac_vt_00401a40[64] = {0};
u8 av1_s73ac_vt_00401bb0[64] = {0};
u8 av1_s73ac_vt_00402af8[64] = {0};
u8 av1_s73ac_vt_00402b28[64] = {0};
u8 av1_s73ac_vt_00403798[64] = {0};
u8 av1_s73ac_vt_00403860[64] = {0};
u8 av1_s73ac_vt_00403880[64] = {0};
u8 av1_s73ac_vt_00403928[64] = {0};
u8 av1_s73ac_vt_00403bd0[64] = {0};
u8 av1_s73ac_vt_00403cc0[64] = {0};
u8 av1_s73ac_vt_00403e70[64] = {0};
u8 av1_s73ac_vt_004040f0[64] = {0};
u8 av1_s73ac_vt_00404360[64] = {0};
u8 av1_s73ac_vt_004043a0[64] = {0};
u8 av1_s73ac_vt_00408eb0[64] = {0};
Av1S73NameId12 av1_s73ac_arr_0040a930[32] = {0};
Av1S73Flag12 av1_s73ac_arr_0040d028[64] = {0};
Av1S73Flag12 av1_s73ac_arr_0040d0b8[64] = {0};
u8 av1_s73ac_vt_0040df30[64] = {0};
u8 av1_s73ac_vt_00411728[64] = {0};
u8 av1_s73ac_str_00420418[64] = {0};
u8 av1_s73ac_str_00420af0[64] = {0};
u8 av1_s73ac_g_00421618 = 0U;
u8 av1_s73ac_g_00421619 = 0U;
u8 av1_s73ac_g_0042161a = 0U;
void *av1_s73ac_g_0042161c = NULL;
void *av1_s73ac_g_00421620 = NULL;
u8 av1_s73ac_g_00421628_lui[64] = {0};
u8 *av1_s73ac_g_00421628 = NULL;
u8 av1_s73ac_str_00421cb0[64] = {0};
u8 *av1_s73ac_g_00421f38 = NULL;
u64 av1_s73ac_g_00422160 = 0U;
u8 av1_s73ac_str_00423418[64] = {0};
u8 av1_s73ac_str_00423d68[64] = {0};
f32 av1_s73ac_g_00423ea0 = 0.0f;
u32 av1_s73ac_g_00423ec8 = 0U;
u8 av1_s73ac_str_00423ed0[64] = {0};
u8 av1_s73ac_str_00423ee0[64] = {0};
u8 av1_s73ac_str_00423f10[64] = {0};
u8 av1_s73ac_str_00424020[64] = {0};
u8 av1_s73ac_str_00424060[64] = {0};
u8 av1_s73ac_str_00424070[64] = {0};
u8 *av1_s73ac_g_00424098 = NULL;
u32 av1_s73ac_arr_004240c8[16] = {0U};
u8 av1_s73ac_str_00424178[64] = {0};
u8 av1_s73ac_str_00424188[64] = {0};
u8 av1_s73ac_str_00424198[64] = {0};
u8 *av1_s73ac_g_0042429c = NULL;
u8 av1_s73ac_str_00424568[64] = {0};
u8 av1_s73ac_str_00424570[64] = {0};
u8 av1_s73ac_str_00424578[64] = {0};
u8 av1_s73ac_str_00424588[64] = {0};
u8 *av1_s73ac_g_00424b48 = NULL;
u32 av1_s73ac_g_00424b4c = 0U;
u32 av1_s73ac_g_00424c98 = 0U;
void *av1_s73ac_g_00424c9c = NULL;
u8 av1_s73ac_str_004257f0[64] = {0};
Av1S73Blk8 av1_s73ac_g_00425800 = {0};
u8 *av1_s73ac_g_00425f2c = NULL;
u8 *av1_s73ac_g_00426074 = NULL;
u8 av1_s73ac_str_004262f0[64] = {0};
u8 av1_s73ac_str_00426520[64] = {0};
Av1S73Blk8 av1_s73ac_g_00426c90 = {0};
u8 av1_s73ac_g_00425b20[16] = {0};
u8 av1_s73ac_g_00425df0[16] = {0};
u8 av1_s73ac_str_00421d60[64] = {0};
u8 *av1_s73ac_g_00423460 = NULL;
u8 av1_s73ac_str_00423c50[64] = {0};
u8 av1_s73ac_str_00423cf0[64] = {0};
u8 av1_s73ac_str_00423cf8[64] = {0};
u8 av1_s73ac_str_00423ee8[64] = {0};
u8 av1_s73ac_str_00423ef8[64] = {0};
u8 av1_s73ac_str_00423f08[64] = {0};
u8 av1_s73ac_str_00423fd8[64] = {0};
u8 av1_s73ac_str_00423fe8[64] = {0};
u8 *av1_s73ac_g_0042409c = NULL;
u8 av1_s73ac_str_004240a8[64] = {0};
s32 av1_s73ac_g_00425f28 = 0;
u8 av1_s73ac_str_00426128[64] = {0};
u8 av1_s73ac_str_00426138[64] = {0};
u8 *av1_s73ac_g_00427268 = NULL;
f32 av1_s73ac_g_00428184 = 0.0f;
void *av1_s73ac_g_0042d284 = NULL;
Av1S73LuiPtr av1_s73ac_g_0042d284_lui = {0};
void *av1_s73ac_arr_0042d284_lui[4] = {NULL};
void *av1_s73ac_g_0042d288 = NULL;
Av1S73LuiPtr av1_s73ac_g_0042d288_lui = {0};
void *av1_s73ac_arr_0042d288_lui[4] = {NULL};
void *av1_s73ac_arr_0042ad84_lui[4] = {NULL};
void *av1_s73ac_arr_0042820c_lui[4] = {NULL};
void *av1_s73ac_arr_004283ac_lui[4] = {NULL};
void *av1_s73ac_arr_0042ae8c_lui[4] = {NULL};
u8 av1_s73ac_str_0042e480[64] = {0};
u8 av1_s73ac_str_0042e4c0[64] = {0};
u8 av1_s73ac_str_00426dc0[64] = {0};
u8 av1_s73ac_str_00426dd8[64] = {0};
u8 av1_s73ac_str_00426e38[64] = {0};
u8 av1_s73ac_str_00426e48[64] = {0};
u8 *av1_s73ac_g_00426fb8 = NULL;
u64 av1_s73ac_g_00427098 = 0U;
u8 *av1_s73ac_g_0042820c = NULL;
Av1S73LuiPtr av1_s73ac_g_0042820c_lui = {0};
u32 av1_s73ac_g_00428210 = 0U;
u8 *av1_s73ac_g_004283ac = NULL;
Av1S73LuiPtr av1_s73ac_g_004283ac_lui = {0};
u32 av1_s73ac_g_0042ad48_lui[4] = {0U};
u32 av1_s73ac_g_0042ad4c = 0U;
u8 *av1_s73ac_g_0042ad84 = NULL;
Av1S73LuiPtr av1_s73ac_g_0042ad84_lui = {0};
Av1S73LuiPtr av1_s73ac_g_0042ae8c_lui = {0};
f32 av1_s73ac_g_0042b848 = 0.0f;
f32 av1_s73ac_g_0042b860 = 0.0f;
u8 *av1_s73ac_g_0042b988 = NULL;
Av1S73LuiPtr av1_s73ac_g_0042b988_lui = {0};
u32 av1_s73ac_g_0042c6a0_lui[4] = {0U};
u32 av1_s73ac_g_0042c6e8 = 0U;
u32 av1_s73ac_g_0042c800 = 0U;
u32 av1_s73ac_g_0042c804_lui[4] = {0U};
u32 av1_s73ac_g_0042c820 = 0U;
u32 av1_s73ac_g_0042c820_lui[4] = {0U};
u32 av1_s73ac_arr_0042c820_lui[4] = {0U};
u32 av1_s73ac_g_0042c824_lui[4] = {0U};
u32 av1_s73ac_g_0042c850 = 0U;
u32 av1_s73ac_arr_0042c850_lui[4] = {0U};
u32 av1_s73ac_g_0042c854_lui[4] = {0U};
u32 av1_s73ac_arr_0042c890_lui[4] = {0U};
u32 av1_s73ac_g_0042c8b0 = 0U;
u32 av1_s73ac_arr_0042c8b0_lui[4] = {0U};
u32 av1_s73ac_g_0042c8d0 = 0U;
u32 av1_s73ac_g_0042c8d4_lui[4] = {0U};
u32 av1_s73ac_g_0042c8f0 = 0U;
u32 av1_s73ac_arr_0042c900_lui[4] = {0U};
u32 av1_s73ac_g_0042c940 = 0U;
u32 av1_s73ac_g_0042c970 = 0U;
u32 av1_s73ac_g_0042c980 = 0U;
u32 av1_s73ac_arr_0042c980_lui[4] = {0U};
u32 av1_s73ac_g_0042c980_lui[4] = {0U};
u32 av1_s73ac_g_0042c984_lui[4] = {0U};
u32 av1_s73ac_arr_0042c990_lui[4] = {0U};
u32 av1_s73ac_g_0042c994_lui[4] = {0U};
f32 av1_s73ac_g_0042c9b0 = 0.0f;
f32 av1_s73ac_g_0042c9b4_lui[4] = {0.0f};
f32 av1_s73ac_g_0042c9b8_lui[4] = {0.0f};
s32 av1_s73ac_arr_0042cab8[64] = {0};
u8 *av1_s73ac_g_0042cca4 = NULL;
u8 av1_s73ac_g_0042cdf0[64] = {0};
Av1S73Entry48 av1_s73ac_arr_00433e20[64] = {0};
void *av1_s73ac_arr_004350c8[16] = {0};
u32 av1_s73ac_g_0043f9a0_lui[4] = {0U};
f32 av1_s73ac_g_0043f9bc_lui[4] = {0.0f};
u8 av1_s73ac_g_0043f9a0_blk[64] = {0};
u8 av1_s73ac_g_004442a8[4096] = {0};
u8 av1_s73ac_g_00444350[64] = {0};

#else
const u32 av1_s73ac_externs_abi = 1U;
#endif
