/* src/include/tlg_game_object013cfb60.h: the object whose eight counted references at
 * +0x1d18 to +0x1d50 each have a getter and a setter (game region;
 * docs/TARGETS.md). Every name here is derived: the owner is named by the
 * first getter's file (leaf_013cfb60.cpp, which sees the references as
 * plain pointers to a counted record); the referenced objects' classes are
 * not traced beyond the count and slot 2. */
#ifndef TLG_GAME_OBJECT013CFB60_H
#define TLG_GAME_OBJECT013CFB60_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

struct Object013cfb60 { /* derived name */

    /* the eight setters and getters, members: the fading units hand them to
     * their update of a reference as pointers to members (`test dl, 1` and
     * the vtable read at 0xf53a8f, FUN_00f53a70). A setter takes the
     * reference by value: the update copies it for the call (`lock inc` at
     * 0xf53b1a) and drops the copy after it. The first four pairs are
     * defined here: their bodies are in the stretch of inline functions
     * (0x13cfaa0 to 0x13cfdd0), and the update is priced with a setter's
     * body in sight (the inliner takes a call through a constant pointer
     * to member as a call of the function; with the setters only declared
     * the update, 155 against the threshold of 225, goes into its callers,
     * which the base keeps as four calls at 0xf5092a). The last four pairs
     * are the same kind (0x13dd790 to 0x13df300) and are still defined out
     * of line (leaf_013dd790.cpp and on) until a unit that uses them is
     * written. */
    void FUN_013cfaa0(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1d18 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_013cfb60() /* derived name */
    {
        return &unknown1d18;
    }

    void FUN_013cfb70(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1d20 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_013cfc30() /* derived name */
    {
        return &unknown1d20;
    }

    void FUN_013cfc40(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1d28 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_013cfd00() /* derived name */
    {
        return &unknown1d28;
    }

    void FUN_013cfd10(AtomicRef0045c470<Object016b9108> value) /* derived name */
    {
        unknown1d30 = value;
    }

    AtomicRef0045c470<Object016b9108> *FUN_013cfdd0() /* derived name */
    {
        return &unknown1d30;
    }

    void FUN_013df0c0(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_013dd790();          /* derived name */
    void FUN_013df180(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_013dd7a0();          /* derived name */
    void FUN_013df240(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_013dd7b0();          /* derived name */
    void FUN_013df300(AtomicRef0045c470<Object016b9108> value); /* derived name */
    AtomicRef0045c470<Object016b9108> *FUN_013dd7c0();          /* derived name */

    u8 unknown0[0x1600];
    int unknown1600; /* +0x1600: the index of the model's listener in use (FUN_00f507f0) */
    u8 unknown1604[0x1740 - 0x1604];
    /* the two fields' names are the variable table's (func_005b2010.cpp: "hangEdge.influenceLf" 0x1740,
     * "hangEdge.influenceRt" 0x1778) */
    float influenceLf; /* +0x1740 */
    u8 unknown1744[0x34];
    float influenceRt; /* +0x1778 */
    u8 unknown177c[0x1d18 - 0x177c];
    AtomicRef0045c470<Object016b9108>
        unknown1d18; /* +0x1d18: set by FUN_013cfaa0, its address returned by FUN_013cfb60 */
    AtomicRef0045c470<Object016b9108>
        unknown1d20; /* +0x1d20: set by FUN_013cfb70, its address returned by FUN_013cfc30 */
    AtomicRef0045c470<Object016b9108>
        unknown1d28; /* +0x1d28: set by FUN_013cfc40, its address returned by FUN_013cfd00 */
    AtomicRef0045c470<Object016b9108>
        unknown1d30; /* +0x1d30: set by FUN_013cfd10, its address returned by FUN_013cfdd0 */
    AtomicRef0045c470<Object016b9108>
        unknown1d38; /* +0x1d38: set by FUN_013df0c0, its address returned by FUN_013dd790 */
    AtomicRef0045c470<Object016b9108>
        unknown1d40; /* +0x1d40: set by FUN_013df180, its address returned by FUN_013dd7a0 */
    AtomicRef0045c470<Object016b9108>
        unknown1d48; /* +0x1d48: set by FUN_013df240, its address returned by FUN_013dd7b0 */
    AtomicRef0045c470<Object016b9108>
        unknown1d50; /* +0x1d50: set by FUN_013df300, its address returned by FUN_013dd7c0 */
};

#endif
