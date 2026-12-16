/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rigidbodyext.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x13671a0, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtables at 0x16be190 (stored by
 * FUN_00e8ed90); 0x16cb7d0 (stored by 0x13671a0); 0x16d1930 (stored by
 * FUN_00ccafe0); 0x16d1cf8 (stored by FUN_00cd7490), slot 1 (0x13cbb20) the
 * deleting destructor calling 0x13671a0 before operator delete. One body for
 * the 4 vtables. The class form: Object013cbb10 derives from VolumeExt,
 * whose destructor is the one at 0x13671a0 (its row named for it, D15), and
 * its own destructor is defined empty out of line. */
class Object013cbb10 : public VolumeExt /* derived name */
{
  public:
    virtual ~Object013cbb10();
};

Object013cbb10::~Object013cbb10() {}

/* the destructors of the classes whose vtables hold the body above: each
 * empty and out of line (the key function), so the module defines the three
 * vtables and their creators store the address point with one `lea`
 * (0xcd75bf, 0xe8ef0a, 0xccb10f) */
OverlapSensorExt::~OverlapSensorExt() {}

CharacterBodyExt::~CharacterBodyExt() {}

CharacterProxyExt::~CharacterProxyExt() {}
