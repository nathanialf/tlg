/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8fd0.h"
#include "tlg_libc.h"

/* derived names: the destructors of the classes at 0x16b8fd0 and 0x16b8828
 * (tlg_game_object016b8fd0.h), each its class's key function. */
Object016b8fd0::~Object016b8fd0()
{
    FUN_00cb33a0();
}

/* derived names: the game object at 0x5938c40 as the constructor below
 * reads it: the object at +0x38, whose counted object at +0x78 the new
 * object holds */
struct Holder05938c40_38 { /* derived name */
    u8 unknown0[0x78];
    Object016b9108 *object78; /* +0x78 */
};

struct Game00c81f90 { /* derived name */
    u8 unknown0[0x38];
    Holder05938c40_38 *holder38; /* +0x38 */
};

extern Game00c81f90 *D_5938c40;

/* derived names: the base made under the name, the fields set, the counted
 * object of the game's +0x38 held at +0x280, then the object added to the
 * registry at 0x593a938 under its mutex when there is one */
Object016b8828::Object016b8828(const Name &name) : Object016b85e0(name)
{
    unknown250 = 2.0f;
    unknown260 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown240 = Float4A(5.0f, 10.0f, 3.0f, 1.0f);
    unknown298 = -1;
    unknown29c = 1.0f;
    unknown2a0 = 0;
    unknown288 = Float4(10.0f, 1.0f, 0.0f, 0.0f);
    unknown280.set(D_5938c40->holder38->object78);
    slot = -1;
    unknown270 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown2b0[0] = nullptr;
    unknown2b0[1] = nullptr;
    unknown2b0[2] = nullptr;
    unknown2b0[3] = nullptr;
    if (Registry0593a938 *registry = D_593a938) {
        registry->mutex.lock();
        registry->objects.pushOwned(this);
        registry->mutex.unlock();
    }
}

Object016b8828::~Object016b8828()
{
    if (D_593a938)
        FUN_00c822d0(D_593a938, this);
}

// NONMATCHING: the place of the load of +0x80 only: the base reads it after
// the three constant stores and does not merge them (`mov dword` at +0xa8,
// +0xac, +0xb0); here it is read before them (the four lanes set as one
// value); the lanes set one by one read it after them but merge +0xa8 and
// +0xac into one quadword store (248 bytes); 57/61, 253 bytes
int Object016b8fd0::slot10()
{
    if (!unknown50)
        return 0;
    const unsigned count = grid.width * grid.height;
    float *pair = grid.pairs;
    u32 *cell = grid.cells;
    memset(pair, 0, count * 2 * sizeof(float));
    for (unsigned i = 0; i < count; ++i)
        cell[i] = 0xff80ff80;
    unknowna8 = Float4(0.0f, 1.0f, 0.0f, unknown80);
    return 1;
}
