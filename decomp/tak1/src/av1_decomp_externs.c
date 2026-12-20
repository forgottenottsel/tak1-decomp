#include "ps2_types.h"

/* Clean-room host extern shims for Tak 1 (SLUS-20519) M3 units.
 * Compiled into opentak_decomp_tak1 for native host builds; excluded from units.json.
 */

const u32 av1_decomp_externs_abi_version = 1U;

/* Host MMIO shadow registers for engine_core.c */
volatile u32 av1_host_ipu_ctrl = 0U;
volatile u32 av1_host_ipu_bp = 0U;

/* Renderer3 state & light table externs */
typedef struct Av1Renderer3State {
    u8 pad0[0x118];
    s32 force_enable;
    u8 enable_flag;
} Av1Renderer3State;

typedef struct Av1LightEntry {
    u32 flags;
    OpenTakVec3 dir;
    f32 pad10;
    f32 pad14;
    OpenTakVec3 color;
} Av1LightEntry;

typedef struct Av1R3Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Av1R3Vec4;

Av1Renderer3State av1_r3_state_004371B0;
u8 av1_r3_active_004410FC[16];
s32 av1_r3_light_count_004289E0 = 0;
s32 av1_r3_dirty_004289E4 = 0;
Av1LightEntry *av1_r3_lights_0042CBE8[16];
u8 av1_r3_tint_dirty_00441354[16];
f32 av1_r3_tint_scale_00441350[4] = { 1.0f, 0.0f, 0.0f, 0.0f };

void av1_r3_submit_light_003999A0(
    s32 idx,
    const Av1R3Vec4 *dir,
    const Av1R3Vec4 *unk1,
    const Av1R3Vec4 *col0,
    const Av1R3Vec4 *col1,
    s32 flag_a,
    s32 flag_b,
    f32 extra) {
    (void)idx;
    (void)dir;
    (void)unk1;
    (void)col0;
    (void)col1;
    (void)flag_a;
    (void)flag_b;
    (void)extra;
}

/* Avalanche vtable slot pointers (0x0011ecc8) */
typedef struct Av1VtableObj {
    u8 pad0[0x1a0];
    const u8 *vptr;
} Av1VtableObj;

Av1VtableObj *av1_slot_0_00421524 = NULL;
Av1VtableObj *av1_slot_1_00421528 = NULL;
Av1VtableObj *av1_slot_2_0042152C = NULL;
Av1VtableObj *av1_slot_3_00421530 = NULL;
Av1VtableObj *av1_slot_4_00421534 = NULL;
Av1VtableObj *av1_slot_5_00421538 = NULL;

/* PS2 GS texture table pointer (0x0025c9a0) */
typedef struct Av1TexEntry {
    u8 pad0[0x20];
    u64 flags;
    u8 pad28[0x58];
} Av1TexEntry;

static Av1TexEntry av1_tex_table_dummy[1];
Av1TexEntry *av1_tex_table_00428B10 = av1_tex_table_dummy;

/* MPEG / IPU subsystem rodata & helper shims */
const char av1_rodata_0041D7B8[32] = "work area size is too small";
const char av1_rodata_0041DA98[40] = "slice_start_code(0x%08x) out of range";
const char av1_rodata_0041DAC0[32] = "_sliceA0(): error happens";
const char av1_rodata_0041DC18[41] = "Too small buffer size for %dx%d picture\n";

void av1_sub_00375F40(void *ctx, s32 nbits) { (void)ctx; (void)nbits; }
s32 av1_sub_00375E88(void *ctx, s32 nbits) { (void)ctx; (void)nbits; return 0; }
void av1_sub_00370100(void *inner) { (void)inner; }
void av1_sub_00370010(void *inner) { (void)inner; }
s32 av1_mpeg_get_mb_addr_inc_00372B38(void *ctx) { (void)ctx; return 0; }
u32 av1_mpeg_show_bits_00373C50(void *ctx, s32 bits) { (void)ctx; (void)bits; return 1U; }
void av1_mpeg_skip_bits_00373D58(void *ctx, s32 bits) { (void)ctx; (void)bits; }
s32 av1_mpeg_get_bits_00373E48(void *ctx, s32 nbits) { (void)ctx; (void)nbits; return 0; }
void av1_sub_00374570(void *ctx) { (void)ctx; }
void av1_sub_0036FA70(s32 handle) { (void)handle; }
void av1_mpeg_setup_mb_00375200(void *s, void *a, s32 n) { (void)s; (void)a; (void)n; }
void av1_mpeg_setup_mb2_00375310(void *s, void *a, void *b, s32 n) { (void)s; (void)a; (void)b; (void)n; }
void av1_sprintf_003821D0(s8 *buf, const char *fmt, s32 w, s32 h) {
    (void)fmt;
    (void)w;
    (void)h;
    if (buf != NULL) {
        buf[0] = 0;
    }
}


/* CRT0 startup & first Avalanche TU shims (crt0.c) */
u8 av1_bss_start_0042c380[64];
u8 av1_bss_end_0045f780[64];
s32 av1_crt0_argc_00435100 = 0;
char *av1_crt0_argv_00435104[2] = { NULL, NULL };

void av1_FlushCache_0038b7c0(s32 mode) { (void)mode; }
void av1_sub_00105068(void *self) { (void)self; }
void av1_sub_001050a0(void *self, s32 flags) { (void)self; (void)flags; }
void av1_sub_00100340(void *self, s32 mode) { (void)self; (void)mode; }
void av1_sub_00100bc8(void *self) { (void)self; }
void av1_operator_delete_0021d2b8(void *ptr) { (void)ptr; }

/* AABB / MMI math shims (mmi_math.c) */
f32 av1_aabb_flt_max_00429a2c = 3.40282347e+38f;

/* Core application & game loop shims (main_loop.c / game_loop_runframe.c) */
typedef struct Av1EngineTimer {
    u32 frame_count;
    u32 current_ms;
    u32 prev_ms;
    u32 raw_delta_ms;
    u32 scaled_delta_ms;
    u32 prev_total_ms;
    u32 total_ms;
    f32 delta_sec;
    f32 prev_total_sec;
    f32 total_sec;
    f32 smoothed_delta_sec;
    f32 prev_smoothed_sec;
    f32 smoothed_total_sec;
    f32 smooth_new_weight;
    f32 smooth_old_weight;
    s32 time_scale_mode;
    s32 time_scale_shift;
    u8 single_step;
    u8 pad45[3];
    u32 max_delta_ms;
} Av1EngineTimer;

void *av1_g_app_0042a39c = NULL;
void *av1_g_game_00421624 = NULL;
Av1EngineTimer av1_g_timer_0043f9a0;
u8 av1_step_frames_00441118 = 1U;

void av1_sif_init_rpc_0038d9b0(s32 mode) { (void)mode; }
void av1_sif_exit_rpc_0038d590(void) {}
void av1_init_subsystems_00334120(void) {}
void *av1_mem_alloc_0021d208(s32 size) { (void)size; return NULL; }
void av1_mem_free_0021d348(void *ptr) { (void)ptr; }
void av1_scePadEnd_0036cfe0(void) {}
void av1_SoundDriver_Update_0034b330(void *sound) { (void)sound; }
void av1_SoundDriver_Shutdown_00349280(void *sound) { (void)sound; }
u32 av1_EngineTimer_GetTicksMs_0021ff30(void) { return 0U; }
u32 av1_float_to_u32_002126d0(f32 val) { return (val > 0.0f) ? (u32)val : 0U; }
void av1_GameLoop_PauseTick_002d6d48(void *loop) { (void)loop; }
s32 av1_engine_init_display_00219c58(void) { return 1; }
s32 av1_GameApp_InitEngine_002d7da8(void *app) { (void)app; return 1; }
s32 av1_engine_init_renderer_0028abd0(void) { return 1; }
void av1_engine_shutdown_renderer_0028ae58(void) {}
void av1_engine_reset_timer_0021a168(void) {}
void av1_tak_shutdown_audio_00287470(void) {}
void av1_tak_shutdown_hud_0010cd80(void *hud, s32 flag) { (void)hud; (void)flag; }
void av1_tak_shutdown_world_00287050(s32 flag) { (void)flag; }
void av1_mem_mgr_unhook_0022a6d8(void *mgr, void *hook) { (void)mgr; (void)hook; }
