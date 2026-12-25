/* Derived from GCC cp/tinfo.cc (__class_type_info::dcast) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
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

extern s32 av1_fn_00215e58(s32 a, s32 b); /* whether two types are the same */

/* Virtual call: the part of the object at `objptr`, of type `self`, that has type `desired`. */
static __inline__ s32 type_dcast(s32 self, s32 desired, s32 is_public, s32 objptr, s32 sub, s32 subptr) {
    const Method *dcast = &METHODS(self)[DCAST];

    return PS2_CALLFN(s32, (s32, s32, s32, s32, s32, s32), dcast->function)(self + dcast->delta, desired, is_public, objptr, sub, subptr);
}

#define ACCESS_PUBLIC 1

typedef struct {
    s32 base;
    u32 offset : 29;
    u32 is_virtual : 1;
    u32 access : 2;
} BaseInfo;

typedef struct {
    s32 name;
    s32 vtable;
    s32 base_list;
    u32 n_bases;
} ClassTypeInfo;

#define BASES(type) ((const BaseInfo *)PS2_PTR((type)->base_list))

/* Looks through the bases of a class for the one part of type `desired`; 0 if there is none or more than one. */
s32 func_00215FC8(s32 self, s32 desired, s32 is_public, s32 objptr, s32 sub, s32 subptr) {
    const ClassTypeInfo *type = (const ClassTypeInfo *)PS2_PTR(self);
    s32 match_found;
    u32 i;

    if (av1_fn_00215e58(self, desired)) return objptr;

    match_found = 0;
    for (i = 0; i < type->n_bases; i++) {
        s32 p;

        if (is_public && BASES(type)[i].access != ACCESS_PUBLIC) continue;

        p = objptr + BASES(type)[i].offset;
        if (BASES(type)[i].is_virtual) p = *(const s32 *)PS2_PTR(p);
        p = type_dcast(BASES(type)[i].base, desired, is_public, p, sub, subptr);
        if (p != 0) {
            if (match_found == 0) {
                match_found = p;
            } else if (match_found != p) {
                /* Two candidates: take the one that holds the part we are casting from. */
                if (sub != 0) {
                    s32 os = type_dcast(desired, sub, 1, match_found, 0, 0);
                    s32 ns = type_dcast(desired, sub, 1, p, 0, 0);

                    if (os == ns) {
                        return 0;
                    } else if (os == subptr) {
                        continue;
                    } else if (ns == subptr) {
                        match_found = p;
                        continue;
                    }
                }
                return 0;
            }
        }
    }
    return match_found;
}
