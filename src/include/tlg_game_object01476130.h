/* src/include/tlg_game_object01476130.h: the object whose eight counted references at
 * +0x1788 to +0x17c0 each have a getter and a setter (game region;
 * docs/TARGETS.md). Every name here is derived: the owner is named by the
 * first getter's file (leaf_01476130.cpp, which sees the references as
 * plain pointers to a counted record); the referenced objects' classes are
 * not traced beyond the count and slot 2. */
#ifndef TLG_GAME_OBJECT01476130_H
#define TLG_GAME_OBJECT01476130_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

struct Object01476130 { /* derived name */

    /* the eight setters and getters, members, as Object013cfb60's are
     * (tlg_game_object013cfb60.h): the fading units hand them to their
     * update of a reference as pointers to members (FUN_01214c00), a setter
     * taking the reference by value. The first four pairs are defined
     * here (their bodies are in the stretch of inline functions, 0x1476070
     * to 0x14763a0); the last four (0x147ac40 to 0x147b110) are still
     * defined out of line in their leaves. */
    void FUN_01476070(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1788 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_01476130() /* derived name */
    {
        return &unknown1788;
    }

    void FUN_01476140(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1790 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_01476200() /* derived name */
    {
        return &unknown1790;
    }

    void FUN_01476210(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1798 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_014762d0() /* derived name */
    {
        return &unknown1798;
    }

    void FUN_014762e0(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown17a0 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_014763a0() /* derived name */
    {
        return &unknown17a0;
    }

    void FUN_0147aed0(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_0147ac40();          /* derived name */
    void FUN_0147af90(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_0147ac50();          /* derived name */
    void FUN_0147b050(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_0147ac60();          /* derived name */
    void FUN_0147b110(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_0147ac70();          /* derived name */

    u8 unknown0[0x15e0];
    int unknown15e0; /* +0x15e0: the index of the model's listener in use (FUN_01212450) */
    u8 unknown15e4[0x1788 - 0x15e4];
    AtomicRef0045c470<Object016b9108>
        unknown1788; /* +0x1788: set by FUN_01476070, its address returned by FUN_01476130 */
    AtomicRef0045c470<Object016b9108>
        unknown1790; /* +0x1790: set by FUN_01476140, its address returned by FUN_01476200 */
    AtomicRef0045c470<Object016b9108>
        unknown1798; /* +0x1798: set by FUN_01476210, its address returned by FUN_014762d0 */
    AtomicRef0045c470<Object016b9108>
        unknown17a0; /* +0x17a0: set by FUN_014762e0, its address returned by FUN_014763a0 */
    AtomicRef0045c470<Object016b9108>
        unknown17a8; /* +0x17a8: set by FUN_0147aed0, its address returned by FUN_0147ac40 */
    AtomicRef0045c470<Object016b9108>
        unknown17b0; /* +0x17b0: set by FUN_0147af90, its address returned by FUN_0147ac50 */
    AtomicRef0045c470<Object016b9108>
        unknown17b8; /* +0x17b8: set by FUN_0147b050, its address returned by FUN_0147ac60 */
    AtomicRef0045c470<Object016b9108>
        unknown17c0; /* +0x17c0: set by FUN_0147b110, its address returned by FUN_0147ac70 */
};

#endif
