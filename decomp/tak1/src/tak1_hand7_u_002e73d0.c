#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_g_0042c698;
extern void av1_fn_002e7508(s32, s32, s32, s32, s32 *, s32, s32);
extern void av1_fn_002df488(s32, s32, s32);
extern void av1_fn_002df550(s32, s32);
extern void av1_fn_002e72b0(s32, s32, s32 *, s32, s32);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))

/* Walk a node and its siblings (+0x28), children (+0x24) first. The first visible node is linked into the draw order
   after *last, together with its ancestors up to `root` and its siblings. Returns 1 if one was found. */
s32 func_002E73D0(s32 ctx, s32 root, s32 node, s32 *last, s32 layer, s32 pending) {
    s32 item = S32AT(node, 0x1dc);
    if (!(S32AT(node, 0x10) & av1_g_0042c698)) {
        av1_fn_002e7508(ctx, root, S32AT(item, 0x1c), node, last, layer, pending);
        if (S32AT(item, 0x40) != layer) {
            av1_fn_002df488(item, layer, *last);
            S32AT(item, 0x40) = layer;
        } else if (S32AT(item, 0x10) != *last) {
            av1_fn_002df550(item, *last);
        }
        *last = item;
        if (S32AT(item, 0x28) != 0) av1_fn_002e72b0(ctx, S32AT(item, 0x28), last, layer, pending);
        return 1;
    }
    if (S32AT(item, 0x24) != 0 && func_002E73D0(ctx, root, S32AT(item, 0x24), last, layer, pending)) return 1;
    if (S32AT(item, 0x28) != 0) return func_002E73D0(ctx, root, S32AT(item, 0x28), last, layer, pending);
    return 0;
}
