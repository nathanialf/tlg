/* src/include/tlg_game_object00eb3c90.h: the class whose vtable is at
 * 0x16be9a8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00EB3C90_H
#define TLG_GAME_OBJECT00EB3C90_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00f0e560.h"
#include "tlg_game_object013b9d70.h"
#include "tlg_game_object016b8c00.h"

/* derived name: the sound runtime's callback for an emitter's sound
 * (leaf_00eb6840.cpp), handed to the runtime by FUN_00eb6be0 with the
 * emitter as its last argument (0xeb751e, 0xeb7549) */
int FUN_00eb6840(void *, int event, int number, int, const char *marker, void *argument);

/* derived name: the function at 0xeb6250 (0x407 bytes; not written yet),
 * declared from its own first instructions and its five calls in
 * FUN_00eb6be0 (0xeb99f0 to 0xeb9a8e): rdi the emitter (its array at +0xa0
 * and the count at +0xa8 are read through it, 0xeb6299 and 0xeb62b0), rsi the
 * sound's owner (`cmp dword [rsi+rax*4+0x20], 0` at 0xeb6286: the owner's
 * ids, indexed by the fifth argument zero-extended, `mov eax, r8d` at
 * 0xeb6283: unsigned), edx the entry's handle and ecx the owner's (both
 * loaded as dwords from +0xc, 0xeb99f0 and 0xeb99f3), r9 a text ("main",
 * "sub_01" to "sub_04"; handed on as a text, `mov rsi, rbx` at 0xeb62ca). No
 * answer is read behind any of the five calls (0xeb9a17 on): void is
 * INFERRED from that; that it is no member is shown by rdi, the emitter and
 * not the manager (r15 there). */
void FUN_00eb6250(Object016ba7f8 *emitter, Owner016beae0 *owner, int handle, int resource,
                  u32 index, const char *name);

/* derived names: the class built by its constructor FUN_00eb3c90
 * (config/vtables.derived.base.txt names it from that constructor's vtable
 * store), over Object016ba8e0 (the constructor first calls that class's,
 * FUN_00d5f7d0). 0x328 bytes (FUN_00eb3c60's operator new). Slot 2
 * (FUN_00eb45d0) and slot 3 (FUN_00eb40d0) override the base's; slot 3 calls
 * the base's first and sets +0x2bc at its end. Slot 27 is FUN_00ebe6d0 (its
 * pointer at 0x16bea90), not declared yet. The destructor is the class's
 * key function (leaf_00eb3fb0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object00eb3c90 /* derived name */ : public Object016ba8e0
{
  public:
    Object00eb3c90();
    virtual ~Object00eb3c90();
    virtual int FUN_00d5fad0();                            /* derived name; slot 2, FUN_00eb45d0 */
    virtual void FUN_00d5fb70();                           /* derived name; slot 3, FUN_00eb40d0 */
    virtual void FUN_00d61250();                           /* derived name; slot 4, FUN_00ebbba0 */
    virtual void FUN_00d62ae0();                           /* derived name; slot 5, FUN_00ebdda0 */
    virtual void FUN_00eb52c0();                           /* derived name; slot 6 */
    virtual void FUN_00ebdeb0(u32 category, float volume); /* derived name; slot 7 */
    virtual float FUN_0007fac0(u32 category);              /* derived name; slot 8, FUN_00ebe0a0 */
    virtual void FUN_00ebe080(bool value);                 /* derived name; slot 9 */
    virtual void FUN_00ebe090(bool value);                 /* derived name; slot 10 */
    virtual void FUN_00eb6220() const;                     /* derived name; slot 19 */
    virtual void FUN_00ebe2a0(const char *name, float value); /* derived name; slot 24 */

    /* an ended emitter put on names110 with its parent's name (leaf_00eb6660.cpp) */
    void FUN_00eb6660(Object016ba7f8 *emitter, const Name &parent); /* derived name */
    void FUN_00eb6be0(Object016ba7f8 *emitter);                     /* derived name */

  private:
    u8 unknown18c[0x10c]; /* +0x18c: behind the base's last word; not traced */
    /* the fields below are typed from the constructor's stores (0xeb3cb4 to
     * 0xeb3d65): 32 bytes cleared at +0x298, -1 at +0x2b8, the array, a
     * cleared word, four floats 1, 1, 1 and 0 from one constant, 99999 at
     * +0x2f8, the name, -1 at +0x300 and eight floats -1 from another */
    u8 unknown298[0x10];
    /* +0x2a8: the first of the list entries FUN_00eb6be0 builds for the
     * emitters' sounds (0xeb6d1b, 0xeb6d37) */
    Object00f0e560 *entries2a8;
    u8 unknown2b0[0x8];
    int unknown2b8; /* +0x2b8: -1 from the constructor */
    /* +0x2bc: false from the constructor, set at the end of slot 3; the
     * destructor runs slot 3 while it is clear */
    bool finished2bc;
    u8 unknown2bd[0xb];
    Array01343a80<Ref00503fb0<Object016b9108>> references2c8; /* +0x2c8 */
    void *unknown2e0;                                         /* +0x2e0 */
    float doppler2e8;    /* +0x2e8: the "DopplerValue" FUN_00ebe2a0 is given */
    float unknown2ec;    /* +0x2ec: 1.0f from the constructor */
    float unknown2f0;    /* +0x2f0: 1.0f from the constructor */
    float unknown2f4;    /* +0x2f4 */
    float unknown2f8;    /* +0x2f8: 99999.0f from the constructor */
    Name name2fc;        /* +0x2fc */
    int unknown300;      /* +0x300: -1 from the constructor */
    float unknown304[8]; /* +0x304: -1.0f each from the constructor */
    u8 unknown324[0x4];
};

/* 0x328 bytes (FUN_00eb3c60's operator new) */
static_assert(sizeof(Object00eb3c90) == 0x328, "Object00eb3c90");

#endif
