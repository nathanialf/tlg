/* src/include/tlg_game_argumentreader00c8c290.h: the reader of one argument
 * of a script frame the game's argument readers take (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ARGUMENTREADER00C8C290_H
#define TLG_GAME_ARGUMENTREADER00C8C290_H

#include "tlg_types.h"
#include "tlg_hks.h"

struct Property00e78f90; /* tlg_game_property00e78f90.h */
class Object016b9108;    /* tlg_game_object016b9108.h */
struct ArgumentReader00c8c290;

/* derived name: reads the reader's argument as an object */
void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object);

/* derived names: a reader of one argument of the frame for the readers
 * below, its index the argument's offset from the first less the count of
 * arguments. For a property's value (FUN_013ca090 hands FUN_00c8bd40 its
 * reader) the pointer at +0x8 is the property stored to (its class name read
 * at +0x18: `mov rcx, [r13+8]; mov ecx, [rcx+0x18]`), null for a plain
 * argument */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), property(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    /* a reader made with its words at +0x14 and +0x18 (FUN_00a9a4b0: the
     * (2, 0) qword stored before the index is worked out, 0xa9a51f). Defined
     * in argumentreader00c8c290.cpp: a call in the caller's unit, inlined by
     * the link, which leaves the caller's reads of index and unknown14 as one
     * 8-byte load split in two (FUN_00367eb0, 0x367f79) */
    ArgumentReader00c8c290(lua_State *state_, int argument, int unknown14_, int unknown18_);

    /* derived name: the argument read as an object, for a reader made for the
     * one read: both reads of FUN_008f3510 (0x8f356d, 0x8f35e1) and of
     * FUN_008f3650, where the second read's failures leave by the first's
     * way out, the reader's own scope ending nowhere between them */
    void readObject(Object016b9108 **object)
    {
        FUN_00c8c290(this, object);
    }

    lua_State *state;                 /* +0x0 */
    const Property00e78f90 *property; /* +0x8 */
    int index;                        /* +0x10 */
    int unknown14;                    /* +0x14 */
    int unknown18;                    /* +0x18 */
};

/* the names of an enumeration's values (tlg_game_command003e4440.h) */
class ValueNames00c8c570; /* derived name */

/* derived name: reads the reader's argument as an int: a number truncated,
 * a boolean 1 or 0, or with value names a string's value */
void FUN_00c8c570(ArgumentReader00c8c290 *reader, int *value, ValueNames00c8c570 *names);

#endif
