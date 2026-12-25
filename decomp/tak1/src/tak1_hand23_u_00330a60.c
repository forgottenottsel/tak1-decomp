#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003303b0(const u8 *text, u32 len);
extern s32 av1_fn_003307b8(const u8 *text, u32 len);
extern s32 av1_fn_00330ba8(s32 self, const u8 **pos, u32 len);
extern s32 av1_fn_00331230(const u8 *text, u32 len);
extern u8 av1_g_0041e8a9[];

typedef struct {
    u8 pad00[4];
    u8 flags;    /* 0x04: 1 has children, 2 has text */
    u8 pad05[3];
    s32 text;    /* 0x08 */
} Element;

/* Parses an element's body: skips spaces and "<?...", reads children and text, stops at "</". Returns the length read. */
s32 func_00330A60(Element *self, const u8 *start, u32 len) {
    const u8 *pos = start;

    while ((u32)(pos - start) < len) {
        if (av1_g_0041e8a9[*pos] & 8) {
            pos++;
        } else if (*pos == '<') {
            if (pos[1] == '/') {
                return pos - start;
            } else if (pos[1] == '?') {
                pos += av1_fn_003307b8(pos, len - (pos - start));
            } else {
                av1_fn_00330ba8(PS2_ADDR(self), &pos, len);
                self->flags |= 1;
            }
        } else {
            s32 n = av1_fn_003303b0(pos, len);
            self->text = av1_fn_00331230(pos, n);
            self->flags |= 2;
            pos += n;
        }
    }
    return 0;
}
