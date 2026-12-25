#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A field value: a number, or the PS2 address of a string. */
typedef union { f32 number; u32 text; } Value;
typedef struct { u8 pad0[0x14]; u32 count; } FieldInfo;
typedef struct {
    u8 pad0[0x1c]; s32 info; /* FieldInfo * */ u8 pad20[8]; s32 values; /* f32 * */ s32 types; /* u8 * */
    u8 pad30[0xc]; s32 record_size; s32 has_strings;
} Record;

static __inline__ f32 text_value(const void *text) {
    Value value;
    value.text = PS2_ADDR(text);
    return value.number;
}

extern void *av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void av1_fn_0038131c(void *dst, const char *src);
extern s32 av1_fn_00381438(const char *s);

/* Copies the strings stored after the record into fresh memory and points the string fields (type 5) at them. */
void func_002B9260(Record *self, u8 *data) {
    if (((FieldInfo *)PS2_PTR(self->info))->count != 0 && self->has_strings != 0) {
        const char *text = (const char *)(data + (self->record_size + 0x34));
        u32 i;

        for (i = 0; i < ((FieldInfo *)PS2_PTR(self->info))->count; i++) {
            if (((u8 *)PS2_PTR(self->types))[i] == 5) {
                s32 size = av1_fn_00381438(text) + 1;
                void *copy = av1_fn_0021ca78(size, 16, 0);

                av1_fn_0038131c(copy, text);
                text += size;
                ((f32 *)PS2_PTR(self->values))[i] = text_value(copy);
            }
        }
    }
}
