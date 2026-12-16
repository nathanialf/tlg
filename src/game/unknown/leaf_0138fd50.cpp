/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_decal.h"

/* DecalParticleSpot (registered: 0xa0 bytes, parent Decal = Decal,
 * its field "alpha" at +0x94, FUN_007da900 at 0x7de5d9): its vtable at
 * 0x16cec58 (stored by its creator FUN_00b0d4c0 at 0xb0d628). Its complete
 * destructor has its own body empty, so the base destructor runs as a tail
 * call: slot 0 of the vtable, and slot 1 (0xc29a40) the deleting destructor
 * calling 0xc298a0 before operator delete. Built in line by the creator:
 * Decal's constructor, the vptr, alpha cleared, then Decal's alphathreshold
 * cleared and bit 9 of its flags set (`mov dword [rbx+0x70], 0; mov dword
 * [rbx+0x30], 0x21f` at 0xb0d635, the constructor's 0.5 and 31 not kept). */
class DecalParticleSpot : public Decal
{
  public:
    DecalParticleSpot(const Name &name) : Decal(name), alpha(0.0f)
    {
        alphathreshold = 0.0f;
        flags |= 0x200;
    }

    virtual ~DecalParticleSpot();

  private:
    float alpha; /* +0x94: "alpha" (registered) */
};

DecalParticleSpot::~DecalParticleSpot() {}

/* derived name: the record of the class's type (DecalParticleSpot), left for
 * the root's constructor (`mov rax, [0x58317c0]; mov [0x59458a8], rax` before
 * the constructor's call at 0xb0d5c1) */
extern Type059458a8 *D_58317c0;

/* derived name: the creator of DecalParticleSpot (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest in line */
Object016b9108 *FUN_00b0d4c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(DecalParticleSpot));
    D_59458a4.lock();
    D_59458a8 = D_58317c0;
    return new (memory) DecalParticleSpot(name);
}
