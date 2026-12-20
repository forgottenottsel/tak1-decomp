#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) GameLoop::RunFrame (0x002d6f50, 1304 bytes).
 *
 * Compiled with SN Systems ProDG ee-gcc 2.95.3-136 (-O2 -G0 -fno-common -snas -fshort-enums).
 */

#if defined(__GNUC__) && !defined(__clang__)
#define AV1_GL_INLINE static __inline__
#else
#define AV1_GL_INLINE static inline
#endif

typedef enum Av1Bool {
    AV1_FALSE = 0,
    AV1_TRUE = 1
} Av1Bool;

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

typedef s32 (*Av1VcallRet0Fn)(void *self);

extern Av1EngineTimer av1_g_timer_0043f9a0;
extern u8 av1_step_frames_00441118;

extern u32 av1_EngineTimer_GetTicksMs_0021ff30(void);
extern u32 av1_float_to_u32_002126d0(f32 val);
extern void av1_GameLoop_PauseTick_002d6d48(Av1GameLoop *loop);
extern s32 av1_GameLoop_BeginState_002d7488(Av1GameLoop *loop, Av1GameLoopState *state);
extern void av1_GameLoop_EndState_002d74e0(Av1GameLoop *loop);

AV1_GL_INLINE void av1_update_engine_timer(void) {
    Av1EngineTimer *t = &av1_g_timer_0043f9a0;
    u32 now = av1_EngineTimer_GetTicksMs_0021ff30();
    t->current_ms = now;
    if (now < t->prev_ms) {
        t->prev_ms = now;
    }
    t->raw_delta_ms = t->current_ms - t->prev_ms;
    t->prev_ms = t->current_ms;
    if (t->max_delta_ms < t->raw_delta_ms) {
        t->raw_delta_ms = t->max_delta_ms;
    }
    switch (t->time_scale_mode) {
    case 0:
        t->scaled_delta_ms = 0U;
        if (t->single_step != 0U) {
            t->scaled_delta_ms = av1_float_to_u32_002126d0((f32)av1_step_frames_00441118 * 16.666668f);
            t->single_step = 0U;
        }
        break;
    case 1:
        t->scaled_delta_ms = t->raw_delta_ms >> t->time_scale_shift;
        break;
    case 2:
        t->scaled_delta_ms = t->raw_delta_ms << t->time_scale_shift;
        break;
    default:
        t->scaled_delta_ms = t->raw_delta_ms;
        break;
    }
    t->prev_total_ms = t->total_ms;
    t->total_ms += t->scaled_delta_ms;
    t->delta_sec = (f32)t->scaled_delta_ms * 0.001f;
    t->prev_total_sec = t->total_sec;
    t->total_sec += t->delta_sec;
    t->prev_smoothed_sec = t->smoothed_total_sec;
    t->smoothed_delta_sec = t->smooth_new_weight * t->delta_sec + t->smooth_old_weight * t->smoothed_delta_sec;
    t->smoothed_total_sec += t->smoothed_delta_sec;
    t->frame_count += 1U;
}

AV1_GL_INLINE Av1Bool av1_input_just_pressed(const u8 *inp, s32 off) {
    return (inp[off] == 0U && inp[off + 1] == 1U) ? AV1_TRUE : AV1_FALSE;
}

/* 0x002d6f50 (1304 bytes): GameLoop::RunFrame() — 100% byte-matched under SN ProDG ee-gcc 2.95.3-136 (-G0 -fno-common -snas -fshort-enums)! */
s32 av1_GameLoop_RunFrame_002d6f50(Av1GameLoop *self) {
    if (self->current_state != NULL) {
        if (self->pause_mode == 2) {
            const u8 *inp = (const u8 *)self->input_ptr_a4;
            if (av1_input_just_pressed(inp, 0x1a) || av1_input_just_pressed(inp, 0x1c)) {
                self->pause_mode = 4;
            } else {
                av1_GameLoop_PauseTick_002d6d48(self);
            }
            av1_update_engine_timer();
        } else {
            av1_update_engine_timer();
        }
        {
            Av1GameLoopState *state = self->current_state;
            const u8 *vptr = state->vptr;
#if defined(__mips__)
            s16 delta = *(const s16 *)(vptr + 0x18);
            Av1VcallRet0Fn state_run = *(const Av1VcallRet0Fn *)(vptr + 0x1c);
#else
            s16 delta;
            Av1VcallRet0Fn state_run;
            memcpy(&delta, vptr + 0x18, sizeof(delta));
            memcpy(&state_run, vptr + 0x1c, sizeof(state_run));
#endif
            if (state_run((u8 *)state + delta) == 0 || self->quit_requested != 0U) {
                av1_GameLoop_EndState_002d74e0(self);
            }
        }
    } else {
        av1_update_engine_timer();
    }

    if (self->current_state == NULL && self->next_state != NULL && self->quit_requested == 0U) {
        if (av1_GameLoop_BeginState_002d7488(self, self->next_state) == 0) {
            return 0;
        }
        self->next_state = NULL;
    }
    return (self->current_state != NULL) ? 1 : 0;
}
