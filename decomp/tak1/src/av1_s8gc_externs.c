#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 8 GameCore (av1_s8gc_*). */

#if !defined(__mips__)
#include <string.h>

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S8GcPtrSlot;

enum { AV1_S8GC_PTR_TAB_CAP = 4096 };
static Av1S8GcPtrSlot av1_s8gc_ptr_tab[AV1_S8GC_PTR_TAB_CAP];
static u32 av1_s8gc_ptr_next = 0U;

u8 *av1_s8gc_ptr32_read(const void *base, s32 off) {
    uintptr_t key;
    u32 raw32 = 0U;
    u32 i;
    if (base == NULL) {
        return NULL;
    }
    memcpy(&raw32, (const u8 *)base + off, sizeof(raw32));
    if (raw32 == 0U) {
        return NULL;
    }
    key = (uintptr_t)((const u8 *)base + off);
    for (i = 0U; i < (u32)AV1_S8GC_PTR_TAB_CAP; i++) {
        if (av1_s8gc_ptr_tab[i].used != 0U &&
            av1_s8gc_ptr_tab[i].key == key &&
            av1_s8gc_ptr_tab[i].lo32 == raw32) {
            return av1_s8gc_ptr_tab[i].val;
        }
    }
    return NULL;
}

void av1_s8gc_ptr32_write(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S8GC_PTR_TAB_CAP; i++) {
        if (av1_s8gc_ptr_tab[i].used != 0U && av1_s8gc_ptr_tab[i].key == key) {
            av1_s8gc_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s8gc_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S8GC_PTR_TAB_CAP; i++) {
        if (av1_s8gc_ptr_tab[i].used == 0U) {
            av1_s8gc_ptr_tab[i].key = key;
            av1_s8gc_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s8gc_ptr_tab[i].lo32 = lo32;
            av1_s8gc_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s8gc_ptr_tab[av1_s8gc_ptr_next].key = key;
    av1_s8gc_ptr_tab[av1_s8gc_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s8gc_ptr_tab[av1_s8gc_ptr_next].lo32 = lo32;
    av1_s8gc_ptr_tab[av1_s8gc_ptr_next].used = 1U;
    av1_s8gc_ptr_next = (av1_s8gc_ptr_next + 1U) & (u32)(AV1_S8GC_PTR_TAB_CAP - 1);
}

typedef struct {
    const char *f0;
    const char *f4;
    const char *f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S8Gc3DED38;

typedef struct {
    const void *f0;
    s32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} Av1S8Gc4095A0;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s16 f10;
    u8 pad12[2];
    u8 f14;
    u8 f15;
    u8 pad16[2];
} Av1S8Gc434930;

typedef struct {
    void *f0;
    s32 f4;
    u32 f8;
} Av1S8Gc409140;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} OPENTAK_ALIGNED(16) Av1S8GcVec4;

typedef struct {
    f32 x;
    f32 y;
} Av1S8GcVec2;

typedef struct {
    u64 v;
} Av1S8GcU64;

/* Globals / rodata stubs */
s32 av1_s8gc_g_00420af8 = 0;
f32 av1_s8gc_g_00420b08 = 0.0f;
f32 av1_s8gc_g_00420b5c = 0.0f;
u8 *av1_s8gc_g_00420f04 = NULL;
s32 av1_s8gc_g_00420b00 = 0;
u8 av1_s8gc_g_00420c74 = 0U;
u64 av1_s8gc_g_00420f80 = 0ULL;
u8 *av1_s8gc_g_004214c8 = NULL;
u8 *av1_s8gc_g_00421508 = NULL;
u8 *av1_s8gc_g_0042151c = NULL;
u8 *av1_s8gc_g_00421520 = NULL;
typedef struct { u8 r, g, b, a; } Av1S8GcRGBAExtern;
Av1S8GcRGBAExtern av1_s8gc_g_00421b58 = { 0U, 0U, 0U, 0U };
u8 *av1_s8gc_g_00421ee0 = NULL;
u8 *av1_s8gc_g_00421628 = NULL;
u8 *av1_s8gc_g_00421f38 = NULL;
u64 av1_s8gc_g_00422160 = 0ULL;
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_00422168[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_00422368[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_00422378[16] = { 0U };
u8 *av1_s8gc_g_00422d38 = NULL;
u8 *av1_s8gc_g_0042820c = NULL;
u8 *av1_s8gc_g_0042a8f8 = NULL;
u8 *av1_s8gc_g_0042a8fc = NULL;
u32 av1_s8gc_g_0042ad48 = 0U;
u32 av1_s8gc_g_0042ad4c = 0U;
u8 *av1_s8gc_g_0042ad84 = NULL;
f32 av1_s8gc_g_0042b840 = 3.14159274f;
f32 av1_s8gc_g_0042b844 = 6.28318548f;
f32 av1_s8gc_g_0042b860 = 0.01745329238f;
f32 av1_s8gc_g_0042b864 = 57.29578018f;
u8 *av1_s8gc_g_0042b988 = NULL;
u32 av1_s8gc_g_0042c670 = 0U;
u32 av1_s8gc_g_0042c820 = 0U;
u32 av1_s8gc_g_0042c824 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_00420c50[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042c8a0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042c910[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042c950[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042c970[16] = { 0U };
u32 av1_s8gc_g_0042c980 = 0U;
u32 av1_s8gc_g_0042c984 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042d300[1024] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042c400[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_g_0042cdf0[256] = { 0U };
Av1S8Gc434930 av1_s8gc_g_00434930 = { 0U, 0, 0, { 0U }, 0, { 0U }, 0U, 0U, { 0U } };
u32 av1_s8gc_g_0043c820 = 0U;
u32 av1_s8gc_g_0043c824 = 0U;
u32 av1_s8gc_g_0043c890 = 0U;
u32 av1_s8gc_g_0043c894 = 0U;
u8 *av1_s8gc_g_00440f64 = NULL;
void *av1_s8gc_g_00434b50[7] = { NULL };
void *av1_s8gc_g_00434b70[8] = { NULL };
void *av1_s8gc_g_00434b90[10] = { NULL };
void *av1_s8gc_g_0042ca70[3] = { NULL };
u8 av1_s8gc_g_00420dc0[16] = { 0U };
u8 av1_s8gc_g_00420c40[16] = { 0U };
u8 av1_s8gc_g_00420c78[16] = { 0U };
u8 av1_s8gc_g_00420c88[16] = { 0U };
u8 av1_s8gc_g_00421d20[16] = { 0U };
u8 av1_s8gc_g_00429668[16] = { 0U };
u8 av1_s8gc_g_00444350[32] = { 0U };
u8 av1_s8gc_ro_003df3b8[16] = { 0U };
const char av1_s8gc_ro_003f1bc0[] = "";
u8 av1_s8gc_ro_003efe70[16] = { 0U };
u8 av1_s8gc_ro_004048b8[16] = { 0U };
u8 av1_s8gc_ro_00407388[16] = { 0U };
void *av1_s8gc_g_0045ec88[16] = { NULL };
Av1S8GcVec2 av1_s8gc_ro_003da3a0[7] = { { 0.0f, 0.0f } };
const char av1_s8gc_ro_003f0560[] = "";
const char av1_s8gc_ro_003f0978[] = "";
const char av1_s8gc_ro_004210a0[] = "";
const char av1_s8gc_ro_004210b0[] = "";
u32 av1_s8gc_ro_003ea100[16] = { 0x13U };
void *av1_s8gc_ro_003da120[16] = { NULL };
Av1S8Gc3DED38 av1_s8gc_ro_003ded38[0x36] = { { "", "", "", 0U, 0, 0U, 0U } };
const char av1_s8gc_ro_003e0a40[] = "";
const char av1_s8gc_ro_003f36b8[] = "";
const char av1_s8gc_ro_004227c0[] = "";
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00406090[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_004060f0[16] = { 0U };
Av1S8Gc409140 av1_s8gc_ro_00409140[16] = { { NULL, 0, 0U } };
Av1S8Gc4095A0 av1_s8gc_ro_004095a0[249] = { { NULL, 0, 0U, 0U, 0U } };

OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ed2e0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ed3a8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ed3c8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ed470[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ed650[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003fd2e0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003fd3a8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003fd3c8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003fd470[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003fd650[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ff5d0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ff698[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ff6b8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ff760[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ff940[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ff960[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_003ffa08[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00400a50[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00400b18[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00400b38[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00400be0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_004060c0[16] = { 0U };
const char av1_s8gc_ro_00420b78[] = "";
const char av1_s8gc_ro_00420b88[] = "";
const char av1_s8gc_ro_00420b90[] = "";
const char av1_s8gc_ro_00420b98[] = "";
const char av1_s8gc_ro_00420ba8[] = "";

/* External function stubs */
void av1_s8gc_c_00100340_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00100448_vp(void *a0) { (void)a0; }
void av1_s8gc_c_001009f8_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00100db8_vpfii(void *a0, f32 f1, s32 a1, s32 a2) { (void)a0; (void)f1; (void)a1; (void)a2; }
void av1_s8gc_c_00101060_vpf(void *a0, f32 a1) { (void)a0; (void)a1; }
s32 av1_s8gc_c_00101800_vpi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8gc_c_00104460_ip(void *a0) { (void)a0; return 0; }
s32 av1_s8gc_c_00104a58_ii(s32 a0, s32 a1) { (void)a0; (void)a1; return 0; }
f32 av1_s8gc_c_00104b30_ff(f32 f1) { return f1; }
f32 av1_s8gc_c_00104d30_ff(f32 f1) { return f1; }
typedef struct {
    u64 lo;
    u64 hi;
} OPENTAK_ALIGNED(16) Av1S8GcTiStub;

void av1_s8gc_c_00104c40_ff_stub_unused(void);
f32 av1_s8gc_c_00104c40_ff(f32 f1) { return f1; }
f32 av1_s8gc_c_00104df8_fp(const void *a0) { (void)a0; return 0.0f; }
void av1_s8gc_c_00104e38_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00105100_vpuu(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
f32 av1_s8gc_c_001051a0_ff(f32 f1) { return f1; }
Av1S8GcTiStub av1_s8gc_c_00105230_tp(const void *a0) { Av1S8GcTiStub r = { 0ULL, 0ULL }; (void)a0; return r; }
Av1S8GcTiStub av1_s8gc_c_00105300_tpt(const void *a0, Av1S8GcTiStub a1) { (void)a0; return a1; }
f32 av1_s8gc_c_00105498_ff(f32 f1) { return f1; }
Av1S8GcTiStub av1_s8gc_001054e8_decl_helper(Av1S8GcTiStub *a0, f32 f) { Av1S8GcTiStub r = { 0ULL, 0ULL }; (void)a0; (void)f; return r; }
Av1S8GcTiStub av1_s8gc_c_00105768_tpt(const void *a0, Av1S8GcTiStub a1) { (void)a0; return a1; }
void av1_s8gc_c_00108008_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00108120_vp(void *a0) { (void)a0; }
s32 av1_s8gc_c_0010b390_ipiii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
s32 av1_s8gc_c_0010c970_ipi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s8gc_c_0010e3d0_vff(f32 a0, f32 a1) { (void)a0; (void)a1; }
s32 av1_s8gc_c_0010f648_i(void) { return 0; }
void av1_s8gc_c_00114090_vp(void *a0) { (void)a0; }
void av1_s8gc_c_001154f8_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00122f18_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00123158_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00123188_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0012d460_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00136f88_vp(void *a0) { (void)a0; }
void *av1_s8gc_c_00139320_p(void) { return NULL; }
void av1_s8gc_c_0013d4c8_vp(void *a0) { (void)a0; }
s32 av1_s8gc_c_0013fed0_i(void) { return 0; }
void av1_s8gc_c_0013fed8_vp(void *a0) { (void)a0; }
void av1_s8gc_c_001401e0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00140518_vp(void *a0) { (void)a0; }
s32 av1_s8gc_c_00141678_ip(void *a0) { (void)a0; return 0; }
s32 av1_s8gc_c_00141878_ip(void *a0) { (void)a0; return 0; }
void av1_s8gc_c_00141998_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s8gc_c_00141ec8_ip(void *a0) { (void)a0; return 0; }
s32 av1_s8gc_c_001432c8_ippp(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s8gc_c_0014f920_vp(void *a0) { (void)a0; }
u8 av1_s8gc_c_0014fc98_upppp(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0U; }
void av1_s8gc_c_001514f0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00151a38_vppp(void *a0, const char *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s8gc_c_001524d8_ip(void *a0) { (void)a0; return 0; }
s32 av1_s8gc_c_001b0ad8_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8gc_c_001c2978_ipp(s32 a0, void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8gc_c_001c2978_ipu(s32 a0, u32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8gc_c_001c29c0_ipu(s32 a0, u32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8gc_c_001c2a08_ipu(s32 a0, u32 a1) { (void)a0; (void)a1; return 0; }
void av1_s8gc_c_001c2a50_vppp(s32 a0, f32 *a1, f32 *a2) { (void)a0; if (a1) *a1 = 0.0f; if (a2) *a2 = 0.0f; }
void av1_s8gc_c_001c78a0_vp(void *a0) { (void)a0; }
void av1_s8gc_c_002174f0_vppp(const char *a0, ...) { (void)a0; }
void *av1_s8gc_c_0021d158_pu(u32 a0) { (void)a0; return NULL; }
void *av1_s8gc_c_0021d208_pu(u32 a0) { (void)a0; return NULL; }
void av1_s8gc_c_0021d2b8_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0021f8a0_vf(f32 f1) { (void)f1; }
void av1_s8gc_c_00226b80_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00227370_vpfff(void *a0, f32 f1, f32 f2, f32 f3) { (void)a0; (void)f1; (void)f2; (void)f3; }
void av1_s8gc_c_002273c0_vpvfffff(void *a0, Av1S8GcVec4 v, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    (void)a0; (void)v; (void)f1; (void)f2; (void)f3; (void)f4; (void)f5;
}
void av1_s8gc_c_00287ce0_v(void) {}
void *av1_s8gc_c_002bfd28_ppu(void *a0, u32 a1) { (void)a0; (void)a1; return NULL; }
s32 av1_s8gc_c_002c5ee0_ipii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 1; }
void av1_s8gc_c_002dd198_vp(void *a0) { (void)a0; }
void av1_s8gc_c_002dd218_vp(void *a0) { (void)a0; }
void *av1_s8gc_c_0030bc98_vpp(void *a0, void *a1) { (void)a0; (void)a1; return a0; }
void *av1_s8gc_c_0030d7f8_vp(void *a0) { (void)a0; return a0; }
void *av1_s8gc_c_0030d7f8_vpp(void *a0, void *a1) { (void)a0; (void)a1; return a0; }
void *av1_s8gc_c_00324b80_vpp(void *a0, void *a1) { (void)a0; (void)a1; return a0; }
void av1_s8gc_c_00333648_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0033b0f8_vpfu(void *a0, f32 f1, u32 a1) { (void)a0; (void)f1; (void)a1; }
void av1_s8gc_c_0033f410_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00343a58_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00349470_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00349b00_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0034ab30_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0034b260_vpui(void *a0, u32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8gc_c_0034df28_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s8gc_c_0034e128_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00380e38_vpui(void *a0, s32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8gc_c_00380ef8_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0038131c_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
u32 av1_s8gc_c_00381438_ip(const void *a0) { (void)a0; return 0U; }
s32 av1_s8gc_c_00385298_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
void *av1_s8gc_c_00107fd8_pp(void *a0) { (void)a0; return NULL; }
void av1_s8gc_c_00108088_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_001145e8_vp(void *a0) { (void)a0; }
void av1_s8gc_c_001194f8_vp(void *a0) { (void)a0; }
s32 av1_s8gc_c_001238f8_ipp(void *a0, const char *a1) { (void)a0; (void)a1; return 0; }
void av1_s8gc_c_00123e90_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00140670_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00155f08_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s8gc_c_002503c8_vu(u32 a0) { (void)a0; }
typedef struct { u8 r, g, b, a; } Av1S8GcRGBAStub;
void av1_s8gc_c_002503c8_vc(Av1S8GcRGBAStub a0) { (void)a0; }
void av1_s8gc_c_002503f0_vi(s32 a0) { (void)a0; }
void av1_s8gc_c_00288230_vppi(void *a0, Av1S8GcVec4 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8gc_c_002a2f48_vppiiiiffffsis(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 f0, f32 f1, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    (void)f0; (void)f1; (void)f2; (void)f3; (void)a6; (void)a7; (void)a8;
}
void *av1_s8gc_c_002ae118_pp(void *a0) { (void)a0; return NULL; }
void av1_s8gc_c_002af738_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s8gc_c_002b3ac0_ppiiiiffff(void *a0, s32 a1, s32 a2, s32 a3, u32 a4, s32 a5, f32 f0, f32 f1, f32 f2, f32 f3) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)f0; (void)f1; (void)f2; (void)f3;
    return NULL;
}
void av1_s8gc_c_0032d6e8_vpf(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8gc_c_00349910_vpf(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8gc_c_00349968_vpf(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8gc_c_003499a8_vpf(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8gc_c_00335120_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00380c84_vppu(void *a0, const void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8gc_c_00138808_vpiii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s8gc_c_00138a88_vpiii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s8gc_c_0020d418_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s8gc_c_0028ba78_pi(s32 a0) { (void)a0; return NULL; }
void *av1_s8gc_c_0028baa0_p(void) { return NULL; }
void *av1_s8gc_c_0028bc20_ppiiiiiii(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
    return NULL;
}
void *av1_s8gc_c_0028bca0_p(void) { return NULL; }
void av1_s8gc_c_002b2da0_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0033b310_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0033bc00_vppi(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8gc_c_0033bfb8_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0033c328_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s8gc_c_0033c3e0_pp(void *a0) { (void)a0; return NULL; }
void av1_s8gc_c_0033bd40_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0033c630_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00287fe0_vpff(void *a0, s32 a1, f32 f0, f32 f1) { (void)a0; (void)a1; (void)f0; (void)f1; }
void av1_s8gc_c_00335de0_vp(void *a0) { (void)a0; }
s32 av1_s8gc_c_0033b3e0_ip(void *a0) { (void)a0; return 0; }
void av1_s8gc_c_0033b5d0_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0033f5a8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
f32 av1_s8gc_c_0033f728_f(void) { return 0.0f; }
f32 av1_s8gc_c_0033f760_f(void) { return 0.0f; }
void av1_s8gc_c_00340258_vppp(void *a0, f32 *a1, f32 *a2) { (void)a0; if (a1) *a1 = 0.0f; if (a2) *a2 = 0.0f; }
void av1_s8gc_c_00340270_vpff(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s8gc_c_003402e0_vpff(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s8gc_c_00340618_vpffff(void *a0, f32 f0, f32 f1, f32 f2, f32 f3) { (void)a0; (void)f0; (void)f1; (void)f2; (void)f3; }
void av1_s8gc_c_00340f18_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00340fc8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_003450c0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00345770_vpf(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8gc_c_003457c8_vpf(void *a0, f32 f0) { (void)a0; (void)f0; }
void *av1_s8gc_c_00345850_vpifffff(void *a0, s32 a1, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    (void)a0; (void)a1; (void)f0; (void)f1; (void)f2; (void)f3; (void)f4;
    return a0;
}
void av1_s8gc_c_00125190_v(void) {}
s32 av1_s8gc_c_00140670_ipi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s8gc_c_00140840_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s8gc_c_00141438_ip(void *a0) { (void)a0; return 0; }
void av1_s8gc_c_001429a0_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00142a48_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00143928_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s8gc_c_001b9440_ip(void *a0) { (void)a0; return 0; }
void av1_s8gc_c_0020d3f0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0020d410_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s8gc_c_0021ab18_pppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
s32 av1_s8gc_c_0021b170_ipiiip(void *a0, s32 a1, s32 a2, s32 a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }
void av1_s8gc_c_0021b238_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00250320_vf(f32 f0) { (void)f0; }
void av1_s8gc_c_00250330_vf(f32 f0) { (void)f0; }
void av1_s8gc_c_00250350_vf(f32 f0) { (void)f0; }
void av1_s8gc_c_00250360_vf(f32 f0) { (void)f0; }
void av1_s8gc_c_00250370_vi(s32 a0) { (void)a0; }
void av1_s8gc_c_00250380_vc(Av1S8GcRGBAStub a0) { (void)a0; }
void av1_s8gc_c_002503a8_vi(s32 a0) { (void)a0; }
void av1_s8gc_c_002503b8_vf(f32 f0) { (void)f0; }
void av1_s8gc_c_0028c068_vi(s32 a0) { (void)a0; }
void av1_s8gc_c_0028c080_v(void) {}
void *av1_s8gc_c_0028c0a8_p(void) { return NULL; }
void av1_s8gc_c_0028c1f8_vpiiiii(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void *av1_s8gc_c_0028d5c0_ippi(s32 a0, void *a1, u32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
u32 av1_s8gc_c_0028d6f0_uu(u32 a0) { (void)a0; return 0U; }
void *av1_s8gc_c_0028e020_ppi(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s8gc_c_002a8638_vppiiiiiu(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32 a7, s32 a8) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8;
}
void *av1_s8gc_c_002c72c8_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8gc_c_002c7398_vp(void *a0) { (void)a0; }
void av1_s8gc_c_002df280_vp(void *a0) { (void)a0; }
void av1_s8gc_c_003821d0_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }

u32 av1_s8gc_g_00420070 = 0U;
u32 av1_s8gc_g_00420074 = 0U;
u32 av1_s8gc_g_00420078 = 0U;
u32 av1_s8gc_g_0042007c = 0U;
u32 av1_s8gc_g_00420080 = 0U;
u32 av1_s8gc_g_00420084 = 0U;
u32 av1_s8gc_g_00420090 = 0U;
const char av1_s8gc_ro_004200a0[4] = "";
u32 av1_s8gc_g_0042c380 = 0U;
u32 av1_s8gc_g_0042c390 = 0U;
u32 av1_s8gc_g_0042c3a0 = 0U;
u32 av1_s8gc_g_0042c3b0 = 0U;
u32 av1_s8gc_g_0042c3c0 = 0U;
u32 av1_s8gc_g_0042c3d0 = 0U;
u32 av1_s8gc_g_0042c3e0 = 0U;
u32 av1_s8gc_g_0042c3f0 = 0U;
void av1_s8gc_c_00101d98_vpfpppi(void *a0, f32 f1, void *a1, void *a2, void *a3, s32 a4) {
    (void)a0; (void)f1; (void)a1; (void)a2; (void)a3; (void)a4;
}
void av1_s8gc_c_00102f60_vpiip(void *a0, s32 a1, s32 a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s8gc_c_00105130_ip(void *a0) { (void)a0; return 0; }

u8 av1_s8gc_g_00421634 = 0U;
u8 av1_s8gc_g_00421635 = 0U;
u8 av1_s8gc_g_0043f9a0[64] = { 0U };
void *av1_s8gc_g_00421548[4] = { NULL };
void *av1_s8gc_g_00421598[4] = { NULL };
u8 *av1_s8gc_g_0042c410 = NULL;
u8 av1_s8gc_g_0042c414[16] = { 0U };
u8 av1_s8gc_g_00421c18[16] = { 0U };

void av1_s8gc_c_00105fe8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0010f608_v(void) {}
void av1_s8gc_c_001237a0_vppppp(void *a0, void *a1, void *a2, void *a3, void *a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
}
void *av1_s8gc_c_00123970_ppppppi(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return NULL;
}
void av1_s8gc_c_00137c18_vpfi(void *a0, f32 f0, s32 a1) { (void)a0; (void)f0; (void)a1; }
void av1_s8gc_c_0013d530_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00141040_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0021f9d8_viff(s32 a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s8gc_c_002ac750_vi(s32 a0) { (void)a0; }
void av1_s8gc_c_002ac7d8_v(void) {}
void av1_s8gc_c_00334320_vf(f32 f0) { (void)f0; }
void av1_s8gc_c_00334750_vpff(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s8gc_c_00334bb8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_0033f798_v(void) {}
void av1_s8gc_c_0033fcd8_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00341938_vpffff(void *a0, f32 f0, f32 f1, f32 f2, f32 f3) {
    (void)a0; (void)f0; (void)f1; (void)f2; (void)f3;
}
f32 av1_s8gc_c_00349948_fp(void *a0) { (void)a0; return 0.0f; }
void av1_s8gc_c_0034b9a8_vppffi(void *a0, void *a1, f32 f0, f32 f1, s32 a2) {
    (void)a0; (void)a1; (void)f0; (void)f1; (void)a2;
}
void *av1_s8gc_c_00368128_pp(void *a0) { (void)a0; return NULL; }
void av1_s8gc_c_00368150_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_00368230_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_003682b8_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s8gc_c_00368378_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s8gc_c_00368528_vp(void *a0) { (void)a0; }

void av1_s8gc_c_00138808_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8gc_c_0021d098_vp(void *a0) { (void)a0; }
void av1_s8gc_c_002bdfe0_vpfp(void *a0, f32 f0, void *a1) { (void)a0; (void)f0; (void)a1; }
void *av1_s8gc_c_002be098_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8gc_c_00381908_vppu(void *a0, const void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }

OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00404198[16] = { 0U };
void av1_s8gc_c_00285580_vp(void *a0) { (void)a0; }
void av1_s8gc_c_00288988_vp(void *a0) { (void)a0; }
void av1_s8gc_c_002889f0_vpppiiii(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void *av1_s8gc_c_00298c70_pp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8gc_c_002ae948_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8gc_c_002bdf98_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
f32 av1_s8gc_c_002d27d0_fp(void *a0) { (void)a0; return 1.0f; }
void av1_s8gc_c_002db418_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
u8 av1_s8gc_g_00420b48[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8gc_ro_00403b58[16] = { 0U };
void *av1_s8gc_c_00123990_ppppppi(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return NULL;
}
void *av1_s8gc_c_001236e0_pppiu(void *a0, void *a1, void *a2, void *a3, u32 a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return NULL;
}
void av1_s8gc_c_00123ad0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
u32 av1_s8gc_c_0015a0d0_up(void *a0) { (void)a0; return 0U; }
void av1_s8gc_c_0015a0d8_vp(void *a0) { (void)a0; }
void av1_s8gc_c_0030d438_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
u32 av1_s8gc_g_0042c800[2] = { 0U, 0U };
u32 av1_s8gc_g_0042c804 = 0U;
void *av1_s8gc_g_0042ad60 = NULL;
void *av1_s8gc_c_002fa808_pppp(void *a0, void *a1, void *a2, void *a3) {
    (void)a0; (void)a1; (void)a2; (void)a3;
    return NULL;
}

#endif
