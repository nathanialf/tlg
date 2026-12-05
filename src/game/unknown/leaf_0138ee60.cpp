/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: an element of Object016ceb20's inner arrays: a word not
 * traced and a name (8 bytes) */
struct Pair016ceb20 { /* derived name */
    u32 unknown0;
    Name name; /* +0x4 */
};

/* derived names: an element of Object016ceb20's array (0x28 bytes): a name,
 * an array of pairs and 8 bytes not traced */
struct Entry016ceb20 {                 /* derived name */
    Name name;                         /* +0x0 */
    Array05943280<Pair016ceb20> pairs; /* +0x8 */
    u8 unknown20[0x8];
};

/* derived names: the class whose vtable is at 0x16ceb20 (two slots, its
 * destructors; config/vtables.derived.base.txt), stored by its constructor
 * FUN_009c42e0 (not written): an array of entries. */
class Object016ceb20 /* derived name */
{
  public:
    virtual ~Object016ceb20();

  private:
    Array05943280<Entry016ceb20> entries; /* +0x8 */
};

/* FUN_0138ee60: each entry's pairs released and their block, then its
 * name, then the entries' block (FUN_0138f000, the deleting destructor,
 * holds the same body) */
// NONMATCHING: FUN_0138f000 (the D0 emitted here) calls this destructor and
// then operator delete; the base's D0 holds the body inline. Not claimed.
// Round 669D: the implicit-destructor form (round 660C) needs the vtable
// emitted here, by a constructor in this unit; the only one is inlined in
// FUN_009c42e0 (0x2bf72 bytes), so it waits for that unit.
Object016ceb20::~Object016ceb20() {}
