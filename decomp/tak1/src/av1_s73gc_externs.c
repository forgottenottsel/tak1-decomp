#include "ps2_types.h"

/* Host extern shims and 64-bit safe ptr32 shadow table for Tak 1 Sprint 7.3 GameCore/Cutscene (av1_s73gc_*). */

#if !defined(__mips__)
#include <string.h>

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S73GcPtrSlot;

enum { AV1_S73GC_PTR_TAB_CAP = 4096 };
static Av1S73GcPtrSlot av1_s73gc_ptr_tab[AV1_S73GC_PTR_TAB_CAP];
static u32 av1_s73gc_ptr_next = 0U;

u8 *av1_s73gc_ptr32_read(const void *base, s32 off) {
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
    for (i = 0U; i < (u32)AV1_S73GC_PTR_TAB_CAP; i++) {
        if (av1_s73gc_ptr_tab[i].used != 0U &&
            av1_s73gc_ptr_tab[i].key == key &&
            av1_s73gc_ptr_tab[i].lo32 == raw32) {
            return av1_s73gc_ptr_tab[i].val;
        }
    }
    return NULL;
}

void av1_s73gc_ptr32_write(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S73GC_PTR_TAB_CAP; i++) {
        if (av1_s73gc_ptr_tab[i].used != 0U && av1_s73gc_ptr_tab[i].key == key) {
            av1_s73gc_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s73gc_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S73GC_PTR_TAB_CAP; i++) {
        if (av1_s73gc_ptr_tab[i].used == 0U) {
            av1_s73gc_ptr_tab[i].key = key;
            av1_s73gc_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s73gc_ptr_tab[i].lo32 = lo32;
            av1_s73gc_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s73gc_ptr_tab[av1_s73gc_ptr_next].key = key;
    av1_s73gc_ptr_tab[av1_s73gc_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s73gc_ptr_tab[av1_s73gc_ptr_next].lo32 = lo32;
    av1_s73gc_ptr_tab[av1_s73gc_ptr_next].used = 1U;
    av1_s73gc_ptr_next = (av1_s73gc_ptr_next + 1U) & (u32)(AV1_S73GC_PTR_TAB_CAP - 1);
}
#endif

typedef struct {
    const char *f0;
    const char *f4;
    const char *f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S73Gc3DED38;

typedef struct {
    const void *f0;
    s32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} Av1S73Gc4095A0;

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
} Av1S73Gc434930;

typedef struct {
    u32 f0;
    u32 pad[4];
} Av1S73GcLuiU32;

typedef struct {
    u8 *f0;
    u32 pad[4];
} Av1S73GcLuiPtr;

typedef struct {
    const void *f0;
    u32 f4;
    u32 f8;
} Av1S73Gc409140;

OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003e0a40[16] = { 0U };
OPENTAK_ALIGNED(8) const f32 av1_s73gc_ro_003da3a0[14] = {
    135.0f, 95.0f, 159.0f, 400.0f, 338.0f, 380.0f, 490.0f,
    370.0f, 505.0f, 240.0f, 505.0f, 185.0f, 482.0f, 85.0f
};
OPENTAK_ALIGNED(8) const u8 av1_s73gc_ro_003df3b8[64] = { 0U };
OPENTAK_ALIGNED(8) const s32 av1_s73gc_ro_003e5700[4] = { 512, 448, 512, 448 };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ed2e0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ed3a8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ed3c8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ed470[16] = { 0U };
const char av1_s73gc_ro_003ef9b8[] = "\251 2003 Avalanche Software LC.  Developed by Avalanche Software.";
const char av1_s73gc_ro_003efe70[] = "shell\\gadgets.dbl";
const char av1_s73gc_ro_003f01c8[] = "Would you like to continue without formatting?";
const char av1_s73gc_ro_003f1010[] = "sizeof( ts_Actor ) : %d\n";
const char av1_s73gc_ro_003f1030[] = "sizeof( CActor ) : %d\n";
const char av1_s73gc_ro_003f1048[] = "sizeof( CProtagonist ) : %d\n";
const char av1_s73gc_ro_003f1068[] = "sizeof( CSimple ) : %d\n";
const char av1_s73gc_ro_003f1080[] = "sizeof( CFloater ) : %d\n";
const char av1_s73gc_ro_003f10a0[] = "sizeof( CMover ) : %d\n";
const char av1_s73gc_ro_003f10b8[] = "sizeof( CFighter ) : %d\n";
const char av1_s73gc_ro_003f10d8[] = "sizeof( CTriggerBox ) : %d\n";
const char av1_s73gc_ro_003f10f8[] = "sizeof( CVolTrigger ) : %d\n";
const char av1_s73gc_ro_003f1118[] = "sizeof( CPickup ) : %d\n";
const char av1_s73gc_ro_003f1130[] = "sizeof( CPlant ) : %d\n";
const char av1_s73gc_ro_003f1148[] = "sizeof( CGremlin ) : %d\n";
const char av1_s73gc_ro_003f1168[] = "sizeof( CExploder ) : %d\n";
const char av1_s73gc_ro_003f1260[] = "players\\dave\\dave.dbl";
const char av1_s73gc_ro_003f1278[] = "players\\dave\\dave.mdb";
const char av1_s73gc_ro_003f1c48[] = "This feature not available in this demo.";
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003f36b8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003fe768[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003fe830[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003fe850[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003fe8f8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ff5d0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ff698[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ff6b8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ff760[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ff940[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ff960[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_003ffa08[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00400a50[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00400b18[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00400b38[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00400be0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00400e28[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00400ee8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_004010f0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_004011b0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00403b58[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00403b98[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_004044a8[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00406090[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_004060f0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00407388[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00407b38[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00408580[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00408940[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00408c80[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00414798[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00414858[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00420dc0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00420e88[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00422160[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00422168[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00422368[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_00422378[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_ro_004227c0[16] = { 0U };

Av1S73Gc3DED38 av1_s73gc_ro_003ded38[0x36] = { { "", "", "", 0U, 0, 0U, 0U } };
Av1S73Gc409140 av1_s73gc_ro_00409140[8] = { { NULL, 0U, 0U } };
Av1S73Gc4095A0 av1_s73gc_ro_004095a0[249] = { { NULL, 0, 0U, 0U, 0U } };

u32 av1_s73gc_gp_00420af8 = 0U;
f32 av1_s73gc_g_00420b08 = 0.0f;
f32 av1_s73gc_g_00420b5c = 0.0f;
u8 av1_s73gc_gp_00420c74 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_00420b48[16] = { 0U };
const char av1_s73gc_g_00420dc0[] = "menu_entry";
const char av1_s73gc_g_00420e88[] = "menu_select";
u8 *av1_s73gc_gp_00420f04 = NULL;
const char av1_s73gc_g_00420f20[] = "Yes";
const char av1_s73gc_g_00420f28[] = "No";
const char av1_s73gc_g_00420f38[] = "Format Failed!";
u8 *av1_s73gc_g_00421628 = NULL;
Av1S73GcLuiU32 av1_s73gc_lui_00421628 = { 0U, { 0U } };
u8 av1_s73gc_gp_00421634 = 0U;
const char av1_s73gc_g_00421c10[] = "-1";
const char av1_s73gc_g_00421c18[] = "warp";
OPENTAK_ALIGNED(8) const u8 av1_s73gc_g_00421d10[16] = { 0x6cU, 0x6fU, 0x61U, 0x64U, 0x69U, 0x6eU, 0x67U, 0x74U, 0x61U, 0x6bU, 0U };
const char av1_s73gc_g_00421d20[] = "%s.dbu";
u8 *av1_s73gc_gp_00421f38 = NULL;
u8 *av1_s73gc_g_00421f38 = NULL;
Av1S73GcLuiPtr av1_s73gc_lui_00421f38 = { NULL, { 0U } };
Av1S73GcLuiPtr av1_s73gc_lui_0042a8f8 = { NULL, { 0U } };
Av1S73GcLuiPtr av1_s73gc_lui_0042b988 = { NULL, { 0U } };
const char av1_s73gc_g_004221b0[] = "none";
const char av1_s73gc_g_00422358[] = "level\\%sSound";
const char av1_s73gc_g_00422368[] = "EnvironmentalAI";
const char av1_s73gc_g_00422378[] = "Plants";
const char av1_s73gc_g_00422380[] = "plants";
const char av1_s73gc_g_00422388[] = "voiceover";
u8 *av1_s73gc_gp_00422d38 = NULL;
u8 *av1_s73gc_gp_0042820c = NULL;
u8 *av1_s73gc_g_0042820c = NULL;
u8 *av1_s73gc_g_00429030 = NULL;
const u8 *av1_s73gc_gp_00429668 = NULL;
u8 *av1_s73gc_g_0042a8f8 = NULL;
u8 *av1_s73gc_gp_0042a8f8 = NULL;
u8 *av1_s73gc_gp_0042a8fc = NULL;
Av1S73GcLuiU32 av1_s73gc_lui_0042ad48 = { 0U, { 0U } };
u32 av1_s73gc_gp_0042ad4c = 0U;
u8 *av1_s73gc_g_0042ad84 = NULL;
u8 *av1_s73gc_gp_0042ad84 = NULL;
u8 *av1_s73gc_g_0042b988 = NULL;
u8 *av1_s73gc_gp_0042b988 = NULL;
u32 av1_s73gc_g_0042c670 = 0U;
u32 av1_s73gc_g_0042c6a8 = 0U;
u32 av1_s73gc_g_0042c6b0 = 0U;
u32 av1_s73gc_g_0042c6e0 = 0U;
u32 av1_s73gc_g_0042c820 = 0U;
u32 av1_s73gc_g_0042c824 = 0U;
Av1S73Gc434930 av1_s73gc_g_0042c890 = { 0U, 0, 0, { 0U }, 0, { 0U }, 0U, 0U, { 0U } };
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_0042c8a0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_0042c910[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_0042c920[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_0042c950[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_0042c970[16] = { 0U };
u32 av1_s73gc_g_0042c980 = 0U;
u32 av1_s73gc_g_0042c984 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_0042d780[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_004338c0[256] = { 0U };
Av1S73Gc434930 av1_s73gc_g_00434930 = { 0U, 0, 0, { 0U }, 0, { 0U }, 0U, 0U, { 0U } };
u32 av1_s73gc_g_00434934 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s73gc_g_00434b50[64] = { 0U };
u32 av1_s73gc_g_0043f9dc = 0U;
u8 *av1_s73gc_g_00440f64 = NULL;
u8 *av1_s73gc_g_00444360 = NULL;

void av1_s73gc_c_00108120_vp(void *a0) { (void)a0; }
s32 av1_s73gc_c_0010b390_piii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
s32 av1_s73gc_c_0010c970_ipi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s73gc_c_0010ed88_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0010f648_v(void) {}
s32 av1_s73gc_c_0010f648_i(void) { return 0; }
void av1_s73gc_c_0010ff90_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00114090_vp(void *a0) { (void)a0; }
void av1_s73gc_c_001154f8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00122f18_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00123158_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00123188_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00123e90_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0012d460_vp(void *a0) { (void)a0; }
void *av1_s73gc_c_0012e1d8_p(void) { return NULL; }
void av1_s73gc_c_00136f88_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0013fed0_v(void) {}
void *av1_s73gc_c_0013fed0_p(void) { return NULL; }
void av1_s73gc_c_0013fed8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_001401e0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00141678_vp(void *a0) { (void)a0; }
s32 av1_s73gc_c_00141678_ip(void *a0) { (void)a0; return 0; }
s32 av1_s73gc_c_00141878_ip(void *a0) { (void)a0; return 0; }
void av1_s73gc_c_00141998_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s73gc_c_00141ec8_ip(void *a0) { (void)a0; return 0; }
s32 av1_s73gc_c_001432c8_ippp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s73gc_c_0014eea8_vpiii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s73gc_c_0014f808_vp(void *a0) { (void)a0; return a0; }
void av1_s73gc_c_0014f920_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0014fb60_v(void) {}
void av1_s73gc_c_0014fc98_vp(void *a0) { (void)a0; }
u8 av1_s73gc_c_0014fc98_uppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0U; }
void av1_s73gc_c_001514f0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00151a38_vppp(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s73gc_c_001b0ad8_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s73gc_c_001b93c0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_001c48a8_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_001c78a0_vp(void *a0) { (void)a0; }
void av1_s73gc_c_002174f0_vpppp(const void *a0, ...) { (void)a0; }
void av1_s73gc_c_0021d098_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0021d158_vp(void) {}
void *av1_s73gc_c_0021d158_pu(u32 a0) { (void)a0; return NULL; }
void *av1_s73gc_c_0021d208_pu(u32 a0) { (void)a0; return NULL; }
void av1_s73gc_c_0021d2b8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0021f8a0_vf(f32 f1) { (void)f1; }
void av1_s73gc_c_00226b80_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00227370_vpfff(void *a0, f32 f1, f32 f2, f32 f3) { (void)a0; (void)f1; (void)f2; (void)f3; }
void av1_s73gc_c_00250340_vf(f32 f1) { (void)f1; }
void av1_s73gc_c_00274de8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00287ce0_v(void) {}
void *av1_s73gc_c_00287fe0_vpuff(const void *a0, u32 a1, f32 f1, f32 f2) { (void)a0; (void)a1; (void)f1; (void)f2; return NULL; }
void av1_s73gc_c_002ae140_p(void) {}
void *av1_s73gc_c_002ae140_pp(void *a0) { (void)a0; return NULL; }
void *av1_s73gc_c_002ae188_ppu(void *a0, u32 a1) { (void)a0; (void)a1; return NULL; }
void *av1_s73gc_c_002be098_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s73gc_c_002bdfe0_vppf(void *a0, void *a1, f32 f1) { (void)a0; (void)a1; (void)f1; }
void *av1_s73gc_c_002bfd28_ppu(void *a0, u32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s73gc_c_002dd198_vp(void *a0) { (void)a0; }
void av1_s73gc_c_002dd218_vp(void *a0) { (void)a0; }
void *av1_s73gc_c_002f8b20_vp(void *a0) { (void)a0; return a0; }
void *av1_s73gc_c_0030bc98_vpp(void *a0, void *a1) { (void)a0; (void)a1; return a0; }
void *av1_s73gc_c_0030d7f8_vpp(void *a0, void *a1) { (void)a0; (void)a1; return a0; }
void *av1_s73gc_c_00324b80_vpp(void *a0, void *a1) { (void)a0; (void)a1; return a0; }
void av1_s73gc_c_00335148_v(void) {}
void av1_s73gc_c_0033a9f0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033aaa8_vpfu(void *a0, f32 f1, u32 a1) { (void)a0; (void)f1; (void)a1; }
void av1_s73gc_c_0033b0f8_vpfu(void *a0, f32 f1, u32 a1) { (void)a0; (void)f1; (void)a1; }
void *av1_s73gc_c_0033b5d0_vp(void *a0) { (void)a0; return a0; }
void *av1_s73gc_c_0033f410_vp(void *a0) { (void)a0; return a0; }
void av1_s73gc_c_0033f5a8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033fcd8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00343a58_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00343d40_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00349470_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00349b00_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0034ab30_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0034b260_vppu(void *a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_0034df28_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_0034e128_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00380c84_vppu(void *a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_00380e38_vpui(void *a0, s32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_0038131c_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s73gc_c_00385298_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }

void av1_s73gc_c_00105dd0_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0010b550_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0010f608_v(void) {}
s32 av1_s73gc_c_0010ff98_ip(void *a0) { (void)a0; return 0; }
void *av1_s73gc_c_0010ffb8_pp(void *a0) { (void)a0; return NULL; }
void av1_s73gc_c_00123210_vp(void *a0) { (void)a0; }
void av1_s73gc_c_001237a0_vpppppp(void *a0, const void *a1, void *a2, s32 a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void *av1_s73gc_c_00123970_pppppui(void *a0, const void *a1, const void *a2, s32 a3, u32 a4, u32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return NULL; }
void *av1_s73gc_c_00123990_pppppui(void *a0, const void *a1, const void *a2, s32 a3, u32 a4, u32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return NULL; }
void av1_s73gc_c_00123ad0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_001242a8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00125190_v(void) {}
void *av1_s73gc_c_0012e1e0_pp(void *a0) { (void)a0; return a0; }
void av1_s73gc_c_00137c18_vpfi(void *a0, f32 f1, s32 a1) { (void)a0; (void)f1; (void)a1; }
void av1_s73gc_c_00138808_vpiu(void *a0, s32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_0013d530_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s73gc_c_001404b0_pp(void *a0) { (void)a0; return NULL; }
s32 av1_s73gc_c_00140670_ipi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s73gc_c_00141040_vp(void *a0) { (void)a0; }
void av1_s73gc_c_001429a0_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00142a48_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00143448_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00143928_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s73gc_c_00143df0_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s73gc_c_001472d0_vppppppp(void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9; }
void av1_s73gc_c_00158aa8_vp(void *a0) { (void)a0; }
s32 av1_s73gc_c_001b9440_ip(void *a0) { (void)a0; return 0; }
void av1_s73gc_c_0020c658_vpiff(void *a0, s32 a1, f32 f1, f32 f2) { (void)a0; (void)a1; (void)f1; (void)f2; }
void av1_s73gc_c_0020d3f0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0020d410_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73gc_c_0021ab18_pppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
s32 av1_s73gc_c_0021b170_ippppp(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 1; }
void av1_s73gc_c_0021b238_vp(void *a0) { (void)a0; }
void av1_s73gc_c_002503f0_vi(s32 a0) { (void)a0; }
void *av1_s73gc_c_00252bb0_ppppii(void *a0, void *a1, void *a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return NULL; }
void av1_s73gc_c_00252e90_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00267cf8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_002753a0_viipf(s32 a0, s32 a1, void *a2, f32 f1) { (void)a0; (void)a1; (void)a2; (void)f1; }
void av1_s73gc_c_00275d00_viiiiiffffff(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; (void)f6; }
void *av1_s73gc_c_002874f8_pp(const void *a0) { (void)a0; return NULL; }
void av1_s73gc_c_00287bc8_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_00287d70_vi(s32 a0) { (void)a0; }
void av1_s73gc_c_00287da0_viff(s32 a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s73gc_c_00287e28_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00287f88_v(void) {}
void *av1_s73gc_c_00288540_p(void) { return NULL; }
void av1_s73gc_c_00288920_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_002889f0_vpppiiii(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s73gc_c_0028c068_vi(s32 a0) { (void)a0; }
void av1_s73gc_c_0028c080_v(void) {}
void *av1_s73gc_c_0028c0a8_p(void) { return NULL; }
void av1_s73gc_c_0028c1f8_vpiiiii(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s73gc_c_0028edb0_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00298b58_vppl(const void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s73gc_c_00298c70_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s73gc_c_00299a80_vp(void *a0) { (void)a0; }
void av1_s73gc_c_002aa0b8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_002aeca8_viiii(s32 a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s73gc_c_002ae118_pp(void *a0) { (void)a0; return NULL; }
void av1_s73gc_c_002af738_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_002bdf98_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_002be8f8_vf(f32 f1) { (void)f1; }
void *av1_s73gc_c_002c2328_pip(s32 a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s73gc_c_002c72c8_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s73gc_c_002c7398_vp(void *a0) { (void)a0; }
void *av1_s73gc_c_002d6ed0_pp(void *a0) { (void)a0; return a0; }
void av1_s73gc_c_002df280_vp(void *a0) { (void)a0; }
void av1_s73gc_c_002ee030_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_002fbaa8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00324cb8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00334388_vi(s32 a0) { (void)a0; }
void av1_s73gc_c_00334750_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s73gc_c_00334980_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00334b58_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00334bb8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73gc_c_00335de0_pp(void *a0) { (void)a0; return a0; }
void av1_s73gc_c_0033b310_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
s32 av1_s73gc_c_0033b3e0_ip(void *a0) { (void)a0; return 0; }
void av1_s73gc_c_0033bc00_vppi(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_0033bd40_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0033bdf0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033bfb8_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033bfd8_vpffff(void *a0, f32 f1, f32 f2, f32 f3, f32 f4) { (void)a0; (void)f1; (void)f2; (void)f3; (void)f4; }
void av1_s73gc_c_0033bff8_vpfff(void *a0, f32 f1, f32 f2, f32 f3) { (void)a0; (void)f1; (void)f2; (void)f3; }
void av1_s73gc_c_0033c310_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_0033c328_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033c630_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033ebb8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_0033f518_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
f32 av1_s73gc_c_0033f728_f(void) { return 0.0f; }
f32 av1_s73gc_c_0033f760_f(void) { return 0.0f; }
void av1_s73gc_c_0033f838_vpppiii(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s73gc_c_00340028_vpppiii(void *a0, void *a1, u32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s73gc_c_00340200_vpipp(void *a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s73gc_c_00340248_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s73gc_c_00340270_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s73gc_c_003402e0_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s73gc_c_00340348_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s73gc_c_003403a0_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_003403a8_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_003403f0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73gc_c_003404c8_vpffff(void *a0, f32 f1, f32 f2, f32 f3, f32 f4) { (void)a0; (void)f1; (void)f2; (void)f3; (void)f4; }
void av1_s73gc_c_00340618_vpffff(void *a0, f32 f1, f32 f2, f32 f3, f32 f4) { (void)a0; (void)f1; (void)f2; (void)f3; (void)f4; }
void av1_s73gc_c_003408b8_vpiiiii(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s73gc_c_00340e98_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00340f10_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00340f18_vp(void *a0) { (void)a0; }
void av1_s73gc_c_00340fc8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
f32 av1_s73gc_c_00341120_fp(void *a0) { (void)a0; return 0.0f; }
void av1_s73gc_c_00341938_vpffff(void *a0, f32 f1, f32 f2, f32 f3, f32 f4) { (void)a0; (void)f1; (void)f2; (void)f3; (void)f4; }
void av1_s73gc_c_00343d20_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_003450c0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73gc_c_00345770_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_003457c8_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_003457e8_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_00345800_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_00345810_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_00345820_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void *av1_s73gc_c_00345850_ppifffff(void *a0, s32 a1, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) { (void)a0; (void)a1; (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; return a0; }
void *av1_s73gc_c_00349910_ppf(void *a0, f32 f1) { (void)a0; (void)f1; return NULL; }
void av1_s73gc_c_00349968_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_003499a8_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s73gc_c_00349a88_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73gc_c_00349ac0_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s73gc_c_0034a130_vppii(void *a0, const void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s73gc_c_0034a668_pppp(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s73gc_c_0034b000_pppp(void *a0, const void *a1, const void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s73gc_c_0034b9a8_vppffi(void *a0, const void *a1, f32 f1, f32 f2, s32 a2) { (void)a0; (void)a1; (void)f1; (void)f2; (void)a2; }
void av1_s73gc_c_0034e1d8_vp(void *a0) { (void)a0; }
void av1_s73gc_c_0034e260_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void *av1_s73gc_c_00350020_pp(void *a0) { (void)a0; return NULL; }
void av1_s73gc_c_00368228_vi(s32 a0) { (void)a0; }
s32 av1_s73gc_c_003811d0_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s73gc_c_00381438_ip(const void *a0) { (void)a0; return 0; }
void av1_s73gc_c_00381908_vppu(void *a0, const void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73gc_c_003821d0_vppp(void *a0, const void *a1, const void *a2) { (void)a0; (void)a1; (void)a2; }
