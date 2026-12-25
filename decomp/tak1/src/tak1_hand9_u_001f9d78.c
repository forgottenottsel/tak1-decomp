#include "ps2_types.h"

typedef struct {
    u8 pad000[0x104];
    s32 state;    /* 0x104 */
    s8 active;    /* 0x108 */
    u8 resettable; /* 0x109 */
} Object;

/* Clears the active flag when the current state is one that allows it. */
void func_001F9D78(Object *self) {
    switch (self->state) {
    case 1:
    case 2:
    case 3:
    case 9:
    case 15:
    case 19:
        if (self->resettable) {
            self->active = 0;
        }
        break;
    }
}
