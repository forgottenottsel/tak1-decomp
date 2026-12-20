#include "ps2_types.h"

#if !defined(__mips__)
#include <string.h>

typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S72U128;

typedef struct {
    void *fn;
    struct {
        void *ptr;
        u8 pad[0x14];
        s32 id;
    } sub;
    u8 pad2[0x30];
} Av1S72Slot80;

typedef struct {
    void *a;
    u8 b;
} Av1S72Tbl8;

typedef struct {
    s32 tag;
    s32 denom;
    f32 scale;
} Av1S72ScaleEntry;

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S72AcPtr32Slot;

#define AV1_S72AC_PTR32_CAP 4096U
static Av1S72AcPtr32Slot av1_s72ac_ptr32_table[AV1_S72AC_PTR32_CAP];
static u32 av1_s72ac_ptr32_cursor = 0U;

static void av1_s72ac_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S72AC_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S72AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S72AC_PTR32_CAP - 1U);
        if (av1_s72ac_ptr32_table[slot].key == key || av1_s72ac_ptr32_table[slot].key == 0U) {
            av1_s72ac_ptr32_table[slot].key = key;
            av1_s72ac_ptr32_table[slot].p32 = p32;
            av1_s72ac_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s72ac_ptr32_cursor & (AV1_S72AC_PTR32_CAP - 1U);
        av1_s72ac_ptr32_cursor++;
        av1_s72ac_ptr32_table[slot].key = key;
        av1_s72ac_ptr32_table[slot].p32 = p32;
        av1_s72ac_ptr32_table[slot].val = val;
    }
}

static int av1_s72ac_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src = (const u8 *)base + (s64)off;
    uintptr_t key = (uintptr_t)src;
    u32 raw32 = 0U;
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S72AC_PTR32_CAP - 1U);
    u32 probe;
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    if (raw32 == 0U) {
        return 0;
    }
    for (probe = 0U; probe < AV1_S72AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S72AC_PTR32_CAP - 1U);
        if (av1_s72ac_ptr32_table[slot].key == key) {
            if (av1_s72ac_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s72ac_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s72ac_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s72ac_ptr32_write(void *base, s32 off, const void *val);
void *av1_s72ac_ptr32_read(const void *base, s32 off);
void *av1_s72ac_ptr_read(const void *base, s32 off);

void av1_s72ac_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (val != NULL) ? (((u32)(uintptr_t)val) | 1U) : 0U;
    memcpy(dst, &p32, sizeof(p32));
    av1_s72ac_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s72ac_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s72ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

void *av1_s72ac_ptr_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s72ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

s32 av1_s72ac_0010d060(void *a0, void *a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }
void av1_s72ac_0010dbb8(void *a0) { (void)a0; }
s32 av1_s72ac_001238f8(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s72ac_00123920(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s72ac_00123dd0(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s72ac_00124080(void *a0, s32 a1, s32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
void av1_s72ac_00124220(void *a0, void *a1, s32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
void av1_s72ac_00124280(void *a0) { (void)a0; }
void *av1_s72ac_00136bf0(void *a0) { (void)a0; return NULL; }
s32 av1_s72ac_0013dd08(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void *av1_s72ac_00151690(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
s32 av1_s72ac_00188f80(u8 *self) { (void)self; return 0; }
void av1_s72ac_00189a38(void *a0) { (void)a0; }
s32 av1_s72ac_0018ed78(void) { return 0; }
s32 av1_s72ac_0018edb0(void *a0) { (void)a0; return 0; }
void av1_s72ac_0018ff80(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s72ac_00193a80(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s72ac_001947b0(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s72ac_00194848(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s72ac_00194b58(void *a0) { (void)a0; }
void av1_s72ac_001a3d18(void *a0) { (void)a0; }
void av1_s72ac_001a42e8(void) {  }
void av1_s72ac_001a4a20(void *a0) { (void)a0; }
void av1_s72ac_001a50f8(void *a0) { (void)a0; }
void av1_s72ac_001a5290(void *a0) { (void)a0; }
void av1_s72ac_001a5a48(void *a0) { (void)a0; }
void av1_s72ac_001afee8(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s72ac_001afef8(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s72ac_001b0088(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72ac_001b9458(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s72ac_001be1d8(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s72ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return 0; }
s32 av1_s72ac_001c29c0(u8 *self, s32 idx) { (void)self; (void)idx; return 0; }
s32 av1_s72ac_001c43d8(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s72ac_001c64e8(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72ac_001d4cb8(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72ac_001d6770(void *a0) { (void)a0; }
void av1_s72ac_001d6920(void *a0) { (void)a0; }
void av1_s72ac_001d8408(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72ac_001e17e8(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72ac_001f98e8(void *a0) { (void)a0; }
s32 av1_s72ac_001fc760(u8 *self) { (void)self; return 0; }
void *av1_s72ac_001fe190(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s72ac_00202380(void *a0) { (void)a0; }
void av1_s72ac_0021d098(void *a0) { (void)a0; }
void av1_s72ac_0021d348(void *a0) { (void)a0; }
void *av1_s72ac_00226b80(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s72ac_00227460(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s72ac_00252e90(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72ac_0027b3f8(void *a0, void *a1, f32 f0, f32 f1) { (void)a0; (void)a1; (void)f0; (void)f1; }
void *av1_s72ac_0027b4e0(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
s32 av1_s72ac_00288208(void *a0, void *a1, s32 a2, f32 f0, f32 f1) { (void)a0; (void)a1; (void)a2; (void)f0; (void)f1; return 0; }
void av1_s72ac_00288480(void *a0) { (void)a0; }
void *av1_s72ac_002a0288(void) { return NULL; }
void av1_s72ac_002aa0b8(void *a0) { (void)a0; }
void av1_s72ac_002b4e00(void *a0) { (void)a0; }
void av1_s72ac_002b88a8(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72ac_002bdf98(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72ac_002bdfe0(void *a0, void *a1, f32 f0) { (void)a0; (void)a1; (void)f0; }
void *av1_s72ac_002be098(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
f32 av1_s72ac_002be0f8(void *a0, void *a1) { (void)a0; (void)a1; return 0.0f; }
void *av1_s72ac_002be150(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
s32 av1_s72ac_002be530(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s72ac_002c3768(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72ac_002c3920(void *a0, s32 a1, void *a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s72ac_002c3b48(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
f32 av1_s72ac_002c5f90(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; return 0.0f; }
void av1_s72ac_002c6620(void *a0) { (void)a0; }
void av1_s72ac_002dc8b8(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s72ac_002dd3f0(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72ac_002df600(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s72ac_002ee030(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s72ac_002ee298(void *a0) { (void)a0; return NULL; }
void *av1_s72ac_002f5160(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void av1_s72ac_002f9d50(void *a0) { (void)a0; }
void av1_s72ac_002fbaa8(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72ac_0030bd08(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72ac_00324cb8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s72ac_0032ee80(void *a0) { (void)a0; }
void av1_s72ac_00380e38(void *a0, s32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s72ac_003811d0(const char *a0, const char *a1) { (void)a0; (void)a1; return 1; }
void *av1_s72ac_arr_003e2770[64] = {NULL};
Av1S72Slot80 av1_s72ac_arr_003f9db0[64] = {0};
u8 *av1_s72ac_g_00421628 = NULL;
u8 *av1_s72ac_g_00421f38 = NULL;
u8 *av1_s72ac_g_00424b48 = NULL;
u8 *av1_s72ac_g_00426fb8 = NULL;
u8 *av1_s72ac_g_0042820c = NULL;
u8 *av1_s72ac_g_0042ae8c = NULL;
u8 *av1_s72ac_g_0042b988 = NULL;
u32 av1_s72ac_g_0042c6a8 = 0U;
u32 av1_s72ac_g_0042c820 = 0U;
u32 av1_s72ac_g_0042c824 = 0U;
u8 *av1_s72ac_g_0042cca4 = NULL;
u8 av1_s72ac_g_0042cdf0[64] = {0};
u8 av1_s72ac_g_00433b90[64] = {0};
f32 av1_s72ac_g_0043f9bc = 0.0f;
u32 av1_s72ac_g_0043f9dc_lui[4] = {0U};
u8 av1_s72ac_g_004442a8[4096] = {0};
u8 av1_s72ac_str_003f3bf0[64] = {0};
u8 av1_s72ac_str_003fcc98[64] = {0};
u8 av1_s72ac_str_003fccb0[64] = {0};
u8 av1_s72ac_str_00423ce8[64] = {0};
u8 av1_s72ac_str_00424168[64] = {0};
u8 av1_s72ac_str_00426428[64] = {0};
u8 av1_s72ac_str_00426430[64] = {0};
u8 av1_s72ac_vt_003fed68[64] = {0};
u8 av1_s72ac_vt_003ffbd0[64] = {0};
u8 av1_s72ac_vt_003ffc90[64] = {0};
u8 av1_s72ac_vt_00400450[64] = {0};
u8 av1_s72ac_vt_00400470[64] = {0};
u8 av1_s72ac_vt_00400518[64] = {0};
u8 av1_s72ac_vt_004006e0[64] = {0};
u8 av1_s72ac_vt_004007a8[64] = {0};
u8 av1_s72ac_vt_004007c8[64] = {0};
u8 av1_s72ac_vt_00400870[64] = {0};
u8 av1_s72ac_vt_00401cf0[64] = {0};
u8 av1_s72ac_vt_00414798[64] = {0};
u8 av1_s72ac_vt_00414858[64] = {0};

#else
const u32 av1_s72ac_externs_abi = 1U;
#endif
