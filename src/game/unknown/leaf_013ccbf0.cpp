/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7620.h"
#include "tlg_game_string01331840.h"

/* derived names: the class whose vtable is at 0x16d3628
 * (config/vtables.derived.base.txt, stored by FUN_00eb6840 FUN_00eb6be0
 * FUN_013ccbf0), a message of Object016a7620 for a sound marker: its first
 * name "SoundMarker." and the marker's name, its second the second name of
 * the message it answers, its third a number. Built by FUN_00eb6840 and
 * FUN_00eb6be0 (not written). The rest is not traced. */
class Object016d3628 : public Object016a7620 /* derived name */
{
  public:
    Object016d3628(const Object016a7620 &message, const char *marker, int number);
    virtual ~Object016d3628();
};

/* FUN_013ccbf0: the base built from the marker's name, the message's first
 * name and the empty name, then the number's text made the third name */
Object016d3628::Object016d3628(const Object016a7620 &message, const char *marker, int number)
    : Object016a7620(Name(String01331840("SoundMarker.%s", marker)), message.first(), Name())
{
    String01331840 text("%d", number);
    unknown14 = Name(text);
}
