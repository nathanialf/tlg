/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ae290
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00806650
 * and its destructor FUN_0080a370), derived from Object016b9108. The
 * destructor (the key function; FUN_0080a940 the deleting one) has an empty
 * body: its members are released last first, then the base's. The fields
 * are traced where it tears them down. */
/* derived names: the classes of the references at +0x50, +0x80 and +0x98,
 * each one no other array holds: their arrays' destructors are in line
 * here (cookbook 6801) */
struct Element0080a370a : Object016b9108 {};

struct Element0080a370b : Object016b9108 {};

struct Element0080a370c : Object016b9108 {};

class Object016ae290 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ae290();

  private:
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    Name name34; /* +0x34 */
    Name name38; /* +0x38 */
    u8 unknown3c[0x14];
    Array05943280<Ref00503fb0<Element0080a370a>> objects50; /* +0x50 */
    Object0134f620 objects68;                               /* +0x68 */
    Array05943280<Ref00503fb0<Element0080a370b>> objects80; /* +0x80 */
    Array05943280<Ref00503fb0<Element0080a370c>> objects98; /* +0x98 */
    u8 unknownb0[0x1c];
    Name namecc; /* +0xcc */
    Name named0; /* +0xd0 */
    u8 unknownd4[0x4];
    Name named8; /* +0xd8 */
    u8 unknowndc[0x14];
    Name namef0; /* +0xf0 */
};

Object016ae290::~Object016ae290() {}
