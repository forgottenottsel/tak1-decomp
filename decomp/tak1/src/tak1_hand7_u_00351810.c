#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_003656b8(s32 list);
extern s32 av1_fn_00365dd8(s32 list, s32 index); /* item at index */
extern s32 av1_fn_00365dc8(s32 list);            /* item count */

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
/* Virtual calls on the menu widget; a slot holds { s16 this_delta; s16 index; s32 fn; }. */
#define VDELTA(obj, slot) (*(s16 *)PS2_PTR(S32AT(obj, 0x20) + (slot)))
#define VFN(obj, slot) S32AT(S32AT(obj, 0x20), (slot) + 4)
#define WIDGET(self) S32AT(self, 0x20)
#define ITEMS(self) S32AT(self, 0xd4)

static __inline__ void widget_call(s32 w, s32 slot) {
    PS2_CALLFN(void, (s32), VFN(w, slot))(w + VDELTA(w, slot));
}

static __inline__ void widget_add(s32 w, s32 text) {
    PS2_CALLFN(void, (s32, s32), VFN(w, 0xe8))(w + VDELTA(w, 0xe8), text);
}

/* Refills the widget: clears it, adds the title and one entry per list item, then finishes it. */
s32 func_00351810(s32 self) {
    s32 i;

    if (ITEMS(self) != 0) {
        av1_fn_003656b8(ITEMS(self));
    }
    widget_call(WIDGET(self), 0xe0);
    widget_add(WIDGET(self), S32AT(self, 0xe4));
    if (ITEMS(self) != 0) {
        for (i = 0; i < av1_fn_00365dc8(ITEMS(self)); i++) {
            s32 item = av1_fn_00365dd8(ITEMS(self), i);
            widget_add(WIDGET(self), S32AT(item, 0x64));
        }
    }
    widget_call(WIDGET(self), 0xf0);
    return 1;
}
