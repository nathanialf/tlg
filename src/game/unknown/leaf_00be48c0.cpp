/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_object016c7fb0.h"

/* derived names: the class whose vtable is at 0x16b79f0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00be4000
 * and its complete destructor FUN_00be48c0), derived from Object016c7fb0: a
 * buffer at +0xd8. The destructor's body is empty; the buffer is reset,
 * then the base's destructor FUN_00be1980 runs as a tail call. FUN_00be4960,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
class Object016b79f0 : public Object016c7fb0 /* derived name */
{
  public:
    virtual ~Object016b79f0();

  private:
    Buffer00d650e0 bufferd8; /* +0xd8 */
};

Object016b79f0::~Object016b79f0() {}
