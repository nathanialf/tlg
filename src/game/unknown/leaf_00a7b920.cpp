/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b2430
 * (config/vtables.derived.base.txt, stored by FUN_00a7b670 and its two
 * destructors), derived from Object016b9108: its slots 2 to 4 are the
 * base's. 0x220 bytes (the factory FUN_00a7b510). Its own fields from
 * +0x24 are traced from its constructor FUN_00a7b670 (the stores) and its
 * destructor FUN_00a7b920 (the record at +0x60, the arrays at +0x78 and
 * +0x90, the Object0134a810 member at +0xf0 whose block is at +0x158); the
 * readers are not traced. */
class Object016b2430 : public Object016b9108 /* derived name */
{
  public:
    Object016b2430(const Name &name);
    virtual ~Object016b2430();

  private:
    float unknown24;   /* +0x24: 10 from the constructor */
    int unknown28;     /* +0x28: 4 from the constructor (one 8-byte store with +0x24) */
    u8 unknown2c[0x4]; /* +0x2c: not traced */
    Float4A unknown30; /* +0x30: D_5828cc0's four lanes */
    Float4A unknown40; /* +0x40: D_5828cd0's four lanes */
    Float4A unknown50; /* +0x50: zero (`vmovaps [rbx+0x50]`) */
    /* +0x60: emptied by the destructor's body (`lea r14, [rbx+0x60]; xor esi, esi; call 0x138c8d0`), torn down last (`mov rdi, r14; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record60;
    /* +0x78: an array of plain values (the constructor's `mov dword [rbx+0x8c], 0` is its lock), its block released by the destructor (`mov rax, [rbx+0x78]; ... cmp ecx, 0xa`) */
    Array01343a80<u32> values78;
    /* +0x90: the same (`mov rax, [rbx+0x90]; ... cmp ecx, 0xa`) */
    Array01343a80<u32> values90;
    void *unknowna8; /* +0xa8 */
    void *unknownb0; /* +0xb0 */
    void *unknownb8; /* +0xb8 */
    void *unknownc0; /* +0xc0 */
    void *unknownc8; /* +0xc8 */
    void *unknownd0; /* +0xd0 */
    void *unknownd8; /* +0xd8 */
    void *unknowne0; /* +0xe0 */
    int unknowne8;   /* +0xe8 */
    /* +0xf0: destroyed first (`lea rax, [0x16c7338]; mov [rbx+0xf0], rax`, its block at +0x158 released) */
    Object0134a810 memberf0;
    /* +0x180: its destructor empty (no store in the destructors) */
    Object016c7368 member180;
};

/* derived names: two points copied into a new object (0x5828cc0 and
 * 0x5828cd0, in .bss: written at run time; each read as two 8-byte words
 * before its four stores, the lanes' loads widened in pairs, which takes
 * the 16-byte alignment of the point) */
extern Float4A D_5828cc0;
extern Float4A D_5828cd0;

/* derived name: FUN_00a7b670, the constructor the factory FUN_00a7b510
 * calls on its 0x220 bytes: the base's constructor with the name, the
 * members' (the three arrays, the Object0134a810 at +0xf0 and its sibling at
 * +0x180 in line), then the body: 10 and 4 at +0x24, the two points, the
 * zero point at +0x50, the record emptied (`xor esi, esi; call 0x138c8d0`),
 * then the fields from +0xa8 to +0xe8 zero (after the call) */
Object016b2430::Object016b2430(const Name &name) : Object016b9108(name)
{
    unknown24 = 10.0f;
    unknown28 = 4;
    unknown30.set(D_5828cc0.x, D_5828cc0.y, D_5828cc0.z, D_5828cc0.w);
    unknown40.set(D_5828cd0.x, D_5828cd0.y, D_5828cd0.z, D_5828cd0.w);
    unknown50.set(0, 0, 0, 0);
    record60.clear(0);
    unknowna8 = 0;
    unknownb0 = 0;
    unknownb8 = 0;
    unknownc0 = 0;
    unknownc8 = 0;
    unknownd0 = 0;
    unknownd8 = 0;
    unknowne0 = 0;
    unknowne8 = 0;
}

/* derived name: the complete destructor: the body empties the record at
 * +0x60 (FUN_0138c8d0 with 0); then the members are destroyed, last first
 * (the Object0134a810 at +0xf0 with its destructor inlined, the blocks at
 * +0x90 and +0x78, the record), then the base's destructor is inlined (its
 * vptr store, then the two names). FUN_00a7ba90, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016b2430::~Object016b2430()
{
    record60.clear(0);
}
