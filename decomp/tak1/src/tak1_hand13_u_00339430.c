#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The settings screen's entries that can be shown as numbers, one per type: where the value is, and its entry id. */
typedef struct {
    u8 pad000[0x494];
    s32 byte;           /* 0x494: u8 * */
    s32 byte_id;
    s32 signed_byte;    /* 0x49c: s8 * */
    s32 signed_byte_id;
    s32 half;           /* 0x4a4: u16 * */
    s32 half_id;
    s32 signed_half;    /* 0x4ac: s16 * */
    s32 signed_half_id;
    s32 number;         /* 0x4b4: u32 * */
    s32 number_id;
    s32 signed_number;  /* 0x4bc: s32 * */
    s32 signed_number_id;
    s32 real;           /* 0x4c4: f32 * */
    s32 real_id;
} Values;

extern const char *av1_fn_00343040(const char *format, ...);
extern const char *av1_fn_00337018(void *self, s32 id);
/* "%d" and "%f" */
extern const char av1_g_0042b8f8[];
extern const char av1_g_0042b900[];

/* The text to show for an entry: its number if it has one, else what the base screen says. */
const char *func_00339430(Values *self, s32 id) {
    if (self->byte_id == id && self->byte != 0) return av1_fn_00343040(av1_g_0042b8f8, *(const u8 *)PS2_PTR(self->byte));
    if (self->signed_byte_id == id && self->signed_byte != 0) return av1_fn_00343040(av1_g_0042b8f8, *(const s8 *)PS2_PTR(self->signed_byte));
    if (self->half_id == id && self->half != 0) return av1_fn_00343040(av1_g_0042b8f8, *(const u16 *)PS2_PTR(self->half));
    if (self->signed_half_id == id && self->signed_half != 0) return av1_fn_00343040(av1_g_0042b8f8, *(const s16 *)PS2_PTR(self->signed_half));
    if (self->number_id == id && self->number != 0) return av1_fn_00343040(av1_g_0042b8f8, *(const u32 *)PS2_PTR(self->number));
    if (self->signed_number_id == id && self->signed_number != 0) return av1_fn_00343040(av1_g_0042b8f8, *(const s32 *)PS2_PTR(self->signed_number));
    if (self->real_id == id && self->real != 0) return av1_fn_00343040(av1_g_0042b900, (f64)*(const f32 *)PS2_PTR(self->real));
    return av1_fn_00337018(self, id);
}
