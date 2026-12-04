/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_slots0136efa0.h"

/* derived names: the class whose vtable is at 0x16ae140
 * (config/vtables.derived.base.txt, stored by its constructor FUN_007f46d0
 * and its destructor FUN_007f48c0), derived from Object016b9108. The
 * destructor (the key function; FUN_007f4cb0 the deleting one) has an empty
 * body: its members are released last first, then the base's. The fields
 * are traced where it tears them down. */
class Object016ae140 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ae140();

  private:
    Name name24; /* +0x24 */
    u8 unknown28[0x4];
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    Name name34; /* +0x34 */
    Name name38; /* +0x38 */
    u8 unknown3c[0x24];
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    Name name78;                        /* +0x78 */
    u8 unknown7c[0x4];
    Ref00503fb0<Object016b9108> held80; /* +0x80 */
    Object0134f620 objects88;           /* +0x88 */
    Slots0136efa0 slotsA0;              /* +0xa0 */
};

Object016ae140::~Object016ae140() {}
