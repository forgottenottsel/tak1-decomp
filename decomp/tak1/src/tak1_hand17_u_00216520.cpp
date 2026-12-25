/* Derived from GCC cp/tinfo.cc (__throw_type_match_rtti) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 delta;
    s16 index;
    s32 function;
} Method;

/* A type_info object of the game; addresses are 32-bit game addresses. */
typedef struct {
    s32 name;
    s32 vtable;
} TypeInfo;

#define TYPE(p) ((const TypeInfo *)PS2_PTR(p))
#define METHODS(p) ((const Method *)PS2_PTR(TYPE(p)->vtable))
#define DCAST 2
typedef s32 (*DcastFn)(s32 self, s32 desired, s32 is_public, s32 objptr, s32 sub, s32 subptr);

/* Virtual call: the part of the object at `objptr`, of type `self`, that has type `desired`. */
static __inline__ s32 type_dcast(s32 self, s32 desired, s32 is_public, s32 objptr, s32 sub, s32 subptr) {
    const Method *dcast = &METHODS(self)[DCAST];

    return ((DcastFn)PS2_PTR(dcast->function))(self + dcast->delta, desired, is_public, objptr, sub, subptr);
}

enum Cv { CV_NONE = 0, CV_CONST = 1, CV_VOLATILE = 2 };

/* Type info of a pointer (what it points to) or of a const/volatile type (which adds `attr`). */
typedef struct {
    s32 name;
    s32 vtable;
    s32 type;
    Cv attr;
} DerivedTypeInfo;

#define DERIVED(p) ((const DerivedTypeInfo *)PS2_PTR(p))

extern "C" {
/* The functions that return each type's type_info. */
extern u8 av1_g_002162d8[]; /* class with bases */
extern u8 av1_g_002164b8[]; /* type_info itself */
extern u8 av1_g_002170b8[]; /* function */
extern u8 av1_g_00217198[]; /* const or volatile type */
extern u8 av1_g_00217208[]; /* pointer */
extern s32 av1_fn_00215e58(s32 a, s32 b); /* whether two types are the same */
extern s32 av1_fn_00216b00(s32 from, const void *to, s32 require_public, s32 address, const void *sub, s32 subptr);
extern s32 av1_fn_00216bb0(void); /* type_info of void */
}

/* dynamic_cast of a type_info to one of its derived classes; 0 when it is not one. */
static __inline__ s32 type_cast(s32 type, const u8 *to) {
    return av1_fn_00216b00(METHODS(type)->function, to, 1, type + METHODS(type)->delta, av1_g_002164b8, type);
}
static __inline__ s32 as_class(s32 type) {
    if (type == 0) return 0;
    return type_cast(type, av1_g_002162d8);
}
static __inline__ s32 as_pointer(s32 type) {
    if (type == 0) return 0;
    return type_cast(type, av1_g_00217208);
}
static __inline__ s32 as_qualified(s32 type) {
    if (type == 0) return 0;
    return type_cast(type, av1_g_00217198);
}

/* Whether a thrown object can be caught as `catch_type`: returns its address as that type, or 0. */
extern "C" s32 func_00216520(s32 catch_type, s32 throw_type, s32 objptr) {
    s32 new_objptr;
    s32 p;
    s32 fr;

    if (av1_fn_00215e58(catch_type, throw_type)) return objptr;

    new_objptr = 0;
    if ((p = as_class(throw_type)) != 0) {
        new_objptr = type_dcast(p, catch_type, 1, objptr, 0, 0);
    } else if ((fr = as_pointer(throw_type)) != 0) {
        s32 to = as_pointer(catch_type);
        s32 subfr;
        s32 subto;
        Cv cvfrom;
        Cv cvto;
        s32 at;
        s32 pfr;

        if (to == 0) goto fail;
        subfr = DERIVED(fr)->type;
        subto = DERIVED(to)->type;

        if ((at = as_qualified(subfr)) != 0) {
            cvfrom = DERIVED(at)->attr;
            subfr = DERIVED(at)->type;
        } else {
            cvfrom = CV_NONE;
        }
        if ((at = as_qualified(subto)) != 0) {
            cvto = DERIVED(at)->attr;
            subto = DERIVED(at)->type;
        } else {
            cvto = CV_NONE;
        }
        if ((cvfrom & CV_CONST) > (cvto & CV_CONST) || (cvfrom & CV_VOLATILE) > (cvto & CV_VOLATILE)) goto fail;

        if (av1_fn_00215e58(subto, subfr)) {
            new_objptr = objptr;
        } else if (av1_fn_00215e58(subto, av1_fn_00216bb0()) && (subfr == 0 || type_cast(subfr, av1_g_002170b8) == 0)) {
            new_objptr = objptr;
        } else if ((p = as_class(subfr)) != 0) {
            new_objptr = type_dcast(p, subto, 1, objptr, 0, 0);
        } else if ((pfr = as_pointer(subfr)) != 0) {
            /* A pointer to a pointer: compare level by level. */
            s32 pto = as_pointer(subto);
            bool constp;

            if (pto == 0) goto fail;
            constp = (cvto & CV_CONST) != 0;
            for (subto = DERIVED(pto)->type, subfr = DERIVED(pfr)->type;; subto = DERIVED(pto)->type, subfr = DERIVED(pfr)->type) {
                if ((at = as_qualified(subfr)) != 0) {
                    cvfrom = DERIVED(at)->attr;
                    subfr = DERIVED(at)->type;
                } else {
                    cvfrom = CV_NONE;
                }
                if ((at = as_qualified(subto)) != 0) {
                    cvto = DERIVED(at)->attr;
                    subto = DERIVED(at)->type;
                } else {
                    cvto = CV_NONE;
                }
                if ((cvfrom & CV_CONST) > (cvto & CV_CONST) || (cvfrom & CV_VOLATILE) > (cvto & CV_VOLATILE)) goto fail;
                if (!constp && ((cvfrom & CV_CONST) < (cvto & CV_CONST) || (cvfrom & CV_VOLATILE) < (cvto & CV_VOLATILE))) goto fail;

                if (av1_fn_00215e58(subto, subfr)) {
                    new_objptr = objptr;
                    break;
                }
                pto = as_pointer(subto);
                pfr = as_pointer(subfr);
                if (pto == 0 || pfr == 0) goto fail;
                if (!(cvto & CV_CONST)) constp = false;
            }
        }
    }
fail:
    return new_objptr;
}
