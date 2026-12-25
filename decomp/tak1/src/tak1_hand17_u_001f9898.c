#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x104]; s32 action; u8 is_running; } Player;

/* Starts one of the numbered actions, or stops with number 20; false when there is no such action. */
s32 func_001F9898(Player *self, s32 action) {
    switch (action) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        self->action = action;
        self->is_running = 1;
        return 1;
    case 20:
        self->action = 0;
        self->is_running = 0;
        return 1;
    default:
        return 0;
    }
}
