#include "ps2_types.h"
#include <string.h>

/* Host extern shims for S7.1 Physics & Renderer units (av1_s7pr_*). */

#define AV1_S7PR_PTR32_SLOTS 1024U
#define AV1_S7PR_PTR32_MAGIC 0xA17B0000U

typedef struct Av1S7PrPtr32Entry {
    uintptr_t slot_addr;
    const void *ptr;
    u32 tag;
} Av1S7PrPtr32Entry;

static Av1S7PrPtr32Entry g_av1_s7pr_ptr32_tbl[AV1_S7PR_PTR32_SLOTS];
static u32 g_av1_s7pr_ptr32_cursor = 0U;

void av1_s7pr_ptr32_write(void *slot, const void *ptr) {
    u32 i;
    uintptr_t addr = (uintptr_t)slot;
    u32 cur_tag = 0U;
    u32 chosen;

    if (slot == NULL) {
        return;
    }
    if (ptr == NULL) {
        for (i = 0U; i < AV1_S7PR_PTR32_SLOTS; i++) {
            if (g_av1_s7pr_ptr32_tbl[i].slot_addr == addr) {
                g_av1_s7pr_ptr32_tbl[i].slot_addr = 0U;
                g_av1_s7pr_ptr32_tbl[i].ptr = NULL;
                g_av1_s7pr_ptr32_tbl[i].tag = 0U;
            }
        }
        memset(slot, 0, 4U);
        return;
    }
    memcpy(&cur_tag, slot, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S7PR_PTR32_MAGIC) {
        u32 idx = cur_tag & 0xffffU;
        if (idx < AV1_S7PR_PTR32_SLOTS &&
            g_av1_s7pr_ptr32_tbl[idx].tag == cur_tag &&
            g_av1_s7pr_ptr32_tbl[idx].slot_addr == addr) {
            g_av1_s7pr_ptr32_tbl[idx].ptr = ptr;
            return;
        }
    }
    chosen = AV1_S7PR_PTR32_SLOTS;
    for (i = 0U; i < AV1_S7PR_PTR32_SLOTS; i++) {
        if (g_av1_s7pr_ptr32_tbl[i].slot_addr == addr) {
            chosen = i;
            break;
        }
        if (chosen == AV1_S7PR_PTR32_SLOTS && g_av1_s7pr_ptr32_tbl[i].slot_addr == 0U) {
            chosen = i;
        }
    }
    if (chosen == AV1_S7PR_PTR32_SLOTS) {
        chosen = g_av1_s7pr_ptr32_cursor;
        g_av1_s7pr_ptr32_cursor = (g_av1_s7pr_ptr32_cursor + 1U) % AV1_S7PR_PTR32_SLOTS;
    }
    cur_tag = AV1_S7PR_PTR32_MAGIC | chosen;
    g_av1_s7pr_ptr32_tbl[chosen].slot_addr = addr;
    g_av1_s7pr_ptr32_tbl[chosen].ptr = ptr;
    g_av1_s7pr_ptr32_tbl[chosen].tag = cur_tag;
    memcpy(slot, &cur_tag, 4U);
}

u8 *av1_s7pr_ptr32_read(const void *slot) {
    u32 cur_tag = 0U;
    uintptr_t raw8 = 0U;

    if (slot == NULL) {
        return NULL;
    }
    memcpy(&cur_tag, slot, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S7PR_PTR32_MAGIC) {
        u32 idx = cur_tag & 0xffffU;
        if (idx < AV1_S7PR_PTR32_SLOTS &&
            g_av1_s7pr_ptr32_tbl[idx].tag == cur_tag &&
            g_av1_s7pr_ptr32_tbl[idx].slot_addr == (uintptr_t)slot) {
            return (u8 *)(uintptr_t)g_av1_s7pr_ptr32_tbl[idx].ptr;
        }
    }
    if (cur_tag == 0U) {
        return NULL;
    }
    memcpy(&raw8, slot, sizeof(raw8));
    if (raw8 < (uintptr_t)0x10000U) {
        return NULL;
    }
    return (u8 *)raw8;
}

const u8 av1_s7pr_ro_00408e68[64] = { 0U };
const u8 av1_s7pr_ro_0040edf0[64] = { 0U };
const u8 av1_s7pr_ro_0040ee08[64] = { 0U };
const u8 av1_s7pr_ro_0040ee20[64] = { 0U };
const u8 av1_s7pr_ro_0040ee88[64] = { 0U };
const u8 av1_s7pr_ro_0040f058[64] = { 0U };
const u8 av1_s7pr_ro_0040f0d0[64] = { 0U };
const u8 av1_s7pr_ro_0040f0e8[64] = { 0U };
const u8 av1_s7pr_ro_0040f100[64] = { 0U };

u8 av1_s7pr_g_004374b0[1024] = { 0U };
s32 av1_s7pr_g_004285bc = 0;

void av1_s7pr_c_0021d2b8_vp(void *p0) { (void)p0; }
void av1_s7pr_c_0021d348_vp(void *p0) { (void)p0; }
void *av1_s7pr_c_0021d158_pi(s32 sz) { (void)sz; return NULL; }
void *av1_s7pr_c_0022cf20_ppp(void *p0, void *p1) { (void)p0; (void)p1; return NULL; }
void av1_s7pr_c_0022f380_vppp(void *p0, void *p1, void *p2) { (void)p0; (void)p1; (void)p2; }
void *av1_s7pr_c_0022da10_ppppuppp(void *p0, void *p1, void *p2, void *p3, u32 p4, void *p5, void *p6, void *p7) {
    (void)p0; (void)p1; (void)p2; (void)p3; (void)p4; (void)p5; (void)p6; (void)p7; return NULL;
}
void *av1_s7pr_c_0022dbd0_ppppuppp(void *p0, void *p1, void *p2, void *p3, u32 p4, void *p5, void *p6, void *p7) {
    (void)p0; (void)p1; (void)p2; (void)p3; (void)p4; (void)p5; (void)p6; (void)p7; return NULL;
}
void *av1_s7pr_c_0022dcf0_pppppppp(void *p0, void *p1, void *p2, void *p3, void *p4, void *p5, void *p6) {
    (void)p0; (void)p1; (void)p2; (void)p3; (void)p4; (void)p5; (void)p6; return NULL;
}
void *av1_s7pr_c_0022e288_pppppppp(void *p0, void *p1, void *p2, void *p3, void *p4, void *p5, void *p6) {
    (void)p0; (void)p1; (void)p2; (void)p3; (void)p4; (void)p5; (void)p6; return NULL;
}
s32 av1_s7pr_c_0022f070_ipp(void *p0, void *p1) { (void)p0; (void)p1; return 0; }
u32 av1_s7pr_c_002c1660_up(void *p0) { (void)p0; return 0U; }
u32 av1_s7pr_c_002c18e8_up(void *p0) { (void)p0; return 0U; }
u32 av1_s7pr_c_002c1950_up(void *p0) { (void)p0; return 0U; }
void av1_s7pr_00288bb0(u8 *ctx_p, s32 slot) { (void)ctx_p; (void)slot; }
s32 av1_s7pr_002bdf00(void *obj, u32 a1) { (void)obj; (void)a1; return 0; }
s32 av1_s7pr_002bdf10(void *obj, u32 a1) { (void)obj; (void)a1; return 0; }
void av1_s7pr_002be7c0(void *obj, s32 idx) { (void)obj; (void)idx; }
u32 av1_s7pr_strlen_00381438(const char *s) {
    u32 n = 0U;
    if (s != NULL) { while (s[n] != '\0') { n++; } }
    return n;
}
void *av1_s7pr_0021ca78(u32 sz, s32 align, s32 zero) { (void)sz; (void)align; (void)zero; return NULL; }
char *av1_s7pr_strcpy_0038131c(char *dst, const char *src) { (void)src; return dst; }
void av1_s7pr_002be028(u8 *ctx_p, s32 slot, void *p, s32 is4, s32 is3) {
    (void)ctx_p; (void)slot; (void)p; (void)is4; (void)is3;
}

/* ---- Wave 3 host extern shims (av1_s7pr_*) ---- */
const u8 av1_s7pr_ro_0040f0b8[64] = { 0U };
const u8 av1_s7pr_ro_0040eff8[64] = { 0U };
const u8 av1_s7pr_ro_0040efc8[64] = { 0U };
const u8 av1_s7pr_ro_00424fd8[64] = { 0U };
const u8 av1_s7pr_ro_003faff8[64] = { 0U };
const u8 av1_s7pr_ro_00424fe8[64] = { 0U };
const u8 av1_s7pr_ro_00424ff8[64] = { 0U };
const u8 av1_s7pr_ro_003fb010[64] = { 0U };
const u8 av1_s7pr_ro_003fb028[64] = { 0U };
const u8 av1_s7pr_ro_00425008[64] = { 0U };
const u8 av1_s7pr_ro_00425018[64] = { 0U };
const u8 av1_s7pr_ro_00425028[64] = { 0U };
const u8 av1_s7pr_ro_00425038[64] = { 0U };
const u8 av1_s7pr_ro_00425040[64] = { 0U };
const u8 av1_s7pr_ro_00425050[64] = { 0U };
const u8 av1_s7pr_ro_00429010[64] = { 0U };
const u8 av1_s7pr_ro_004294b0[64] = { 0U };
const u8 av1_s7pr_ro_004294c0[64] = { 0U };
const u8 av1_s7pr_ro_004294c8[64] = { 0U };
const u8 av1_s7pr_ro_004294d8[64] = { 0U };
const u8 av1_s7pr_ro_004294e8[64] = { 0U };
const u8 av1_s7pr_ro_0040ff28[64] = { 0U };
const u8 av1_s7pr_ro_004294f8[64] = { 0U };
const u8 av1_s7pr_ro_00429508[64] = { 0U };
const u8 av1_s7pr_ro_00429518[64] = { 0U };
const u8 av1_s7pr_ro_00429528[64] = { 0U };
const u8 av1_s7pr_ro_0040ff40[64] = { 0U };
const u8 av1_s7pr_ro_00429538[64] = { 0U };
const u8 av1_s7pr_ro_00429548[64] = { 0U };
const u8 av1_s7pr_ro_00429558[64] = { 0U };
const u8 av1_s7pr_ro_00429568[64] = { 0U };
const u8 av1_s7pr_ro_00429570[64] = { 0U };
const u8 av1_s7pr_ro_00429580[64] = { 0U };
const u8 av1_s7pr_ro_0040ff58[64] = { 0U };
const u8 av1_s7pr_ro_00429590[64] = { 0U };
const u8 av1_s7pr_ro_0040ff78[64] = { 0U };
const u8 av1_s7pr_ro_00429a40[64] = { 0U };

u32 av1_s7pr_vt_0040dfa8[16] = { 0U };
u32 av1_s7pr_vt_00408eb0[16] = { 0U };
u32 av1_s7pr_vt_0040e980[16] = { 0U };
u32 av1_s7pr_vt_0040e818[16] = { 0U };
u32 av1_s7pr_vt_0040e6f8[16] = { 0U };
u32 av1_s7pr_vt_00411728[16] = { 0U };
u32 av1_s7pr_vt_00410150[16] = { 0U };
u32 av1_s7pr_vt_004101d0[16] = { 0U };
u32 av1_s7pr_vt_004103d8[16] = { 0U };
u32 av1_s7pr_vt_00410420[16] = { 0U };

u8 av1_s7pr_g_003e4110[64] = { 0U };
u8 av1_s7pr_g_003e5700[256] = { 0U };
u8 av1_s7pr_g_003e5725[16] = { 0U };
u8 av1_s7pr_g_003e5734[16] = { 0U };
u8 av1_s7pr_g_003e57ac[16] = { 0U };
u8 av1_s7pr_g_003e5aec[16] = { 0U };
f32 av1_s7pr_g_0042908c = 0.0f;
s32 av1_s7pr_g_0042cc40 = 0;
u8 av1_s7pr_g_004352c8[64] = { 0U };
u8 av1_s7pr_g_00437330[1024] = { 0U };
u8 av1_s7pr_g_00437580[128] = { 0U };
u8 av1_s7pr_g_0043f9f0[128] = { 0U };
u8 av1_s7pr_g_00440000[4608] = { 0U };
u8 av1_s7pr_g_00440d10[512] = { 0U };
u8 av1_s7pr_g_00440f30[256] = { 0U };
u8 av1_s7pr_g_00441020[256] = { 0U };
u8 av1_s7pr_g_0044112c[16] = { 0U };
u8 av1_s7pr_g_00441178[256] = { 0U };
u8 av1_s7pr_g_00441200[256] = { 0U };
u8 av1_s7pr_g_00441308[256] = { 0U };
u8 av1_s7pr_g_004413d8[256] = { 0U };
u8 av1_s7pr_g_00441408[512] = { 0U };
u8 av1_s7pr_g_00441430[64] = { 0U };

void av1_s7pr_00212500(void *p) { (void)p; }
void av1_s7pr_00212ba8(void) {}
s32 av1_s7pr_0021d098(void *p) { (void)p; return 0; }
void av1_s7pr_0021f030(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7pr_0021f078(void *p, void *buf, s32 cnt, s32 stride) {
    (void)p; (void)buf; (void)cnt; (void)stride;
}
void av1_s7pr_0021f1c8(void *list, void *item) { (void)list; (void)item; }
void av1_s7pr_0021f390(void *list, void *item) { (void)list; (void)item; }
void av1_s7pr_00217798(void *list, void *item) { (void)list; (void)item; }
void av1_s7pr_00217960(void *list, void *item) { (void)list; (void)item; }
void av1_s7pr_00219fe0(void) {}
void av1_s7pr_0021a018(void) {}
void av1_s7pr_0021a1d0(void) {}
void av1_s7pr_00222388(void) {}
void av1_s7pr_00223228(void) {}
void av1_s7pr_00223560(s32 a0) { (void)a0; }
void av1_s7pr_00227888(void *p, s32 n) { (void)p; (void)n; }
void *av1_s7pr_0022d220(void *p, void *a1, void *a2, void *a3, void *t0) {
    (void)a1; (void)a2; (void)a3; (void)t0; return p;
}
void av1_s7pr_0024e9c8(s32 a, s32 b) { (void)a; (void)b; }
void *av1_s7pr_00252bb0(void *mem, void *o, void *a2, u16 a3, s16 a4) {
    (void)mem; (void)o; (void)a2; (void)a3; (void)a4; return NULL;
}
void av1_s7pr_002531c8(void) {}
void av1_s7pr_00253288(s32 a) { (void)a; }
void av1_s7pr_00253310(void) {}
void av1_s7pr_00253a48(s32 a0) { (void)a0; }
u32 av1_s7pr_00253cc0(void) { return 0U; }
void *av1_s7pr_00253ce8(void *p) { (void)p; return NULL; }
void av1_s7pr_00256820(void *a0, void *a1, void *a2, u32 a3, void *t0, void *t1, void *t2, u32 t3, s32 s0, s32 s1, s32 s2) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; (void)s0; (void)s1; (void)s2;
}
void av1_s7pr_002570b8(f32 a, f32 b, f32 c) { (void)a; (void)b; (void)c; }
void av1_s7pr_002572b0(f32 a, f32 b, f32 c) { (void)a; (void)b; (void)c; }
void av1_s7pr_00257b70(s32 a0, s32 a1, u32 a2, u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s7pr_00257e78(void *p) { (void)p; }
void av1_s7pr_0025a808(void) {}
void av1_s7pr_0025abc8(u16 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7pr_0025ce98(u16 h, void *a2) { (void)h; (void)a2; }
void av1_s7pr_00271318(void *p) { (void)p; }
const void *av1_s7pr_002826f0(const void *ro, s32 i) { (void)ro; (void)i; return NULL; }
void *av1_s7pr_00282738(void *p) { (void)p; return NULL; }
void av1_s7pr_00287fe0(f32 a, f32 b) { (void)a; (void)b; }
void av1_s7pr_002880d8(f32 a, f32 b) { (void)a; (void)b; }
void av1_s7pr_00288258(f32 a, f32 b) { (void)a; (void)b; }
void av1_s7pr_0028b508(void) {}
void av1_s7pr_0028b530(void) {}
void av1_s7pr_0028b988(void) {}
void av1_s7pr_0028b998(void) {}
void av1_s7pr_0028ba08(void *p) { (void)p; }
void av1_s7pr_0028bfc0(s32 a) { (void)a; }
void av1_s7pr_0028c018(void) {}
void *av1_s7pr_0028d5c0(s32 a0, const void *a1, void *a2, s32 a3) {
    (void)a0; (void)a1; (void)a2; (void)a3; return NULL;
}
void av1_s7pr_0028df88(void *a0, void *a1, void **a2, u32 *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s7pr_0028e020(void *p) { (void)p; }
void av1_s7pr_0028f318(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7pr_0029b520(void) {}
void av1_s7pr_0029b570(void) {}
void av1_s7pr_0029d5e0(void) {}
void av1_s7pr_0029d640(void) {}
void av1_s7pr_002a0158(void) {}
void av1_s7pr_002a01a0(void) {}
void av1_s7pr_002a08b0(void) {}
void av1_s7pr_002a0cf8(void) {}
void av1_s7pr_002a0e20(void) {}
void av1_s7pr_002a0e70(void) {}
void av1_s7pr_002a1010(void) {}
void av1_s7pr_002a1060(void) {}
void av1_s7pr_002a1318(void) {}
void av1_s7pr_002a1368(void) {}
void av1_s7pr_002a1a80(void) {}
void av1_s7pr_002a1bf8(void) {}
void av1_s7pr_002a2808(void *a0, void *a1, void *a2, u32 a3, u32 t0) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0;
}
void av1_s7pr_002ac5f0(void) {}
void av1_s7pr_002ac730(void) {}
void av1_s7pr_002509e0(void) {}
void av1_s7pr_002abd00(void) {}
void av1_s7pr_002abd68(void) {}
void av1_s7pr_002ada50(void) {}
void av1_s7pr_002adbc8(void) {}
void av1_s7pr_002ae948(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7pr_002aec80(void) {}
void av1_s7pr_002b0208(void) {}
void av1_s7pr_002b02f8(void) {}
void av1_s7pr_002b16c0(void) {}
void av1_s7pr_002b25f0(void *p) { (void)p; }
void av1_s7pr_002b33d0(void) {}
void av1_s7pr_002b4120(void) {}
void av1_s7pr_002b41a0(void) {}
u32 av1_s7pr_002c1070(void *p) { (void)p; return 0U; }
f32 av1_s7pr_002c5f30(void) { return 0.0f; }
void av1_s7pr_002c5c40(void *o, void *fld, const void *nm, f32 a, f32 b, f32 c, s32 d) {
    (void)o; (void)fld; (void)nm; (void)a; (void)b; (void)c; (void)d;
}
void av1_s7pr_002c5c88(void *o, void *fld, const void *nm, s32 a3, s32 t0, s32 t1, s32 t2) {
    (void)o; (void)fld; (void)nm; (void)a3; (void)t0; (void)t1; (void)t2;
}
void av1_s7pr_002c5cc8(void *o, void *fld, const void *nm, s32 d, s32 e) {
    (void)o; (void)fld; (void)nm; (void)d; (void)e;
}
void av1_s7pr_002c5d98(void *o, void *fld, const void *nm, f32 a, f32 b, f32 c, s32 d, f32 m1, f32 m2, f32 m3, f32 m4, f32 m5, f32 m6) {
    (void)o; (void)fld; (void)nm; (void)a; (void)b; (void)c; (void)d; (void)m1; (void)m2; (void)m3; (void)m4; (void)m5; (void)m6;
}
void av1_s7pr_002c6aa8(void *p) { (void)p; }
s32 av1_s7pr_002c6b30(void *a0, char *buf, s32 len) { (void)a0; (void)buf; (void)len; return 0; }
void av1_s7pr_00333a40(void *s1, void *s0) { (void)s1; (void)s0; }
void av1_s7pr_003485d0(void *g, u8 a1, f32 *arr) { (void)g; (void)a1; (void)arr; }
void av1_s7pr_0036a870(s32 a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s7pr_00376de8(void *a0, u16 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s7pr_00377798(void) {}
void *av1_s7pr_00380e38(void *p, s32 c, s32 n) { (void)c; (void)n; return p; }
void av1_s7pr_003821d0_u(char *buf, const void *fmt, u32 val) { (void)buf; (void)fmt; (void)val; }
void av1_s7pr_003941a0(s32 a) { (void)a; }
void av1_s7pr_00394bf8(void) {}
void av1_s7pr_00394cb8(s32 a) { (void)a; }
void av1_s7pr_00397d18(void *a0, s32 i, void *a1, void *a2) { (void)a0; (void)i; (void)a1; (void)a2; }
