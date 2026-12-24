/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aed28.h"

/* derived names: the complete destructor FUN_0083df00 of the class at
 * 0x16aed28 (tlg_game_object016aed28.h): the int at +0x558 and the
 * kept transform cleared, then the members torn down, last first (the array of
 * references by 0x134f620, the four names, the table, the name at +0x2cc,
 * the four references), then the node's destructor as a tail call.
 * FUN_0083e350, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016aed28::~Object016aed28()
{
    unknown558 = 0;
    clearJudgedMatrix();
}

/* derived name: the constructor (FUN_0083dcb0, called by the factory
 * FUN_0083da00 and the constructors of the classes over it): the node's
 * constructor and the link's ends, the members from the list (the table's buckets cleared with
 * the name before them in one memset), then the registered values set in
 * the body and the shape marked changed in the root's flags */
Object016aed28::Object016aed28(const Name &name) : LinkEnds016aed28(name)
{
    unknown2b8 = 0;
    unknown4f4 = 0;
    unknown4f8 = 0xc4;
    unknown4fc.color = 0xffc0c0c0;
    unknown4fc.scale = 1.0f;
    unknown504 = 180.0f;
    unknown508 = 0.0f;
    unknown50c = 1.0f;
    unknown520 = _mm_set1_ps(1.5f);
    unknown530 = _mm_setzero_ps();
    unknown558 = 0;
    unknown554 = -1;
    unknown2c0 = -1;
    unknown57c = 0;
    unknown2bc = 0;
    unknown578 = 1.0f;
    unknown510 = 360.0f;
    unknown550 = 0;
    flags |= 0x10;
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x581cb60]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "Volume" */
extern Type059458a8 *D_581cb60;

/* derived name: the creator of Object016aed28, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x580 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place, the
 * constructor above inlined (the node's constructor 0xc55320 a call). */
Object016b85e0 *FUN_0083da00(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aed28));
    D_59458a4.lock();
    D_59458a8 = D_581cb60;
    return new (memory) Object016aed28(name);
}
