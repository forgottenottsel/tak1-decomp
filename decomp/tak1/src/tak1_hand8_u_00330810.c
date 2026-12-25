#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_0041e8a9[]; /* ctype table */
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_00381740(const char *a, const char *b, u32 n);

#define CT_ALNUM 7
#define CT_SPACE 8
#define IS_CTYPE(c, mask) ((c)[av1_g_0041e8a9] & (mask))

typedef struct { s32 name; } XmlNode;

/* Read the closing tag "</name>" of an XML node. Returns the number of characters used, or -1 if the name is wrong or
   the text ends first. */
s32 func_00330810(const XmlNode *node, const u8 *text, u32 len) {
    const u8 *p = text;
    while ((u32)(p - text) < len) {
        if (IS_CTYPE(*p, CT_SPACE)) {
            p++;
        } else if (*p == '<' && p[1] == '/') {
            p += 2;
        } else if (IS_CTYPE(*p, CT_ALNUM)) {
            s32 n = av1_fn_00381438((const char *)PS2_PTR(node->name));
            if (av1_fn_00381740((const char *)PS2_PTR(node->name), (const char *)p, n) != 0) return -1;
            p += n;
        } else if (*p == '>') {
            p++;
            return p - text;
        }
    }
    return -1;
}
