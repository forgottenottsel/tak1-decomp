#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 pad_00[2];
    struct {
        u8 pressure;
        u8 down;
    } buttons[16]; /* 0x02 */
} Pad;

/* Spreads the two bytes of button bits over the buttons; a cleared bit means that the button is down. */
void func_002DA9E0(Pad *self, u8 left, u8 right) {
    left = (u8)~left;
    right = (u8)~right;
    self->buttons[0].down = (u8)((left >> 7) & 1);
    self->buttons[1].down = (u8)((left >> 6) & 1);
    self->buttons[2].down = (u8)((left >> 5) & 1);
    self->buttons[3].down = (u8)((left >> 4) & 1);
    self->buttons[12].down = (u8)((left >> 3) & 1);
    self->buttons[13].down = (u8)((left >> 0) & 1);
    self->buttons[14].down = (u8)((left >> 1) & 1);
    self->buttons[15].down = (u8)((left >> 2) & 1);
    self->buttons[4].down = (u8)((right >> 7) & 1);
    self->buttons[5].down = (u8)((right >> 6) & 1);
    self->buttons[6].down = (u8)((right >> 5) & 1);
    self->buttons[7].down = (u8)((right >> 4) & 1);
    self->buttons[9].down = (u8)((right >> 3) & 1);
    self->buttons[8].down = (u8)((right >> 2) & 1);
    self->buttons[11].down = (u8)((right >> 1) & 1);
    self->buttons[10].down = (u8)((right >> 0) & 1);
}
