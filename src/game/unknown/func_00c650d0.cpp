/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016b9108.h"

/* derived names: FUN_00c650d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then makes the spin lock at 0x593a040
 * (taken by `lock cmpxchg` at 0xb99891) free (its constructor's store of 0,
 * last). */

Lock059458a4 D_593a040; /* derived name */

class Object016b86a0;

/* derived names: the registry of Object016b86a0's objects: each constructor
 * appends its object under the lock while fewer than 256 are held and keeps
 * its index at +0x24; the destructor (0xc64ed0) moves the last into its
 * place */
static Object016b86a0 *D_5939840[256]; /* derived name */
static unsigned D_593a044;             /* derived name: the count */

/* derived names: the class whose vtable is at 0x16b86a0
 * (config/vtables.derived.base.txt), 0x58 bytes (FUN_00c64bc0's new), made
 * by FUN_00c64bc0 under the creation lock. Slot 5 is its own empty body
 * (0x1af750); the destructor 0xc64ed0 (the key function, not written)
 * leaves the registry. The fields past the index are not traced: the
 * constructor clears them again under the registry's lock. */
class Object016b86a0 : public Object016b9108 /* derived name */
{
  public:
    Object016b86a0(const Name &name); /* FUN_00c64d20 */
    virtual ~Object016b86a0();
    virtual void slot5(); /* derived name; 0x1af750 */

    /* the colour, the intensity and the words after them back to what the
     * constructor makes */
    void reset() /* derived name */
    {
        blue = 0xff;
        green = 0xff;
        red = 0xff;
        alpha = 0xff;
        intensity = 1.0f;
        unknown3c = 0;
        unknown40 = 0;
        unknown44 = 0;
        unknown48 = 0;
        unknown4c = 0;
        unknown50 = 0;
        unknown54 = 0;
    }

  private:
    int index; /* +0x24: the registry's index, -1 when not held */
    /* +0x28: three words FUN_00b997d0 copies out with each held object's
     * colour and the rest */
    float unknown28;
    float unknown2c;
    float unknown30;
    /* +0x34: the colour, a byte each: FUN_00b997d0 hands red (+0x36), green
     * and blue on as floats, each times the intensity */
    u8 blue;
    u8 green;
    u8 red;
    u8 alpha;
    float intensity; /* +0x38 */
    float unknown3c; /* +0x3c */
    int unknown40;   /* +0x40 */
    int unknown44;   /* +0x44 */
    int unknown48;   /* +0x48 */
    int unknown4c;   /* +0x4c */
    int unknown50;   /* +0x50 */
    int unknown54;   /* +0x54 */
};

/* FUN_00c64d20: the fields set, then under the registry's lock cleared again
 * and the object appended while there is room */
// NONMATCHING: D88: the registry lock's wait keeps `pushfq; pop rax; push rax; popfq` after the exchange in the base.
// Also open: reset()'s stores (the base: +0x3c alone, then `vmovdqu [+0x40]` and a qword at +0x50, as three 8-byte
// units after a word; the build merges +0x3c..+0x57 into two 16-byte stores) and the append's order (the base
// stores the table entry before the count)
Object016b86a0::Object016b86a0(const Name &name)
    : Object016b9108(name), index(-1), unknown28(0.0f), unknown2c(0.0f), unknown30(0.0f),
      blue(0xff), green(0xff), red(0xff), alpha(0xff), intensity(1.0f)
{
    D_593a040.lock();
    reset();
    if (D_593a044 < sizeof(D_5939840) / sizeof(D_5939840[0])) {
        index = D_593a044;
        D_5939840[D_593a044++] = this;
    }
    D_593a040.unlock();
}

/* FUN_00c64ed0: under the registry's lock, a held object leaves the registry,
 * the last one moved into its place (its index set) and the last entry
 * cleared; then the root's destructor drops the names. FUN_00c650b0, slot 1,
 * is the deleting one. */
// NONMATCHING: D88's `pushfq; pop rax; push rax; popfq` after each exchange of the lock's wait, as the
// constructor's; the root's destructor (leaf_00cb65f0.cpp) is a call single-unit and inline in the module.
Object016b86a0::~Object016b86a0()
{
    D_593a040.lock();
    if (index != -1) {
        unsigned last = D_593a044 - 1;
        if (index < int(last)) {
            Object016b86a0 *moved = D_5939840[last];
            D_5939840[index] = moved;
            moved->index = index;
        }
        D_593a044 = last;
        D_5939840[last] = 0;
    }
    D_593a040.unlock();
}
