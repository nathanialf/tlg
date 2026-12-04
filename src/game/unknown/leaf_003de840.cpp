/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 0xb0-byte records of the array at +0x88, made with
 * new[] (the count in a 16-byte cookie: the records are aligned to 16): a
 * counted reference at +0x98, released by the record's destructor, last
 * record first; the rest is not traced */
struct Record003de840 { /* derived name */
    Float4A unknown0[9];
    u8 unknown90[0x8];
    Ref00503fb0<Object016b9108> held98; /* +0x98 */
    u8 unknowna0[0x10];
};

/* derived name: the class of the references at +0x48, one no other array
 * holds: their array's destructor is in line here (cookbook 6801) */
struct Element003de840 : Object016b9108 {};

/* derived names: the class whose vtable is at 0x16a8eb8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_003dd060
 * and its destructor FUN_003de840), derived from Object016b9108. The
 * destructor is the key function: FUN_003de840 the complete one,
 * FUN_003deb00 the deleting one. Its fields are traced where the
 * destructor tears them down. */
class Object016a8eb8 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016a8eb8();

  private:
    u8 unknown24[0x24];
    Array05943280<Ref00503fb0<Element003de840>> objects48; /* +0x48 */
    u8 unknown60[0x8];
    Array05943280<u32> unknown68; /* +0x68 */
    u8 unknown80[0x8];
    Record003de840 *records; /* +0x88 */
};

/* derived name: the records destroyed and freed and their pointer cleared;
 * then the members, last first, and the base */
Object016a8eb8::~Object016a8eb8()
{
    if (records) {
        delete[] records;
        records = 0;
    }
}
