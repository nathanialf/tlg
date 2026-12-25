/* src/include/tlg_game_object016d3628.h: the message a sound marker is
 * posted as (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D3628_H
#define TLG_GAME_OBJECT016D3628_H

#include "tlg_game_name.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_string01331840.h"

/* derived names: the class whose vtable is at 0x16d3628
 * (config/vtables.derived.base.txt, stored by FUN_00eb6840 FUN_00eb6be0
 * FUN_013ccbf0), a message of Object016a7620 for a sound marker: its first
 * name "SoundMarker." and the marker's name, its second the first name of
 * the message it answers, its third a number's text or empty. No field of
 * its own: 24 bytes (0xeb68b2). The destructor is implicit: FUN_00eb6840
 * drops the names in line behind the base's vptr alone (0xeb695e to
 * 0xeb6a0a) */
class Object016d3628 : public Object016a7620 /* derived name */
{
  public:
    /* in line in FUN_00eb6840 (0xeb6a28 to 0xeb6ac2). The object is the
     * emitter the marker belongs to (FUN_00eb6be0 hands it over, `mov rsi,
     * r12` at 0xeb6e86), its name the message's second: typed as the root
     * class, only +0xc being read (inferred) */
    Object016d3628(const Object016b9108 &object, const char *marker)
        : Object016a7620(Name(String01331840("SoundMarker.%s", marker)), object.name, Name())
    {
    }

    /* FUN_013ccbf0: the number's text made the third name. Defined in the
     * class: 0x13ccbf0 lies in the stretch of inline functions (from
     * 0x1340000) and two functions call it, FUN_00eb6840 (0xeb68a6) and
     * FUN_00eb6be0 (0xeb6e89) */
    Object016d3628(const Object016b9108 &object, const char *marker, int number)
        : Object016a7620(Name(String01331840("SoundMarker.%s", marker)), object.name, Name())
    {
        String01331840 text("%d", number);
        unknown14 = Name(text);
    }
};

#endif
