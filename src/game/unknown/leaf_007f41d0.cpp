/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_slots0136efa0.h"

/* derived names: the class whose vtable is at 0x16ae108
 * (config/vtables.derived.base.txt, stored by its constructor FUN_007f4020
 * and its destructor FUN_007f41d0), derived from Object016b9108. The
 * destructor (the key function; FUN_007f46b0 the deleting one) has an empty
 * body: its members are released last first, then the base's. The fields
 * are traced where it tears them down. */
class Object016ae108 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ae108();

  private:
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    Name name34; /* +0x34 */
    Name name38; /* +0x38 */
    u8 unknown3c[0x4];
    Ref00503fb0<Object016b9108> held40; /* +0x40 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    u8 unknown70[0x8];
    Object0134f620 objects78; /* +0x78 */
    Slots0136efa0 slots90;    /* +0x90 */
};

Object016ae108::~Object016ae108() {}
