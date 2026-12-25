#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x1a0]; s32 vtable; u8 pad1a4[0x5c]; } Widget;
typedef struct {
    u8 pad0[0x41f0]; Widget title; Widget subtitle; u8 pad45f0[0x6d0]; Widget footer; Widget rows[6]; Widget values[8];
    u8 pad6ac0[4]; u8 visible;
} Screen;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)

extern void av1_fn_00340e98(void *text);
extern void av1_fn_00340f10(void *text);

/* Calls a method without arguments on one element of a widget array. */
#define CALL_ON(array, i, off) VCALL(void, (s32), &(array)[i], off)(SELF(&(array)[i], ENTRY(&(array)[i], off)))
#define SHOW 0x1a0
#define HIDE 0x1b0

/* Shows or hides all of the screen's texts. */
void func_00127578(Screen *self, s32 visible) {

    self->visible = visible;
    if (visible) {
        {
            s32 i;
            for (i = 0; i < 6; i++) CALL_ON(self->rows, i, SHOW);
        }
        {
            s32 i;
            for (i = 0; i < 8; i++) CALL_ON(self->values, i, SHOW);
        }
        av1_fn_00340e98(&self->title);
        av1_fn_00340e98(&self->subtitle);
        av1_fn_00340e98(&self->footer);
    } else {
        {
            s32 i;
            for (i = 0; i < 6; i++) CALL_ON(self->rows, i, HIDE);
        }
        {
            s32 i;
            for (i = 0; i < 8; i++) CALL_ON(self->values, i, HIDE);
        }
        av1_fn_00340f10(&self->title);
        av1_fn_00340f10(&self->subtitle);
        av1_fn_00340f10(&self->footer);
    }
}
