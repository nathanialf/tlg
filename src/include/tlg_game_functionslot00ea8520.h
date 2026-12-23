/* include/tlg_game_functionslot00ea8520.h: the slot by which the physics world's events call a plain function. */
#ifndef TLG_GAME_FUNCTIONSLOT00EA8520_H
#define TLG_GAME_FUNCTIONSLOT00EA8520_H

#include "tlg_lib_unknown.h"

struct Object00eadb10;
struct Argument00eadb10;

/* A slot of a two-argument signal that calls a plain function (derived
 * names; vtable 0x16d3520, 0x20 bytes). FUN_00ea8520 makes one on the world's
 * signal of each event type it follows (0xea9900, 0xea9972, 0xea99d4 and
 * 0xea9a32, the signals from hknpWorld::FUN_0004fbe0) for FUN_00eac8a0,
 * FUN_00eacf40, FUN_00ead4f0 and FUN_00eadb10, without an object. */
class FunctionSlot00ea8520 /* derived name */
    : public hkSlot2<Object00eadb10 *, const Argument00eadb10 *>
{
  public:
    typedef void (*Function)(Object00eadb10 *self, const Argument00eadb10 *argument);

    FunctionSlot00ea8520(Signal00093530 *signal, Function function)
        : hkSlot2<Object00eadb10 *, const Argument00eadb10 *>(signal, 0), function(function)
    {
    }

    /* Slot 2 (0x13cc850), the library's 0x47d60 for a plain function:
     * whether a function pointer of size bytes is the one held. */
    int FUN_00047d60(const void *otherFunction, int size) const; /* derived name */

    /* Slot 3 (0x13cc870). */
    void call(Object00eadb10 *self, const Argument00eadb10 *argument); /* derived name */

    Function function; /* +0x18; derived name */
};

#endif
