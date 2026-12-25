#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A string in the list of all copied strings. */
typedef struct {
    s32 text;     /* 0x00 */
    s32 next;     /* 0x04, StringNode */
    s32 previous; /* 0x08, StringNode */
} StringNode;

extern s32 av1_gp_0042b7f0; /* the end marker of the list, a StringNode */
extern s32 av1_fn_003310b8(s32 size);
extern s32 av1_fn_00380e38(s32 to, s32 value, s32 size);
extern s32 av1_fn_0038131c(s32 to, const u8 *from);
extern s32 av1_fn_00381438(const u8 *text);

/* Puts a node before another one. */
static __inline__ void insert_before(StringNode *node, s32 place) {
    node->next = place;
    node->previous = ((StringNode *)PS2_PTR(place))->previous;
    ((StringNode *)PS2_PTR(node->previous))->next = PS2_ADDR(node);
    ((StringNode *)PS2_PTR(place))->previous = PS2_ADDR(node);
}

/* Copies a string and keeps the copy in the list of all strings. */
s32 func_00331128(const u8 *text) {
    StringNode *node = (StringNode *)PS2_PTR(av1_fn_003310b8(sizeof(StringNode)));
    s32 size;

    insert_before(node, PS2_ADDR(&av1_gp_0042b7f0));
    size = av1_fn_00381438(text) + 1;
    node->text = av1_fn_003310b8(size);
    av1_fn_00380e38(node->text, 0, size);
    av1_fn_0038131c(node->text, text);
    return node->text;
}
