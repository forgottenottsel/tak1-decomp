#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Core Gameplay Subsystems:
 *   - ControllerInput (0x002daf18..0x002db040): DualShock 2 pad polling & teardown
 *   - GameLoop state machine (0x002d7488..0x002d7544): BeginState / EndState transitions
 *
 * Compiled with SN Systems ProDG ee-gcc 2.95.3-136 (-O2 -G0 -mno-split-addresses -fno-common).
 */

typedef struct Av1ControllerDevice {
    u8 pad0[0x70];
    const u8 *vptr;
} Av1ControllerDevice;

typedef struct Av1ControllerInput {
    u8 pad0[0x08];
    Av1ControllerDevice *pads[2];
} Av1ControllerInput;

typedef struct Av1LoopState {
    const u8 *vptr;
} Av1LoopState;

typedef struct Av1Loop {
    Av1LoopState *current_state;
    Av1LoopState *next_state;
    u32 field_08;
    u8 quit_requested;
    u8 pad0d[3];
    u8 pad10[0x98];
    const u8 *vptr;
} Av1Loop;

typedef void (*Av1Void0Fn)(void *self);
typedef s32 (*Av1Ret0Fn)(void *self);
typedef void (*Av1Void1IntFn)(void *self, s32 arg0);

extern void av1_scePadEnd_0036cfe0(void);

/* 0x002daf18 (100 bytes): ControllerInput::Shutdown() — deletes both DualShock 2 pads & ends pad driver. */
void av1_ControllerInput_Shutdown_002daf18(Av1ControllerInput *self) {
    Av1ControllerDevice **slot = self->pads;
    s32 i = 1;
    do {
        Av1ControllerDevice *dev = *slot;
        if (dev != NULL) {
            const u8 *vt = dev->vptr;
            (*(const Av1Void1IntFn *)(vt + 12))((u8 *)dev + *(const s16 *)(vt + 8), 3);
            *slot = NULL;
        }
        i -= 1;
        slot += 1;
    } while (i >= 0);
    av1_scePadEnd_0036cfe0();
}

/* 0x002daf80 (96 bytes): ControllerInput::BeginFrame() — polls both DualShock 2 pads via vtable +0x4c. */
void av1_ControllerInput_BeginFrame_002daf80(Av1ControllerInput *self) {
    Av1ControllerDevice **slot = self->pads;
    u32 i = 0U;
    do {
        Av1ControllerDevice *dev = *slot;
        i += 1U;
        slot += 1;
        if (dev != NULL) {
            const u8 *vt = dev->vptr;
            (*(const Av1Void0Fn *)(vt + 0x4c))((u8 *)dev + *(const s16 *)(vt + 0x48));
        }
    } while (i < 2U);
}

/* 0x002dafe0 (96 bytes): ControllerInput::EndFrame() — commits pad state via vtable +0x54. */
void av1_ControllerInput_EndFrame_002dafe0(Av1ControllerInput *self) {
    Av1ControllerDevice **slot = self->pads;
    u32 i = 0U;
    do {
        Av1ControllerDevice *dev = *slot;
        i += 1U;
        slot += 1;
        if (dev != NULL) {
            const u8 *vt = dev->vptr;
            (*(const Av1Void0Fn *)(vt + 0x54))((u8 *)dev + *(const s16 *)(vt + 0x50));
        }
    } while (i < 2U);
}

/* 0x002d74e0 (100 bytes): GameLoop::EndState() — exits active state and notifies GameLoop::OnStateEnd. */
void av1_GameLoop_EndState_002d74e0(Av1Loop *self) {
    Av1LoopState *st = self->current_state;
    if (st != NULL) {
        const u8 *st_vt = st->vptr;
        s32 res = (*(const Av1Ret0Fn *)(st_vt + 0x24))((u8 *)st + *(const s16 *)(st_vt + 0x20));
        const u8 *loop_vt;
        s32 code;
        self->current_state = NULL;
        code = (self->quit_requested == 0U) ? res : -1;
        loop_vt = self->vptr;
        (*(const Av1Void1IntFn *)(loop_vt + 0x44))((u8 *)self + *(const s16 *)(loop_vt + 0x40), code);
    }
}

/* 0x002d7488 (84 bytes): GameLoop::BeginState(state) — ends prior state and starts new state. */
s32 av1_GameLoop_BeginState_002d7488(Av1Loop *self, Av1LoopState *state) {
    av1_GameLoop_EndState_002d74e0(self);
    self->current_state = state;
    if (state != NULL) {
        const u8 *vt = state->vptr;
        return (*(const Av1Ret0Fn *)(vt + 0x14))((u8 *)state + *(const s16 *)(vt + 0x10));
    }
    return 1;
}
