/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

/* derived name: a cell of 0x20 bytes of the grid below; only its first word
 * is traced */
struct Cell016be3a8 { /* derived name */
    void *unknown0;
    u8 unknown8[0x18];
};

/* derived names: the class whose vtable is at 0x16be3a8
 * (config/vtables.derived.base.txt; made by FUN_00e97eb0, 0xa8 bytes), over
 * Object00d6eeb0. Its destructors FUN_00e980d0 and FUN_00e98140 (slots 0 and
 * 1) clear the first word of each cell of the grid at +0x68, last cell first
 * (the two counts at +0x58 and +0x60 multiplied), then the array of
 * references at +0x90 goes and the base's destructor runs in line
 * (FUN_00d6e9b0, then FUN_00d30550). The other slots and fields are not
 * traced. */
class Object016be3a8 : public Object00d6eeb0 /* derived name */
{
  public:
    virtual ~Object016be3a8();

  private:
    u8 unknown8[0x50];
    unsigned unknown58; /* +0x58: a count of the grid */
    int unknown5c;
    unsigned unknown60;  /* +0x60: the grid's other count (1 from FUN_00e97eb0) */
    Cell016be3a8 *cells; /* +0x68 */
    u8 unknown70[0x20];
    Array05943280<Ref00503fb0<Object016b9108>> array90; /* +0x90 */
};

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

Object016be3a8::~Object016be3a8()
{
    Cell016be3a8 *all = cells;
    for (int i = unknown60 * unknown58 - 1; i >= 0; --i)
        all[i].unknown0 = 0;
}
