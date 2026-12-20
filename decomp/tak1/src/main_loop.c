#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Core Application & Game Loop (0x002d7888..0x002d79b0, 0x00121bb8, 0x002d84e8).
 *
 * Verified live against SLUS_205.19 in Ghidra + PCSX2 PINE:
 *   - g_app  (0x0042a39c) = 0x00444520, vtable = 0x00413158 (GameApp)
 *   - g_game (0x00421624) = 0x0042e500, vtable = 0x00408c80 (TakGame : GameLoop)
 *
 * Compiled with SN ProDG ee-gcc 2.95.3-136 (-O2 -G0 -mno-split-addresses -fno-common).
 */

typedef struct Av1GameApp {
    u8 quit;
    u8 pad1[3];
    const u8 *vptr;
    char *cmdline;
    u8 config_0c[0xe4];
    u8 controller_f0[0x10];
    u8 sound_driver_100[0x1d4];
    void *mem_mgr_2d4;
    void *mem_hook_2d8;
    u8 pad2dc[0x9c];
    void *sub_378;
} Av1GameApp;

typedef struct Av1GameLoopState {
    const u8 *vptr;
} Av1GameLoopState;

typedef struct Av1GameLoop {
    Av1GameLoopState *current_state;
    Av1GameLoopState *next_state;
    u32 field_08;
    u8 quit_requested;
    u8 pad0d[3];
    s32 pause_mode;
    u8 pad14[0x90];
    void *input_ptr_a4;
    const u8 *vptr;
} Av1GameLoop;

typedef s32 (*Av1VcallRet0Fn)(void *self);
typedef void (*Av1VcallVoid1IntFn)(void *self, s32 arg0);

#if !defined(__mips__)
static inline s16 av1_ml_read_s16(const u8 *base, u32 off) {
    s16 val;
    memcpy(&val, base + off, sizeof(val));
    return val;
}
static inline void *av1_ml_read_ptr(const u8 *base, u32 off) {
    void *val;
    memcpy(&val, base + off, sizeof(val));
    return val;
}
static inline const u8 *av1_ml_read_u8ptr(const u8 *base, u32 off) {
    const u8 *val;
    memcpy(&val, base + off, sizeof(val));
    return val;
}
static inline Av1VcallRet0Fn av1_ml_read_vcall_ret0(const u8 *vt, u32 off) {
    Av1VcallRet0Fn fn;
    memcpy(&fn, vt + off, sizeof(fn));
    return fn;
}
static inline Av1VcallVoid1IntFn av1_ml_read_vcall_void1int(const u8 *vt, u32 off) {
    Av1VcallVoid1IntFn fn;
    memcpy(&fn, vt + off, sizeof(fn));
    return fn;
}
#endif

extern Av1GameLoop *av1_g_game_00421624;

extern void av1_ControllerInput_BeginFrame_002daf80(void *input);
extern void av1_ControllerInput_EndFrame_002dafe0(void *input);
extern void av1_ControllerInput_Shutdown_002daf18(void *input);
extern void av1_SoundDriver_Update_0034b330(void *sound);
extern void av1_SoundDriver_Shutdown_00349280(void *sound);

extern void av1_engine_shutdown_renderer_0028ae58(void);
extern void av1_mem_mgr_unhook_0022a6d8(void *mgr, void *hook);

extern void av1_tak_shutdown_audio_00287470(void);
extern void av1_tak_shutdown_hud_0010cd80(void *hud, s32 flag);
extern void av1_tak_shutdown_world_00287050(s32 flag);

/* 0x002d84e8 (12 bytes): GameApp::Quit() — sets quit flag at +0x00 to 1.
 * Byte-matched under ee-gcc 2.9-ee-991111-01 and ee-gcc 2.95.3-136!
 */
void av1_GameApp_Quit_002d84e8(u8 *app) {
    *app = 1U;
}

/* 0x002d7940 (112 bytes): GameApp::RunFrame() — 100% byte-matched under SN ProDG ee-gcc 2.95.3-136! */
void av1_GameApp_RunFrame_002d7940(Av1GameApp *self) {
    Av1GameLoop *game;
    const u8 *vptr;

    av1_ControllerInput_BeginFrame_002daf80(self->controller_f0);
    av1_SoundDriver_Update_0034b330(self->sound_driver_100);

    game = av1_g_game_00421624;
    vptr = game->vptr;
#if defined(__mips__)
    if ((*(const Av1VcallRet0Fn *)(vptr + 0x34))((u8 *)game + *(const s16 *)(vptr + 0x30)) == 0) {
#else
    if (av1_ml_read_vcall_ret0(vptr, 0x34)((u8 *)game + av1_ml_read_s16(vptr, 0x30)) == 0) {
#endif
        av1_GameApp_Quit_002d84e8(&self->quit);
    }

    av1_ControllerInput_EndFrame_002dafe0(self->controller_f0);
}

/* 0x002d7888 (180 bytes): GameApp::Terminate() — 100% byte-matched under SN ProDG ee-gcc 2.95.3-136! */
void av1_GameApp_Terminate_002d7888(Av1GameApp *self) {
    Av1GameLoop *game = av1_g_game_00421624;
    const u8 *vptr = game->vptr;
    u8 *obj;

#if defined(__mips__)
    (void)(*(const Av1VcallRet0Fn *)(vptr + 0x3c))((u8 *)game + *(const s16 *)(vptr + 0x38));
#else
    (void)av1_ml_read_vcall_ret0(vptr, 0x3c)((u8 *)game + av1_ml_read_s16(vptr, 0x38));
#endif
    av1_SoundDriver_Shutdown_00349280(self->sound_driver_100);
    av1_ControllerInput_Shutdown_002daf18(self->controller_f0);

    if (self->mem_hook_2d8 != NULL) {
        av1_mem_mgr_unhook_0022a6d8(self->mem_mgr_2d4, NULL);
        obj = (u8 *)self->mem_hook_2d8;
        if (obj != NULL) {
#if defined(__mips__)
            const u8 *vt = *(const u8 *const *)(obj + 4);
            (*(const Av1VcallVoid1IntFn *)(vt + 12))(obj + *(const s16 *)(vt + 8), 3);
#else
            const u8 *vt = av1_ml_read_u8ptr(obj, 4U);
            av1_ml_read_vcall_void1int(vt, 12U)(obj + av1_ml_read_s16(vt, 8U), 3);
#endif
        }
        self->mem_hook_2d8 = NULL;
    }

    obj = (u8 *)self->sub_378;
    if (obj != NULL) {
#if defined(__mips__)
        const u8 *vt = *(const u8 *const *)(obj + 8);
        (*(const Av1VcallVoid1IntFn *)(vt + 12))(obj + *(const s16 *)(vt + 8), 3);
#else
        const u8 *vt = av1_ml_read_u8ptr(obj, 8U);
        av1_ml_read_vcall_void1int(vt, 12U)(obj + av1_ml_read_s16(vt, 8U), 3);
#endif
        self->sub_378 = NULL;
    }

    av1_engine_shutdown_renderer_0028ae58();
}

/* 0x00121bb8 (60 bytes): TakGame::Terminate() — 100% byte-matched under SN ProDG ee-gcc 2.95.3-136! */
s32 av1_TakGame_Terminate_00121bb8(u8 *self) {
    av1_tak_shutdown_audio_00287470();
#if defined(__mips__)
    av1_tak_shutdown_hud_0010cd80(*(void **)(self + 0x51dc), 1);
#else
    av1_tak_shutdown_hud_0010cd80(av1_ml_read_ptr(self, 0x51dcU), 1);
#endif
    av1_tak_shutdown_world_00287050(1);
    return 1;
}
