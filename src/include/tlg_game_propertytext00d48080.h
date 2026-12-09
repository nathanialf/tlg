/* src/include/tlg_game_propertytext00d48080.h: what FUN_013a6f60 reads a
 * property's value from, made by FUN_00d48080 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PROPERTYTEXT00D48080_H
#define TLG_GAME_PROPERTYTEXT00D48080_H

#include "tlg_game_property00e78f90.h"

/* derived names: a text and the property it is for, with the operation on
 * an array property and its element the text's last words name (as
 * ArgumentReader00c8c290's two ints: FUN_013ab5f0's operations). 0x18
 * bytes. */
struct PropertyText00d48080 {         /* derived name */
    const char *text;                 /* +0x0 */
    const Property00e78f90 *property; /* +0x8 */
    int operation;                    /* +0x10 */
    int element;                      /* +0x14 */
};

void FUN_00d48080(PropertyText00d48080 *made, const char *text,
                  const Property00e78f90 *property); /* derived name */

/* derived name: an object's property set from the text; what it returns
 * starts as 0 (`xor eax, eax` at 0x13a6f8c, before the first test's way
 * out) and FUN_013ae630 hands it on (`mov ebx, eax` at 0x13ae7b2). Its
 * body is not written. */
int FUN_013a6f60(const Property00e78f90 *property, Object016b9108 *object,
                 PropertyText00d48080 *text, int mode); /* derived name */

#endif
