/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_004aa510: the entries' clear() (FUN_004aaa20) is a call in the base, which has two callers of it (this and the constructor FUN_004aa2e0, not written: the creation lock of D88); with one caller the build inlines it. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_entry004aaa20.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a9f90
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004aa2e0,
 * the factory FUN_002370b0 registers, which allocates 0x80 bytes, and by its
 * destructor FUN_004aa510), derived from Object016b9108. The destructor is
 * the key function (FUN_004aa8a0 the deleting one); the fields are traced
 * where it tears them down. */
/* derived name: the class of the references at +0x38, one no other array
 * holds: their array's destructor is in line here (cookbook 6801) */
struct Element004aa510 : Object016b9108 {};

class Object016a9f90 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016a9f90();

  private:
    u8 unknown24[0x10];
    Name name34;                                           /* +0x34 */
    Array05943280<Ref00503fb0<Element004aa510>> objects38; /* +0x38 */
    u8 unknown50[0x18];
    Array05943280<Entry004aaa20> entries68; /* +0x68 */
};

/* derived name: FUN_004aa510: the references emptied with no room kept
 * (clear(0), in line) and the entries emptied by their array's clear()
 * (FUN_004aaa20, a call); then the members, last first, and the base */
Object016a9f90::~Object016a9f90()
{
    objects38.clear(0);
    entries68.clear();
}
