/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16cdeb0
 * (config/vtables.derived.base.txt, stored by FUN_013835a0), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. Its fields are traced only where the destructor tears them down:
 * a counted reference at +0x58, five counted references another thread may
 * replace, 0x10 bytes apart from +0x68 (emptied by compare-and-swap first,
 * `lock cmpxchg qword [rdx], rcx` with rcx 0), and a Name at +0x11c. The
 * rest is not traced. */
class Object016cdeb0 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016cdeb0();

  private:
    u8 unknown24[0x34];
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    u8 unknown60[0x8];
    AtomicRef0045c470<Object016b9108> held68; /* +0x68 */
    u8 unknown70[0x8];
    AtomicRef0045c470<Object016b9108> held78; /* +0x78 */
    u8 unknown80[0x8];
    AtomicRef0045c470<Object016b9108> held88; /* +0x88 */
    u8 unknown90[0x8];
    AtomicRef0045c470<Object016b9108> held98; /* +0x98 */
    u8 unknowna0[0x8];
    AtomicRef0045c470<Object016b9108> helda8; /* +0xa8 */
    u8 unknownb0[0x6c];
    Name name11c; /* +0x11c */
};

/* derived name: FUN_013835a0, the base-object destructor (D2): the five
 * references emptied, the first first, then the members released, the last
 * first, and the root's destructor in line. FUN_01383c80, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cdeb0::~Object016cdeb0()
{
    held68.clear();
    held78.clear();
    held88.clear();
    held98.clear();
    helda8.clear();
}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01383590(Object016cdeb0 *self) /* derived name */
{
    self->Object016cdeb0::~Object016cdeb0();
}
