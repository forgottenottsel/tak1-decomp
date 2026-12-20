#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);
void *av1_s73as_ptr_read(const void *base, s32 off);
const void *av1_s73as_cptr_read(const void *base, s32 off);

#define AV1_S73AS_OFF(b, o) (((b) != NULL) ? ((u8 *)(b) + (o)) : NULL)

typedef struct {
    u64 lo;
    u64 hi;
} Av1S73AsU128;

static inline f32 av1_s73as_fmax_g0(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s73as_fmin_g0(f32 a, f32 b) { return (a < b) ? a : b; }
static inline f32 av1_s73as_fabs_g0(f32 a) { return (a < 0.0f) ? -a : a; }

static inline u8 av1_s73as_rd_u8_g0(const void *b, s32 o) {
    u8 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s16 av1_s73as_rd_s16_g0(const void *b, s32 o) {
    s16 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline s32 av1_s73as_rd_s32_g0(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u32 av1_s73as_rd_u32_g0(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline f32 av1_s73as_rd_f32_g0(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline Av1S73AsU128 av1_s73as_rd_u128_g0(const void *b, s32 o) {
    Av1S73AsU128 v;
    v.lo = 0ULL;
    v.hi = 0ULL;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_u8_g0(void *b, s32 o, u8 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_s32_g0(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_u32_g0(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
static inline void av1_s73as_wr_f32_g0(void *b, s32 o, f32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#else
typedef unsigned int Av1S73AsU128 __attribute__((mode(TI)));

static __inline__ f32 av1_s73as_fmax_g0(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s73as_fmin_g0(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s73as_fabs_g0(f32 a) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(a));
    return res;
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 Audio Unit (-G0):
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common -mno-check-zero-division -snas
 */

typedef struct Av1S73AsVec {
    void **arr;
    s32 cnt;
    s32 cap;
    u8 owns;
} Av1S73AsVec;

#if defined(__mips__)
static __inline__ void **av1_s73as_vec_at_g0(Av1S73AsVec *v, s32 idx) {
    if (idx < 0) {
        idx = v->cnt - 1;
    } else if (idx >= v->cnt) {
        return NULL;
    }
    return &v->arr[idx];
}
#endif

/* External data & functions */
extern const u8 av1_s73as_ro_00419f80[16];
extern const u8 av1_s73as_ro_0041a428[16];
extern const u8 av1_s73as_ro_0041a1e0[16];
extern const u8 av1_s73as_ro_00419ef0[16];
extern const u8 av1_s73as_ro_0041c6b0[16];
extern const u8 av1_s73as_ro_0041c6d8[16];
extern const u8 av1_s73as_ro_0041cd68[16];
extern const char av1_s73as_str_00419a20[];

extern void av1_s73as_00350d18(void *p);
extern void av1_s73as_00285628(Av1S73AsU128 a0, f32 f, s32 mode);
extern void *av1_s73as_00353ee0(void *a0, void *a1, void *a2);
extern void *av1_s73as_003538e8(void *p);
extern void av1_s73as_0035a5c0(void *p, f32 v);
s32 av1_s73as_0035a440(u8 *self);
extern void av1_s73as_0035a248(void *p, s32 mode);
extern void av1_s73as_0033f4a0(void *p, s32 flags);
extern void av1_s73as_00353780(void *p, void *a1);
extern void av1_s73as_00352f70(void *p);
extern void *av1_s73as_003534d0(void *p);
extern void *av1_s73as_00350020(void *p);
extern void av1_s73as_0038131c(char *dst, const char *src);
extern s32 av1_s73as_00381438(const char *s);
extern void av1_s73as_0034e768(void *p, void *a1, char *dst);
extern void av1_s73as_0023e978(void *p, s32 n);
extern void av1_s73as_0021d2b8(void *p);
extern void av1_s73as_00380e38(void *dst, s32 c, u32 n);
extern void av1_s73as_0034fa28(void *p, s32 mode);
extern s32 av1_s73as_00385298(const char *a, const char *b);
extern void *av1_s73as_00352408(void *s, void *a2);
extern void *av1_s73as_00352458(void *s, void *cur);
extern s32 av1_s73as_003526d8(void *s, void *a1, void *a2);
extern s32 av1_s73as_00358950(void *a0, s32 ch, s32 z);
extern void av1_s73as_003589d8(void *a0, s32 ch, s32 a2, s32 a3, s32 t0);
extern void av1_s73as_00357d80(s32 a0);
extern s32 av1_s73as_0035ef20(void *a0, void *sp);
extern s32 av1_s73as_0035d9e8(void *a0);
extern void av1_s73as_00363ce0(void *p);
extern void av1_s73as_00363c70(void *p, s32 z);
extern void av1_s73as_00363d78(void *p);
extern f32 av1_s73as_00349a50(void *p);
extern s32 av1_s73as_00212798(f32 f);
extern void av1_s73as_002174f0(const char *fmt, s32 a1, s32 a2);
extern void av1_s73as_0034e260(void *p, f32 v);
extern s32 av1_s73as_00353ed0(void *p);
extern void *av1_s73as_003538f0(void *p);
extern u32 av1_s73as_00384098(void);
extern s32 av1_s73as_003535e0(void *p);
extern void av1_s73as_00362bd0(void *p);

/* 0x003528d0 (36 B): float comparison if enabled */
s32 av1_s73as_003528d0(void *a0, void *a1, f32 a, s32 check, f32 b)
{
    (void)a0;
    (void)a1;
    if (check == 0 || b < a) {
        return 1;
    }
    return 0;
}

/* 0x00356060 (52 B): set vtables and reset object */
void av1_s73as_00356060(void *self)
{
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    av1_s73as_ptr32_write(self, 0x28, av1_s73as_ro_00419f80);
    av1_s73as_ptr32_write(self, 0x34, av1_s73as_ro_0041a428);
    av1_s73as_00350d18(self);
#else
    u8 *p = (u8 *)self;
    *(const void **)(p + 0x28) = av1_s73as_ro_00419f80;
    *(const void **)(p + 0x34) = av1_s73as_ro_0041a428;
    av1_s73as_00350d18(p);
#endif
}

/* 0x00349bb8 (60 B): vcall slot +0x80 on +0x17c subobject */
s32 av1_s73as_00349bb8(u8 *self)
{
#if !defined(__mips__)
    u8 *sub;
    const u8 *vt;
    if (self == NULL) {
        return 1;
    }
    sub = (u8 *)av1_s73as_ptr_read(self, 0x17c);
    if (sub != NULL) {
        vt = (const u8 *)av1_s73as_cptr_read(sub, 0x20);
        if (vt != NULL) {
            s16 off = av1_s73as_rd_s16_g0(vt, 0x80);
            s32 (*fn)(void *) = (s32 (*)(void *))(uintptr_t)av1_s73as_ptr_read(vt, 0x84);
            if (fn != NULL) {
                return fn(sub + off);
            }
        }
    }
    return 1;
#else
    s32 ret = 1;
    u8 *sub = *(u8 **)(self + 0x17c);
    if (sub != NULL) {
        const u8 *vt = *(const u8 **)(sub + 0x20);
        s16 off = *(const s16 *)(vt + 0x80);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x84);
        ret = fn(sub + off);
    }
    return ret;
#endif
}

/* 0x00364c70 (96 B): dispatch sound action */
void av1_s73as_00364c70(u8 *self)
{
#if !defined(__mips__)
    const u8 *vt;
    s32 res = 0;
    if (self == NULL) {
        return;
    }
    vt = (const u8 *)av1_s73as_cptr_read(self, 4);
    if (vt != NULL) {
        s16 off = av1_s73as_rd_s16_g0(vt, 0x28);
        s32 (*fn)(void *) = (s32 (*)(void *))(uintptr_t)av1_s73as_ptr_read(vt, 0x2c);
        if (fn != NULL) {
            res = fn(self + off);
        }
    }
    if (res != 0) {
        av1_s73as_00285628(av1_s73as_rd_u128_g0(self, 0x10), av1_s73as_rd_f32_g0(self, 0x20), 0);
    } else {
        av1_s73as_00285628(av1_s73as_rd_u128_g0(self, 0x10), av1_s73as_rd_f32_g0(self, 0x20), 2);
    }
#else
    const u8 *vt = *(const u8 **)(self + 4);
    s16 off = *(const s16 *)(vt + 0x28);
    s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x2c);
    if (fn(self + off) != 0) {
        av1_s73as_00285628(*(Av1S73AsU128 *)(self + 0x10), *(f32 *)(self + 0x20), 0);
    } else {
        av1_s73as_00285628(*(Av1S73AsU128 *)(self + 0x10), *(f32 *)(self + 0x20), 2);
    }
#endif
}

/* 0x00350760 (112 B): allocate and register sound source */
void *av1_s73as_00350760(u8 *self)
{
#if !defined(__mips__)
    void *dummy = NULL;
    u8 *sub;
    void *a2 = NULL;
    if (self == NULL) {
        return NULL;
    }
    sub = (u8 *)av1_s73as_ptr_read(self, 0x20);
    if (sub != NULL) {
        const u8 *vt = (const u8 *)av1_s73as_cptr_read(sub, 0x20);
        if (vt != NULL) {
            s16 off = av1_s73as_rd_s16_g0(vt, 0x98);
            void *(*fn)(void *, void *, void *) =
                (void *(*)(void *, void *, void *))(uintptr_t)av1_s73as_ptr_read(vt, 0x9c);
            if (fn != NULL) {
                a2 = fn(sub + off, self, &dummy);
            }
        }
    }
    if (a2 != NULL) {
        void *p = av1_s73as_00353ee0(av1_s73as_ptr_read(self, 0x24), self, a2);
        if (p != NULL) {
            return av1_s73as_003538e8(p);
        }
    }
    return NULL;
#else
    void *dummy;
    u8 *sub = *(u8 **)(self + 0x20);
    const u8 *vt = *(const u8 **)(sub + 0x20);
    s16 off = *(const s16 *)(vt + 0x98);
    void *(*fn)(void *, void *, void *) = *(void *(**)(void *, void *, void *))(vt + 0x9c);
    void *a2 = fn(sub + off, self, &dummy);
    if (a2 != NULL) {
        void *p = av1_s73as_00353ee0(*(void **)(self + 0x24), self, a2);
        if (p != NULL) {
            return av1_s73as_003538e8(p);
        }
    }
    return NULL;
#endif
}

/* 0x0034ecc8 (120 B): stop active stream in player */
void av1_s73as_0034ecc8(u8 *self)
{
#if !defined(__mips__)
    u8 *strm;
    if (self == NULL) {
        return;
    }
    strm = (u8 *)av1_s73as_ptr_read(self, 0x80);
    if (strm != NULL) {
        void (*cb)(void *) = (void (*)(void *))(uintptr_t)av1_s73as_ptr_read(self, 0x94);
        if (cb != NULL) {
            cb(av1_s73as_ptr_read(self, 0x98));
            av1_s73as_ptr32_write(self, 0x94, NULL);
        }
        av1_s73as_0035a5c0(av1_s73as_ptr_read(self, 0x80), 0.0f);
        av1_s73as_0035a440((u8 *)av1_s73as_ptr_read(self, 0x80));
        {
            void *p = av1_s73as_ptr_read(self, 0x80);
            if (p != NULL) {
                av1_s73as_0035a248(p, 3);
            }
        }
        av1_s73as_ptr32_write(self, 0x80, NULL);
    }
    av1_s73as_wr_s32_g0(self, 0x50, 2);
#else
    u8 *strm = *(u8 **)(self + 0x80);
    if (strm != NULL) {
        void (*cb)(void *) = *(void (**)(void *))(self + 0x94);
        if (cb != NULL) {
            cb(*(void **)(self + 0x98));
            *(void **)(self + 0x94) = NULL;
        }
        av1_s73as_0035a5c0(*(void **)(self + 0x80), 0.0f);
        av1_s73as_0035a440(*(u8 **)(self + 0x80));
        if (*(void **)(self + 0x80) != NULL) {
            av1_s73as_0035a248(*(void **)(self + 0x80), 3);
        }
        *(void **)(self + 0x80) = NULL;
    }
    *(s32 *)(self + 0x50) = 2;
#endif
}

/* 0x003481b8 (128 B): destroy 12 audio slots in reverse and free base */
void av1_s73as_003481b8(u8 *self, s32 flags)
{
#if !defined(__mips__)
    u8 *begin;
    u8 *cur;
    if (self == NULL) {
        return;
    }
    begin = self + 0x1b0;
    cur = self + 0x43b0;
    while (cur != begin) {
        const u8 *vt;
        cur -= 0x580;
        vt = (const u8 *)av1_s73as_cptr_read(cur, 0x1a0);
        if (vt != NULL) {
            s16 off = av1_s73as_rd_s16_g0(vt, 8);
            void (*fn)(void *, s32) = (void (*)(void *, s32))(uintptr_t)av1_s73as_ptr_read(vt, 0x0c);
            if (fn != NULL) {
                fn(cur + off, 0);
            }
        }
    }
    av1_s73as_0033f4a0(self, flags);
#else
    u8 *begin = self + 0x1b0;
    u8 *end = self + 0x43b0;
    if (begin != NULL && begin != end) {
        u8 *cur = end;
        do {
            const u8 *vt;
            s16 off;
            void (*fn)(void *, s32);
            cur -= 0x580;
            vt = *(const u8 **)(cur + 0x1a0);
            off = *(const s16 *)(vt + 8);
            fn = *(void (**)(void *, s32))(vt + 0x0c);
            fn(cur + off, 0);
        } while (cur != begin);
    }
    av1_s73as_0033f4a0(self, flags);
#endif
}

/* 0x00352cd8 (128 B): activate and schedule group event */
void av1_s73as_00352cd8(u8 *self, s32 arg1)
{
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    av1_s73as_00353780(self, (void *)(uintptr_t)arg1);
    if (av1_s73as_rd_s32_g0(self, 0x1c) == 1) {
        const u8 *vt;
        u8 *obj;
        av1_s73as_00352f70(self);
        vt = (const u8 *)av1_s73as_cptr_read(self, 0x50);
        if (vt != NULL) {
            s16 off = av1_s73as_rd_s16_g0(vt, 0x60);
            void (*fn)(void *) = (void (*)(void *))(uintptr_t)av1_s73as_ptr_read(vt, 0x64);
            if (fn != NULL) {
                fn(self + off);
            }
        }
        obj = (u8 *)av1_s73as_00350020(av1_s73as_003534d0(self));
        av1_s73as_wr_s32_g0(self, 0x20, (obj != NULL) ? (arg1 + av1_s73as_rd_s32_g0(obj, 0x1c)) : arg1);
    } else {
        av1_s73as_wr_s32_g0(self, 0x20, 0);
    }
#else
    av1_s73as_00353780(self, (void *)arg1);
    if (*(s32 *)(self + 0x1c) == 1) {
        const u8 *vt;
        s16 off;
        void (*fn)(void *);
        u8 *obj;
        av1_s73as_00352f70(self);
        vt = *(const u8 **)(self + 0x50);
        off = *(const s16 *)(vt + 0x60);
        fn = *(void (**)(void *))(vt + 0x64);
        fn(self + off);
        obj = (u8 *)av1_s73as_00350020(av1_s73as_003534d0(self));
        *(s32 *)(self + 0x20) = arg1 + *(s32 *)(obj + 0x1c);
    } else {
        *(s32 *)(self + 0x20) = 0;
    }
#endif
}

/* 0x0034dea0 (132 B): format path with prefix and dispatch */
s32 av1_s73as_0034dea0(u8 *self, void *a1)
{
#if !defined(__mips__)
    char buf[64];
    u8 *sub;
    if (self == NULL) {
        return 0;
    }
    if (av1_s73as_rd_u8_g0(self, 4) == 0U) {
        av1_s73as_0038131c(buf, (const char *)a1);
    } else {
        s32 len;
        av1_s73as_0038131c(buf, (const char *)(self + 5));
        len = av1_s73as_00381438(buf);
        av1_s73as_0034e768(self, a1, buf + len);
    }
    sub = (u8 *)av1_s73as_ptr_read(self, 0);
    if (sub != NULL) {
        const u8 *vt = (const u8 *)av1_s73as_cptr_read(sub, 0x20);
        if (vt != NULL) {
            s16 off = av1_s73as_rd_s16_g0(vt, 0x58);
            s32 (*fn)(void *, char *) = (s32 (*)(void *, char *))(uintptr_t)av1_s73as_ptr_read(vt, 0x5c);
            if (fn != NULL) {
                return fn(sub + off, buf);
            }
        }
    }
    return 0;
#else
    char buf[64];
    u8 *sub;
    const u8 *vt;
    s16 off;
    s32 (*fn)(void *, char *);
    if (self[4] == 0U) {
        av1_s73as_0038131c(buf, (const char *)a1);
    } else {
        av1_s73as_0038131c(buf, (const char *)(self + 5));
        av1_s73as_0034e768(self, a1, buf + av1_s73as_00381438(buf));
    }
    sub = *(u8 **)self;
    vt = *(const u8 **)(sub + 0x20);
    off = *(const s16 *)(vt + 0x58);
    fn = *(s32 (**)(void *, char *))(vt + 0x5c);
    return fn(sub + off, buf);
#endif
}

/* 0x00364420 (132 B): update header and stride-0x5c entries */
void av1_s73as_00364420(u8 *self, s32 arg1)
{
#if !defined(__mips__)
    u32 cnt;
    u32 i;
    u32 off = 0U;
    if (self == NULL) {
        return;
    }
    av1_s73as_0023e978(av1_s73as_ptr_read(self, 4), 6);
    cnt = av1_s73as_rd_u32_g0(self, 0x0c);
    for (i = 0U; i < cnt; i++) {
        u8 *arr = (u8 *)av1_s73as_ptr_read(self, 8);
        av1_s73as_0023e978(AV1_S73AS_OFF(arr, (s32)(off + 4U)), arg1);
        off += 0x5cU;
    }
#else
    u32 i = 0U;
    u32 off = 0U;
    av1_s73as_0023e978(*(void **)(self + 4), 6);
    if (*(u32 *)(self + 0x0c) != 0U) {
        do {
            av1_s73as_0023e978(*(u8 **)(self + 8) + off + 4, arg1);
            i++;
            off += 0x5cU;
        } while (i < *(u32 *)(self + 0x0c));
    }
#endif
}

/* 0x0034e1d8 (136 B): clear doubly-linked list at +0xa0 */
void av1_s73as_0034e1d8(u8 *self)
{
#if !defined(__mips__)
    u8 *lst;
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
    lst = self + 0xa0;
    while (av1_s73as_ptr_read(lst, 0) != NULL && steps < 4096U) {
        u8 *head = (u8 *)av1_s73as_ptr_read(lst, 0);
        u8 *tail = (u8 *)av1_s73as_ptr_read(lst, 4);
        if (tail == head) {
            av1_s73as_ptr32_write(lst, 0, av1_s73as_ptr_read(head, 0x70));
            av1_s73as_ptr32_write(lst, 4, av1_s73as_ptr_read(head, 0x6c));
        } else {
            u8 *nxt = (u8 *)av1_s73as_ptr_read(head, 0x70);
            av1_s73as_ptr32_write(lst, 0, nxt);
            av1_s73as_ptr32_write(nxt, 0x6c, av1_s73as_ptr_read(head, 0x6c));
        }
        if (av1_s73as_rd_u8_g0(lst, 8) != 0U) {
            av1_s73as_ptr32_write(head, 0x70, NULL);
            av1_s73as_0021d2b8(head);
        } else {
            av1_s73as_ptr32_write(head, 0x70, NULL);
            av1_s73as_ptr32_write(head, 0x6c, NULL);
        }
        av1_s73as_wr_s32_g0(lst, 0x0c, av1_s73as_rd_s32_g0(lst, 0x0c) - 1);
        steps++;
    }
#else
    u8 *lst = self + 0xa0;
    while (*(void **)lst != NULL) {
        u8 *head = *(u8 **)lst;
        if (head == *(u8 **)(lst + 4)) {
            *(void **)lst = *(void **)(head + 0x70);
            *(void **)(lst + 4) = *(void **)(head + 0x6c);
        } else {
            *(void **)lst = *(void **)(head + 0x70);
            *(void **)(*(u8 **)(head + 0x70) + 0x6c) = *(void **)(head + 0x6c);
        }
        if (lst[8] != 0U) {
            av1_s73as_0021d2b8(head);
        } else {
            *(void **)(head + 0x6c) = NULL;
            *(void **)(head + 0x70) = NULL;
        }
        *(s32 *)(lst + 0x0c) = *(s32 *)(lst + 0x0c) - 1;
    }
#endif
}

/* 0x0034d1d8 (156 B): mark vector items active and vcall +0x148 */
s32 av1_s73as_0034d1d8(u8 *self)
{
#if !defined(__mips__)
    u8 *vec;
    s32 cnt;
    s32 i;
    const u8 *vt;
    if (self == NULL) {
        return 1;
    }
    vec = (u8 *)av1_s73as_ptr_read(self, 0);
    if (vec != NULL) {
        cnt = av1_s73as_rd_s32_g0(vec, 4);
        for (i = 0; i < cnt; i++) {
            u8 *arr = (u8 *)av1_s73as_ptr_read(vec, 0);
            u8 *item = (arr != NULL) ? (u8 *)av1_s73as_ptr_read(arr, i * 4) : NULL;
            av1_s73as_wr_u8_g0(item, 4, 1U);
        }
    }
    vt = (const u8 *)av1_s73as_cptr_read(self, 0x20);
    if (vt != NULL) {
        s16 off = av1_s73as_rd_s16_g0(vt, 0x148);
        void (*fn)(void *) = (void (*)(void *))(uintptr_t)av1_s73as_ptr_read(vt, 0x14c);
        if (fn != NULL) {
            fn(self + off);
        }
    }
    return 1;
#else
    const u8 *vt;
    s16 off;
    void (*fn)(void *);
    if ((*(Av1S73AsVec **)self)->cnt > 0) {
        s32 i = 0;
        do {
            u8 *item = (u8 *)(*av1_s73as_vec_at_g0(*(Av1S73AsVec **)self, i));
            i++;
            item[4] = 1U;
        } while (i < (*(Av1S73AsVec **)self)->cnt);
    }
    vt = *(const u8 **)(self + 0x20);
    off = *(const s16 *)(vt + 0x148);
    fn = *(void (**)(void *))(vt + 0x14c);
    fn(self + off);
    return 1;
#endif
}

/* 0x0034fb78 (156 B): unlink node from +0x14 list */
void av1_s73as_0034fb78(u8 *self, u8 *node)
{
#if !defined(__mips__)
    u8 *lst;
    if (self == NULL || node == NULL) {
        return;
    }
    lst = self + 0x14;
    if (av1_s73as_ptr_read(self, 0x14) == node) {
        av1_s73as_ptr32_write(self, 0x14, av1_s73as_ptr_read(node, 0x28));
    } else {
        u8 *prev = (u8 *)av1_s73as_ptr_read(node, 0x24);
        av1_s73as_ptr32_write(prev, 0x28, av1_s73as_ptr_read(node, 0x28));
    }
    if (av1_s73as_ptr_read(lst, 4) == node) {
        av1_s73as_ptr32_write(lst, 4, av1_s73as_ptr_read(node, 0x24));
    } else {
        u8 *nxt = (u8 *)av1_s73as_ptr_read(node, 0x28);
        av1_s73as_ptr32_write(nxt, 0x24, av1_s73as_ptr_read(node, 0x24));
    }
    if (av1_s73as_rd_u8_g0(lst, 8) != 0U) {
        av1_s73as_ptr32_write(node, 0x28, NULL);
        av1_s73as_0034fa28(node, 3);
    } else {
        av1_s73as_ptr32_write(node, 0x28, NULL);
        av1_s73as_ptr32_write(node, 0x24, NULL);
    }
    av1_s73as_wr_s32_g0(lst, 0x0c, av1_s73as_rd_s32_g0(lst, 0x0c) - 1);
#else
    u8 *lst = self + 0x14;
    if (*(u8 **)(self + 0x14) == node) {
        *(void **)(self + 0x14) = *(void **)(node + 0x28);
    } else {
        *(void **)(*(u8 **)(node + 0x24) + 0x28) = *(void **)(node + 0x28);
    }
    if (*(u8 **)(lst + 4) == node) {
        *(void **)(lst + 4) = *(void **)(node + 0x24);
    } else {
        *(void **)(*(u8 **)(node + 0x28) + 0x24) = *(void **)(node + 0x24);
    }
    if (lst[8] != 0U) {
        if (node != NULL) {
            av1_s73as_0034fa28(node, 3);
        }
    } else {
        *(void **)(node + 0x28) = NULL;
        *(void **)(node + 0x24) = NULL;
    }
    *(s32 *)(lst + 0x0c) = *(s32 *)(lst + 0x0c) - 1;
#endif
}

/* 0x00351f50 (156 B): set channel param if changed */
void av1_s73as_00351f50(u8 *self, s32 ch, f32 val)
{
#if !defined(__mips__)
    u8 *sub;
    if (self == NULL) {
        return;
    }
    if (ch == av1_s73as_rd_s32_g0(self, 0xec) &&
        av1_s73as_fabs_g0(val - av1_s73as_rd_f32_g0(self, 0xf0)) < 1.0e-7f) {
        return;
    }
    sub = (u8 *)av1_s73as_ptr_read(self, 0x20);
    if (sub != NULL) {
        const u8 *vt = (const u8 *)av1_s73as_cptr_read(sub, 0x20);
        if (vt != NULL) {
            s16 off = av1_s73as_rd_s16_g0(vt, 0xf8);
            void (*fn)(void *, s32, f32) =
                (void (*)(void *, s32, f32))(uintptr_t)av1_s73as_ptr_read(vt, 0xfc);
            if (fn != NULL) {
                fn(sub + off, ch, val);
            }
        }
    }
    av1_s73as_wr_f32_g0(self, 0xf0, val);
    av1_s73as_wr_s32_g0(self, 0xec, ch);
#else
    u8 *sub;
    const u8 *vt;
    s16 off;
    void (*fn)(void *, s32, f32);
    if (ch == *(s32 *)(self + 0xec) &&
        av1_s73as_fabs_g0(val - *(f32 *)(self + 0xf0)) < 1.0e-7f) {
        return;
    }
    sub = *(u8 **)(self + 0x20);
    vt = *(const u8 **)(sub + 0x20);
    off = *(const s16 *)(vt + 0xf8);
    fn = *(void (**)(void *, s32, f32))(vt + 0xfc);
    fn(sub + off, ch, val);
    *(f32 *)(self + 0xf0) = val;
    *(s32 *)(self + 0xec) = ch;
#endif
}

/* 0x0034ef40 (160 B): search 0x4c-stride table by case-insensitive name */
void *av1_s73as_0034ef40(u8 *self, const char *name)
{
#if !defined(__mips__)
    s32 i;
    s32 cnt;
    u32 off = 0U;
    if (self == NULL || name == NULL) {
        return NULL;
    }
    cnt = av1_s73as_rd_s32_g0(self, 8);
    for (i = 0; i < cnt; i++) {
        u8 *base = (u8 *)av1_s73as_ptr_read(self, 4);
        u8 *entry = AV1_S73AS_OFF(base, (s32)off);
        if (entry != NULL && av1_s73as_00385298(name, (const char *)entry) == 0 &&
            av1_s73as_rd_s32_g0(entry, 0x44) >= 0) {
            av1_s73as_wr_u32_g0(entry, 0x40, av1_s73as_rd_u32_g0(self, 0));
            return entry;
        }
        off += 0x4cU;
    }
    return NULL;
#else
    s32 i = 0;
    s32 off;
    if (*(s32 *)(self + 8) > 0) {
        off = 0;
        do {
            if (av1_s73as_00385298(name, (const char *)(off + *(u8 **)(self + 4))) == 0) {
                u8 *entry = off + *(u8 **)(self + 4);
                if (*(s32 *)(entry + 0x44) >= 0) {
                    *(u32 *)(entry + 0x40) = *(u32 *)self;
                    return entry;
                }
            }
            i++;
            off += 0x4c;
        } while (i < *(s32 *)(self + 8));
    }
    return NULL;
#endif
}

/* 0x00352638 (160 B): find best voice node above floor a3 */
void *av1_s73as_00352638(void *self, void *unused, void *a2, void *a3)
{
    void *best;
    void *cur;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    (void)unused;
    best = av1_s73as_00352408(self, a2);
#if defined(__mips__)
    for (cur = av1_s73as_00352458(self, best); cur != NULL; cur = av1_s73as_00352458(self, cur)) {
        if (av1_s73as_003526d8(self, cur, best) != 0) {
            best = cur;
        }
    }
#else
    cur = av1_s73as_00352458(self, best);
    while (cur != NULL && steps < 4096U) {
        if (av1_s73as_003526d8(self, cur, best) != 0) {
            best = cur;
        }
        cur = av1_s73as_00352458(self, cur);
        steps++;
    }
#endif
    if (a3 == NULL || av1_s73as_003526d8(self, best, a3) != 0) {
        return best;
    }
    return NULL;
}

/* 0x0035a440 (160 B): stop channels on stream */
s32 av1_s73as_0035a440(u8 *self)
{
#if !defined(__mips__)
    if (self == NULL) {
        return 1;
    }
    if (av1_s73as_rd_u8_g0(self, 0x5e) == 0U) {
        s32 i;
        s32 cnt = av1_s73as_rd_s32_g0(self, 8);
        for (i = 0; i < cnt; i++) {
            s32 ch = av1_s73as_rd_s32_g0(self, 0x28 + i * 4);
            void *dev = av1_s73as_ptr_read(self, 0);
            av1_s73as_00358950(dev, ch, 0);
            av1_s73as_003589d8(dev, ch, 0, 0, 1);
        }
        av1_s73as_00357d80(1);
        av1_s73as_wr_u8_g0(self, 0x5e, 1U);
    }
    return 1;
#else
    s32 ret = 1;
    if (self[0x5e] == 0U) {
        if (*(s32 *)(self + 8) > 0) {
            s32 i = 0;
            u8 *p = self + 0x28;
            do {
                av1_s73as_00358950(*(void **)self, *(s32 *)p, 0);
                av1_s73as_003589d8(*(void **)self, *(s32 *)p, 0, 0, 1);
                i++;
                p += 4;
            } while (i < *(s32 *)(self + 8));
        }
        av1_s73as_00357d80(1);
        self[0x5e] = 1U;
    }
    return ret;
#endif
}

/* 0x0035a4e0 (160 B): check stream playback active */
s32 av1_s73as_0035a4e0(u8 *self)
{
#if !defined(__mips__)
    u8 buf[80];
    s32 r;
    s32 s1;
    s32 pos;
    if (self == NULL) {
        return 1;
    }
    if (av1_s73as_rd_u8_g0(self, 0x5d) == 0U) {
        return 1;
    }
    memset(buf, 0, sizeof(buf));
    av1_s73as_0035ef20(av1_s73as_ptr_read(self, 0x20), buf);
    av1_s73as_wr_u8_g0(self, 0x6c, (buf[0x12] != 0U) ? 1U : 0U);
    r = av1_s73as_0035d9e8(av1_s73as_ptr_read(self, 0x28));
    s1 = (buf[0x11] != 0U) ? 1 : 0;
    pos = av1_s73as_rd_s32_g0(buf, 0x34);
    av1_s73as_wr_s32_g0(self, 0x70, pos);
    if (av1_s73as_rd_u8_g0(self, 0x5c) != 0U) {
        return 1;
    }
    if (s1 != 0 || r != 0) {
        return 1;
    }
    return (pos < av1_s73as_rd_s32_g0(self, 0x18)) ? 1 : 0;
#else
    u8 buf[64];
    if (self[0x5d] != 0U) {
        u8 f1;
        s32 s1;
        s32 r;
        s32 pos;
        av1_s73as_0035ef20(*(void **)(self + 0x20), buf);
        self[0x6c] = (buf[0x12] != 0U);
        f1 = buf[0x11];
        s1 = (f1 != 0U);
        r = av1_s73as_0035d9e8(*(void **)(self + 0x28));
        pos = *(s32 *)(buf + 0x34);
        *(s32 *)(self + 0x70) = pos;
        if (self[0x5c] != 0U || s1 != 0 || r != 0 || pos < *(s32 *)(self + 0x18)) {
            return 1;
        }
        return 0;
    }
    return 1;
#endif
}

/* 0x00363090 (160 B): destructor clearing +0x18 chain */
void av1_s73as_00363090(u8 *self, s32 flags)
{
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) {
        return;
    }
    av1_s73as_ptr32_write(self, 0x14, av1_s73as_ro_0041cd68);
    while (av1_s73as_ptr_read(self, 0x18) != NULL && steps < 4096U) {
        u8 *cur = (u8 *)av1_s73as_ptr_read(self, 0x18);
        av1_s73as_00363ce0(cur);
        if (cur != NULL) {
            const u8 *vt = (const u8 *)av1_s73as_cptr_read(cur, 0x14);
            if (vt != NULL) {
                s16 off = av1_s73as_rd_s16_g0(vt, 8);
                void (*fn)(void *, s32) =
                    (void (*)(void *, s32))(uintptr_t)av1_s73as_ptr_read(vt, 0x0c);
                if (fn != NULL) {
                    fn(cur + off, 3);
                }
            }
        }
        steps++;
    }
    av1_s73as_00363c70(self, 0);
    if ((flags & 1) != 0) {
        av1_s73as_00363d78(self);
    }
#else
    *(const void **)(self + 0x14) = av1_s73as_ro_0041cd68;
    while (*(void **)(self + 0x18) != NULL) {
        u8 *cur = *(u8 **)(self + 0x18);
        av1_s73as_00363ce0(cur);
        if (cur != NULL) {
            const u8 *vt = *(const u8 **)(cur + 0x14);
            s16 off = *(const s16 *)(vt + 8);
            void (*fn)(void *, s32) = *(void (**)(void *, s32))(vt + 0x0c);
            fn(cur + off, 3);
        }
    }
    av1_s73as_00363c70(self, 0);
    if ((flags & 1) != 0) {
        av1_s73as_00363d78(self);
    }
#endif
}

/* 0x003499a8 (164 B): set master dialog volume */
void av1_s73as_003499a8(u8 *self, f32 vol)
{
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    if (vol != av1_s73as_00349a50(self)) {
        s32 a1 = av1_s73as_00212798(av1_s73as_00349a50(self));
        s32 a2 = av1_s73as_00212798(vol);
        av1_s73as_002174f0(av1_s73as_str_00419a20, a1, a2);
    }
    av1_s73as_0034e260(self + 0xc8, av1_s73as_fmin_g0(av1_s73as_fmax_g0(vol, 0.0f), 1.0f));
#else
    if (vol != av1_s73as_00349a50(self)) {
        s32 a1 = av1_s73as_00212798(av1_s73as_00349a50(self));
        s32 a2 = av1_s73as_00212798(vol);
        av1_s73as_002174f0(av1_s73as_str_00419a20, a1, a2);
    }
    av1_s73as_0034e260(self + 0xc8, av1_s73as_fmin_g0(av1_s73as_fmax_g0(vol, 0.0f), 1.0f));
#endif
}

/* 0x0034ae90 (168 B): sum counts across +0x184 vector */
s32 av1_s73as_0034ae90(u8 *self)
{
#if !defined(__mips__)
    u8 *vec;
    s32 sum = 0;
    s32 i;
    s32 cnt;
    if (self == NULL) {
        return 0;
    }
    vec = (u8 *)av1_s73as_ptr_read(self, 0x184);
    if (vec == NULL) {
        return 0;
    }
    cnt = av1_s73as_rd_s32_g0(vec, 4);
    for (i = 0; i < cnt; i++) {
        u8 *arr = (u8 *)av1_s73as_ptr_read(vec, 0);
        void *item = (arr != NULL) ? av1_s73as_ptr_read(arr, i * 4) : NULL;
        sum += av1_s73as_00353ed0(item);
    }
    return sum;
#else
    s32 i = 0;
    s32 sum = 0;
    if ((*(Av1S73AsVec **)(self + 0x184))->cnt > 0) {
        do {
            void *item = *av1_s73as_vec_at_g0(*(Av1S73AsVec **)(self + 0x184), i);
            i++;
            sum += av1_s73as_00353ed0(item);
        } while (i < (*(Av1S73AsVec **)(self + 0x184))->cnt);
    }
    return sum;
#endif
}

/* 0x00352c00 (152 B): choose random offset in half-length */
void *av1_s73as_00352c00(u8 *self)
{
#if !defined(__mips__)
    void *n;
    u32 cnt;
    u32 r;
    if (self == NULL) {
        return NULL;
    }
    n = av1_s73as_003538f0(self);
    if (n != NULL) {
        u8 *obj = (u8 *)av1_s73as_00350020(av1_s73as_003534d0(self));
        cnt = (obj != NULL) ? (av1_s73as_rd_u32_g0(obj, 0x1c) >> 1) : 0U;
        if (cnt < 2U) {
            cnt = 1U;
        }
        r = av1_s73as_00384098();
        av1_s73as_wr_u32_g0(self, 0x20, cnt + (r % cnt));
    }
    return n;
#else
    void *n = av1_s73as_003538f0(self);
    if (n != NULL) {
        u32 cnt = 1U;
        if ((*(u32 *)((u8 *)av1_s73as_00350020(av1_s73as_003534d0(self)) + 0x1c) >> 1) >= 2U) {
            cnt = *(u32 *)((u8 *)av1_s73as_00350020(av1_s73as_003534d0(self)) + 0x1c) >> 1;
        }
        *(u32 *)(self + 0x20) = cnt + (av1_s73as_00384098() % cnt);
    }
    return n;
#endif
}

/* 0x003534d8 (152 B): sound instance constructor */
void *av1_s73as_003534d8(u8 *self, void *a1, void *a2)
{
#if !defined(__mips__)
    s32 ok;
    u8 flag;
    if (self == NULL) {
        return NULL;
    }
    av1_s73as_wr_u32_g0(self, 0x1c, 0U);
    av1_s73as_wr_u32_g0(self, 0x08, 0U);
    av1_s73as_wr_u32_g0(self, 0x2c, 0U);
    av1_s73as_wr_u32_g0(self, 0x34, 0U);
    av1_s73as_wr_u32_g0(self, 0x3c, 0U);
    av1_s73as_wr_u8_g0(self, 0x40, 0U);
    av1_s73as_ptr32_write(self, 0x00, a1);
    av1_s73as_ptr32_write(self, 0x04, a2);
    av1_s73as_wr_f32_g0(self, 0x38, 1.0f);
    av1_s73as_wr_f32_g0(self, 0x28, 1.0f);
    av1_s73as_wr_f32_g0(self, 0x30, 1.0f);
    av1_s73as_ptr32_write(self, 0x50, av1_s73as_ro_0041a1e0);
    ok = av1_s73as_003535e0(self);
    flag = (ok == 0) ? 1U : 0U;
    av1_s73as_wr_u8_g0(self, 0x0c, flag);
    av1_s73as_wr_u8_g0(self, 0x0d, flag);
    av1_s73as_003535e0(self);
    av1_s73as_wr_u32_g0(self, 0x18, 0U);
    av1_s73as_wr_s32_g0(self, 0x10, 1000);
    av1_s73as_wr_u32_g0(self, 0x44, 0U);
    av1_s73as_wr_u32_g0(self, 0x20, 0U);
    av1_s73as_wr_u32_g0(self, 0x4c, 0U);
    av1_s73as_wr_u32_g0(self, 0x48, 0U);
    return self;
#else
    u8 flag;
    *(u32 *)(self + 0x1c) = 0U;
    *(u32 *)(self + 0x08) = 0U;
    *(u32 *)(self + 0x2c) = 0U;
    *(u32 *)(self + 0x34) = 0U;
    *(u32 *)(self + 0x3c) = 0U;
    self[0x40] = 0U;
    *(void **)(self + 0x00) = a1;
    *(void **)(self + 0x04) = a2;
    *(f32 *)(self + 0x38) = 1.0f;
    *(f32 *)(self + 0x28) = 1.0f;
    *(f32 *)(self + 0x30) = 1.0f;
    *(const void **)(self + 0x50) = av1_s73as_ro_0041a1e0;
    flag = (av1_s73as_003535e0(self) == 0);
    self[0x0c] = flag;
    self[0x0d] = flag;
    av1_s73as_003535e0(self);
    *(u32 *)(self + 0x18) = 0U;
    *(s32 *)(self + 0x10) = 1000;
    *(u32 *)(self + 0x44) = 0U;
    *(u32 *)(self + 0x20) = 0U;
    *(u32 *)(self + 0x4c) = 0U;
    *(u32 *)(self + 0x48) = 0U;
    return self;
#endif
}

/* 0x00362248 (152 B): listener/emitter constructor */
void *av1_s73as_00362248(u8 *self)
{
#if !defined(__mips__)
    u8 *p10;
    u8 *p24;
    if (self == NULL) {
        return NULL;
    }
    p10 = self + 0x10;
    p24 = self + 0x24;
    av1_s73as_ptr32_write(p10, 8, av1_s73as_ro_00419ef0);
    av1_s73as_wr_f32_g0(self, 0x10, 1.0f);
    av1_s73as_ptr32_write(p10, 8, av1_s73as_ro_0041c6b0);
    av1_s73as_wr_f32_g0(p10, 0x10, 1.0f);
    av1_s73as_wr_u32_g0(p10, 4, 0U);
    av1_s73as_ptr32_write(p24, 8, av1_s73as_ro_00419ef0);
    av1_s73as_wr_f32_g0(self, 0x24, 1.0f);
    av1_s73as_ptr32_write(p24, 8, av1_s73as_ro_0041c6d8);
    av1_s73as_wr_f32_g0(p24, 0x10, 1.0f);
    av1_s73as_wr_u32_g0(p24, 4, 0U);
    av1_s73as_wr_u32_g0(self, 0x00, 0U);
    av1_s73as_wr_u32_g0(self, 0x08, 0U);
    av1_s73as_wr_u32_g0(self, 0x04, 0U);
    av1_s73as_00362bd0(self + 0x38);
    av1_s73as_00362bd0(self + 0x70);
    av1_s73as_wr_u32_g0(self, 0xa8, 0U);
    av1_s73as_wr_u32_g0(self, 0x0c, 0U);
    return self;
#else
    u8 *p10 = self + 0x10;
    u8 *p24 = self + 0x24;
    *(const void **)(p10 + 8) = av1_s73as_ro_00419ef0;
    *(f32 *)(self + 0x10) = 1.0f;
    *(const void **)(p10 + 8) = av1_s73as_ro_0041c6b0;
    *(f32 *)(p10 + 0x10) = 1.0f;
    *(u32 *)(p10 + 4) = 0U;
    *(const void **)(p24 + 8) = av1_s73as_ro_00419ef0;
    *(f32 *)(self + 0x24) = 1.0f;
    *(const void **)(p24 + 8) = av1_s73as_ro_0041c6d8;
    *(f32 *)(p24 + 0x10) = 1.0f;
    *(u32 *)(p24 + 4) = 0U;
    *(u32 *)(self + 0x00) = 0U;
    *(u32 *)(self + 0x08) = 0U;
    *(u32 *)(self + 0x04) = 0U;
    *(u32 *)(self + 0x04) = 0U;
    av1_s73as_00362bd0(self + 0x38);
    av1_s73as_00362bd0(self + 0x70);
    *(u32 *)(self + 0xa8) = 0U;
    *(u32 *)(self + 0x0c) = 0U;
    return self;
#endif
}
