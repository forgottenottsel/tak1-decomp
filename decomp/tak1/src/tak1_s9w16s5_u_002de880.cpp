#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void * av1_s9w16s5_fn_0021d208(s32 a0);

struct Arr_002de880 {
    void *data;
    s32 f4;
    s32 f8;
    s32 fC;
    s8 f10;
    s8 f11;
    void init(s32 cap) {
        data = av1_s9w16s5_fn_0021d208(cap * 4);
        fC = cap;
        f8 = cap;
        f11 = 0;
        f4 = 0;
        f10 = 0;
    }
};

struct Outer_002de880 {
    s32 a;
    s32 b;
    s32 c;
    Arr_002de880 arr;
    void init() {
        arr.init(8);
        a = 0;
        b = 0;
        c = 0;
    }
};

u8 * av1_s9w16s5_002de880(u8 *arg0) {
    ((Outer_002de880 *)arg0)->init();
    return arg0;
}

#ifdef __cplusplus
}
#endif
