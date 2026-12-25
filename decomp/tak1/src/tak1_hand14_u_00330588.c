#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_0041e8a9[];
extern s32 av1_fn_003310b8(u32 size);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern u32 av1_fn_003304a8(const u8 *text, u32 len, void *name);
extern s32 av1_fn_00330530(const u8 *text, u32 len, void *value);

#define CT_SPACE 8
#define IS_SPACE(c) (av1_g_0041e8a9[c] & CT_SPACE)

/* One name="value" pair of an XML tag; next links the list. */
typedef struct {
    s32 name;
    s32 value;
    s32 next;
} XmlAttribute;

/* Skip leading blanks and read one attribute into a new record at *out (0 if the text holds only blanks). Returns the
   number of characters used. */
s32 func_00330588(s32 *out, const u8 *text, u32 len) {
    const u8 *p;
    for (p = text; (u32)(p - text) < len; p++) {
        if (!IS_SPACE(*p)) {
            *out = av1_fn_003310b8(sizeof(XmlAttribute));
            av1_fn_00380e38(PS2_PTR(*out), 0, sizeof(XmlAttribute));
            p += av1_fn_003304a8(p, len - (p - text), &((XmlAttribute *)PS2_PTR(*out))->name);
            p++;
            p += av1_fn_00330530(p, len - (p - text), &((XmlAttribute *)PS2_PTR(*out))->value);
            return p - text;
        }
    }
    *out = 0;
    return p - text;
}
