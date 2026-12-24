/* src/include/tlg_game_object00d24b20.h: one of the 64 blocks of a render
 * frame (tlg_game_object00d25a10.h; game region, docs/TARGETS.md). derived
 * names throughout. */
#ifndef TLG_GAME_OBJECT00D24B20_H
#define TLG_GAME_OBJECT00D24B20_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013b58e0.h"
#include "tlg_math.h"

/* derived names: what a block's +0x290 points at, as far as FUN_00d2d0e0
 * reads it: the kinds have lists of their own where its +0x40 is at most 1
 * (0xd2eb33) */
struct View00d24b20 { /* derived name */
    u8 unknown0[0x40];
    int unknown40; /* +0x40 */
};

/* derived names: one of a view's lists that are kept in an order: a value is
 * put at a place found before, the ones from there on moved up one. The number
 * behind the place is tested and then multiplied (0xd2dfa1 `mov r15d, ecx; sub
 * r15d, r14d; jne`, 0xd2e0e7 `shl r15d, 3`; the keys' at 0xd2e513 and
 * 0xd2e5a3), as in RefArray0134f620's insertAt(), and the place has no test of
 * its sign, which the shared array's insert() makes. That it is a member of
 * these two lists' own class is inferred: FUN_00d2d0e0 holds both sites */
template <class T> class SortedArray00d24b20 : public Array01343a80<T> /* derived name */
{
  public:
    void insertAt(unsigned index, const T &value) /* derived name */
    {
        const unsigned behind = this->count - index;
        if (!behind) {
            this->push(value);
            return;
        }
        const unsigned bytes = behind * unsigned(sizeof(T));
        ++this->count;
        if (this->count > this->capacity)
            this->grow(this->count);
        memmove(&this->data[index] + 1, &this->data[index], bytes);
        this->data[index] = value;
    }
};

/* derived names: what the frame keeps of one view: 0xa60 bytes, the frame's
 * blocks from +0x5d0. The frame points at the block being filled at +0x31e20
 * and at another at +0x31e28 (0xd3b922, 0xd3bb16); FUN_00d3b1c0 and
 * FUN_00d2d0e0 fill it. The arrays of eight-byte elements hold the objects to
 * draw, appended by address (0xd2dec1, 0xd2e1e5, 0xd3c6c4: the capacity
 * doubled, `shl eax, 3`), and are not the owners of what they point at: they
 * are emptied by their count alone. */
class alignas(16) Object00d24b20 /* derived name */
{
  public:
    Object00d24b20();
    ~Object00d24b20();

  private:
    u8 unknown0[0x290];

  public:
    View00d24b20 *view290; /* +0x290: copied from the block at +0x31e28 (0xd3b93b) */
    AtomicRef0045c470<Object016b9108> held; /* +0x298: copied with it (0xd3b953) */
    Float4A unknown2a0;                     /* +0x2a0: copied with both (0xd3b929) */

    Array01343a80<void *> items2b0; /* +0x2b0 */
    Array01343a80<Object013b58e0> records2c8;
    Array01343a80<Object013b58e0> records2e0;
    Array01343a80<Object013b58e0> records2f8;
    u32 count310; /* +0x310 */
    u8 unknown314[0x1c];

    Name name330; /* +0x330 */
    u32 count334; /* +0x334 */
    u8 unknown338[0x38];

    float rows370[4][4]; /* +0x370: four rows of 16 bytes, written by number (0xd3eb41) */

    Array01343a80<void *> items3b0; /* +0x3b0 */
    Array01343a80<void *> items3c8;
    Array01343a80<void *> items3e0;
    Array01343a80<void *> items3f8;
    void *pointer410;               /* +0x410 */
    Array01343a80<void *> items418; /* +0x418 */
    Array01343a80<void *> items430;
    void *pointer448; /* +0x448 */
    u8 unknown450[0x8];
    void *pointer458;               /* +0x458: set by FUN_00d3b1c0 (0xd3cc6a) */
    Array01343a80<void *> items460; /* +0x460 */

    /* +0x478: one array for each pass, picked by the pass's number
     * (0xd2e181: `lea rcx, [rax+rax*2]; mov r14d, [r8+rcx*8+0x480]`) */
    Array01343a80<void *> passes478[21];

    Array01343a80<void *> items670; /* +0x670 */
    Array01343a80<void *> items688;
    Array01343a80<void *> items6a0;
    Array01343a80<void *> items6b8;
    Array01343a80<void *> items6d0;
    Array01343a80<void *> items6e8;
    Array01343a80<void *> items700;
    Array01343a80<void *> items718;

    /* +0x730, +0x760: two lists kept in the order of their keys: the key's
     * place is searched in the first, the object enters the second at the
     * same index (0xd2df41 to 0xd2dfa7) */
    SortedArray00d24b20<u32> keys730[2];
    SortedArray00d24b20<void *> sorted760[2];

    Name name790; /* +0x790 */
    int index794; /* +0x794: -1 for none */

    void *pointer798;            /* +0x798 */
    Object00d24b20 *next;        /* +0x7a0: the block filled after it (0xd3bb0f) */
    Object00d24b20 *cascades[4]; /* +0x7a8: set by index (0xd3c557) */
    u8 unknown7c8[0x8];
    u8 light7d0[0x270]; /* +0x7d0: copied whole from the view's light (0xd3bd21) */
    u32 flags;          /* +0xa40: tested against 0xc (0xd2d76f) */
    u8 layers[4];       /* +0xa44: one byte for each cascade (0xd3c61b) */
    u8 layerCount;      /* +0xa48: how many (0xd3c5f6) */
    u8 unknowna49;      /* +0xa49 */
    int unknowna4c;     /* +0xa4c: -1 for none (0xd3bce3) */
    u8 unknowna50;      /* +0xa50: 0xff for none (0xd3b6a2) */
};

#endif
