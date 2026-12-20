#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 6 Sony SDK / libc units. */

volatile u32 av1_s6sdk_mmio_dummy = 0U;
volatile u8 av1_s6sdk_mmio_dummy8 = 0U;
u32 av1_s6sdk_uncached_dummy[64] = {0};
u8 av1_s6sdk_0041f470[16] = {0};

static u32 av1_s6sdk_dummy_u32_a = 0U;
static u32 av1_s6sdk_dummy_u32_b = 0U;
static u32 av1_s6sdk_dummy_u32_c = 0U;

typedef struct Av1S6SdkPtrWrap {
    u32 *ptr;
    u8 pad[12];
} Av1S6SdkPtrWrap;

Av1S6SdkPtrWrap av1_s6sdk_00456e28 = { &av1_s6sdk_dummy_u32_a, {0} };
Av1S6SdkPtrWrap av1_s6sdk_00456e2c = { &av1_s6sdk_dummy_u32_b, {0} };
Av1S6SdkPtrWrap av1_s6sdk_00456e30 = { &av1_s6sdk_dummy_u32_c, {0} };
u32 av1_s6sdk_003e98c0[16] = {0};
void *av1_s6sdk_gp_0042c2e0 = NULL;
void *av1_s6sdk_gp_0042c314 = NULL;
u32 av1_s6sdk_003eacf4[4] = {0};
u32 av1_s6sdk_0045a900[8] = {0};
Av1S6SdkPtrWrap av1_s6sdk_0045a7e4 = { &av1_s6sdk_dummy_u32_a, {0} };
Av1S6SdkPtrWrap av1_s6sdk_0045a7ec = { &av1_s6sdk_dummy_u32_b, {0} };
u32 av1_s6sdk_gp_00428ae0 = 0U;
u16 av1_s6sdk_004374e4[8] = {0};
u8 av1_s6sdk_00441117[16] = {0};
f32 av1_s6sdk_00458618[4] = {0};
u8 av1_s6sdk_00458600[64] = {0};
u8 av1_s6sdk_00441308[128] = {0};

typedef struct Av1S6SdkReent {
    u8 pad0[0x58];
    u32 rand_next;
} Av1S6SdkReent;

typedef struct Av1S6SdkReentPtrWrap {
    Av1S6SdkReent *ptr;
    u8 pad[12];
} Av1S6SdkReentPtrWrap;

static Av1S6SdkReent av1_s6sdk_dummy_reent = { {0}, 1U };
Av1S6SdkReentPtrWrap av1_s6sdk_003ea4dc = { &av1_s6sdk_dummy_reent, {0} };
void av1_s6sdk_003822f0(void) {}
void av1_s6sdk_00382358(void) {}
void av1_s6sdk_003823d8(void) {}
void av1_s6sdk_00382440(void) {}

u8 av1_s6sdk_scratchpad_dummy[0x4000] = {0};
u32 av1_s6sdk_0045ec6c[4] = {0};
u32 av1_s6sdk_003e9728[4] = {0};
s8 av1_s6sdk_003e99c8[64] = {0};
u32 av1_s6sdk_003e5700[32] = {0};
u8 av1_s6sdk_0041d078[64] = {0};

void av1_s6sdk_0024f588(u32 a0, u32 a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s6sdk_0036de30(s32 a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void av1_s6sdk_00376670(void) {}
void av1_s6sdk_00376a08(void *p) { (void)p; }
void av1_s6sdk_00376ac0(void *p) { (void)p; }
void av1_s6sdk_00390278(void) {}
void av1_s6sdk_00390308(void) {}
void av1_s6sdk_0038c060(void) {}
void av1_s6sdk_0038c210(void) {}
void av1_s6sdk_00390470(void) {}
void av1_s6sdk_00390760(void) {}
void av1_s6sdk_00390520(void) {}
void av1_s6sdk_00390be8(void) {}

u32 av1_s6sdk_003eb4a8[4] = {0};
u32 av1_s6sdk_00459eb0[4] = {0};
u8 av1_s6sdk_00459eb8[0x410] = {0};
u32 av1_s6sdk_003eb548[4] = {0};
u32 av1_s6sdk_003eb54c[4] = {0};
u32 av1_s6sdk_003eb544[4] = {0};
u32 av1_s6sdk_003eacf0[4] = {0};
Av1S6SdkPtrWrap av1_s6sdk_003eb550 = { &av1_s6sdk_dummy_u32_c, {0} };
u32 av1_s6sdk_0045d4e8[4] = {0};
u32 av1_s6sdk_003eb56c[4] = {0};
u32 av1_s6sdk_003eb570[4] = {0};
u32 av1_s6sdk_003ec428[4] = {0};
u32 av1_s6sdk_0045ec70[4] = {0};
u8 av1_s6sdk_0045d968[16] = {0};

s32 av1_s6sdk_00390218_ext(void) { return 1; }
s32 av1_s6sdk_00390260_ext(void) { return 1; }
s32 av1_s6sdk_0038c880(void) { return 0; }
s32 av1_s6sdk_0038c660(const char *fmt, void *va) { (void)fmt; (void)va; return 0; }
s32 av1_s6sdk_0038c7b0(const char *fmt, void *va) { (void)fmt; (void)va; return 0; }
void av1_s6sdk_0038bbf8_ext(u32 a, u32 b) { (void)a; (void)b; }
void av1_s6sdk_0038bd28_ext(u32 a, u32 b) { (void)a; (void)b; }
s32 av1_s6sdk_0038b1a0(s32 id) { (void)id; return 0; }
s32 av1_s6sdk_0038b1b0(s32 id) { (void)id; return 0; }
s32 av1_s6sdk_0038b1c0(s32 id) { (void)id; return 0; }
s32 av1_s6sdk_0038b1d0(s32 id) { (void)id; return 0; }
s32 av1_s6sdk_0038b3a0(void) { return 0; }
void av1_s6sdk_0038b490(s32 id) { (void)id; }
s32 av1_s6sdk_0038b460(void *param) { (void)param; return 0; }
void av1_s6sdk_0038b480(s32 id) { (void)id; }
void av1_s6sdk_0038b4a0(s32 id) { (void)id; }
void av1_s6sdk_0038b500(void *p) { (void)p; }
void av1_s6sdk_0038b510(void *p) { (void)p; }
s32 av1_s6sdk_0038b890(s32 cmd, void *arg) { (void)cmd; (void)arg; return 0; }
void av1_s6sdk_0038b380(void) {}
void *av1_s6sdk_0038e4c8_ext(void *p) { (void)p; return NULL; }
void av1_s6sdk_0038e520(void *item) { (void)item; }
void av1_s6sdk_0038ec40_ext(void) {}
s32 av1_s6sdk_00380bf0_ext(const void *a, const void *b, s32 n) { (void)a; (void)b; (void)n; return 0; }
s32 av1_s6sdk_0038fd20(s32 a, s32 b, s32 c, void *d, s32 e) { (void)a; (void)b; (void)c; (void)d; (void)e; return 0; }
void av1_s6sdk_0038b0a0(s32 a, s32 b, s32 c) { (void)a; (void)b; (void)c; }
s32 av1_s6sdk_002143d0(f64 a, f64 b) { (void)a; (void)b; return 0; }
f64 av1_s6sdk_00213e40(f64 a, f64 b) { (void)a; (void)b; return 0.0; }
s32 av1_s6sdk_00214570(f64 x) { (void)x; return 0; }
s64 av1_s6sdk_00391538(f32 x) { (void)x; return 0; }
void av1_s6sdk_00215988(void *a, void *b) { (void)a; (void)b; }
void av1_s6sdk_002159b0(void *a) { (void)a; }
void av1_s6sdk_00390260_v(void) {}

const char av1_s6sdk_0041d858[] = "%s\n";
s32 av1_s6sdk_0038b350(void) { return 0; }
void av1_s6sdk_0038c2e8_ext(s32 a) { (void)a; }
void av1_s6sdk_0036fa20(void *a, void *b) { (void)a; (void)b; }
void av1_s6sdk_00381fe8_ext(const char *fmt, ...) { (void)fmt; }
void av1_s6sdk_003821d0_ext(char *buf, const char *fmt, u32 val) { (void)buf; (void)fmt; (void)val; }

typedef struct Av1S6SdkDays12 {
    s8 d[12];
} Av1S6SdkDays12;
const Av1S6SdkDays12 av1_s6sdk_0041dca0 = { {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31} };

u32 av1_s6sdk_003eb554[4] = {0};
u8 av1_s6sdk_0045d580[64] = {0};
u8 av1_s6sdk_0045d5c0[64] = {0};
u8 av1_s6sdk_0045d600[64] = {0};

u8 av1_s6sdk_00376918_ext(u8 v) { return v; }
u8 av1_s6sdk_003768e8_ext(u8 v) { return v; }
void av1_s6sdk_00376938_ext(u8 *t) { (void)t; }
void av1_s6sdk_003769a0_ext(u8 *t) { (void)t; }
void av1_s6sdk_00376b68_ext(u8 *t) { (void)t; }
void av1_s6sdk_00376b98_ext(u8 *t) { (void)t; }
s32 av1_s6sdk_0038e098(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; (void)s0_arg;
    return 0;
}

u32 av1_s6sdk_003eb55c[4] = {0};
f64 av1_s6sdk_00214420(s32 a) { (void)a; return 0.0; }
f64 av1_s6sdk_00213ea8(f64 a, f64 b) { (void)a; (void)b; return 0.0; }
f64 av1_s6sdk_00213de8(f64 a, f64 b) { (void)a; (void)b; return 0.0; }
void av1_s6sdk_0038c940_ext(s32 ch) { (void)ch; }
s32 av1_s6sdk_0038b7d0(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
u32 av1_s6sdk_003eb468[16] = {0};
u8 av1_s6sdk_003ead00[64] = {0};
u8 av1_s6sdk_003eb440[64] = {0};
void av1_s6sdk_0038bff8(u32 a0, u32 a1) { (void)a0; (void)a1; }
void av1_s6sdk_0038c008(u32 a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6sdk_0038b6e0(s32 a0) { (void)a0; }
u32 av1_s6sdk_0038c050(u32 a0) { (void)a0; return 0U; }
void av1_s6sdk_0038c138(void) {}
u8 av1_s6sdk_00459ab0[1024] = {0};
u8 av1_s6sdk_00427ef0[16] = {0};
s32 av1_s6sdk_0038b260(void *param) { (void)param; return 0; }
void av1_s6sdk_0038b470(s32 id) { (void)id; }
void av1_s6sdk_0038b280(s32 tid, void *arg) { (void)tid; (void)arg; }
void av1_s6sdk_0038b2f0(s32 tid, s32 prio) { (void)tid; (void)prio; }
u32 av1_s6sdk_003ebd20[16] = {0};
u8 av1_s6sdk_003eb578[64] = {0};
void av1_s6sdk_003903a0(u32 a0, u32 a1) { (void)a0; (void)a1; }
void av1_s6sdk_003903b0(u32 a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
u32 av1_s6sdk_003903f8(u32 a0) { (void)a0; return 0U; }
s32 av1_s6sdk_003eb4ac[4] = {0};
s8 av1_s6sdk_0045a680[128] = {0};
void av1_s6sdk_003906c8(const s8 *s) { (void)s; }
s32 av1_s6sdk_0038b3e0(void) { return 0; }
