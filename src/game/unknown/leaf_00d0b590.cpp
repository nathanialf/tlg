/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9e98.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5947380]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "Projector" */
extern Type059458a8 *D_5947380;

/* derived names: the constructor (tlg_game_object016b9e98.h) */
Object016b9e98::Object016b9e98(const Name &name)
    : Object016b85e0(name), matrix240(identityMatrix()), matrix280(identityMatrix()),
      matrix2c0(identityMatrix()), matrix340(identityMatrix()), unknown380(), projType(0),
      unknown3fc(0), fov(90.0f), unknown404(21.65f), unknown408(90.0f), unknown40c(21.65f),
      zoom(1.0f), aspect(1.0f), minz(1.0f), maxz(100.0f)
{
    unknown3e0 = Row016b85e0();
    screenOffset[0] = 0.0f;
    screenOffset[1] = 0.0f;
    unknown420 = -1;
    lodBias = 0.0f;
}

/* derived name: the creator of Object016b9e98, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x430 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * base's constructor 0xc55320 is called out of line, the rest inlined. */
Object016b85e0 *FUN_00d0b590(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b9e98));
    D_59458a4.lock();
    D_59458a8 = D_5947380;
    return new (memory) Object016b9e98(name);
}
