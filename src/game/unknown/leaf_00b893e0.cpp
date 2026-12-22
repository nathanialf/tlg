/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_makebuffer.h"
#include "tlg_game_object016b7108.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_shared.h"

Object016b7108::~Object016b7108()
{
    unknown38 = 0;
    unknown40 = 0;
    releaseAndClear(shaderResourceView);
    releaseAndClear(unorderedAccessView);
    releaseAndClear(buffer);
}

/* derived names: fills the object from the element (0xb89580, not
 * written; leaf_00b8a230.cpp); true when it could */
int FUN_00b89580(Object016b7108 *self, Object016baa48 *source, int unknown2, int unknown3,
                 void *unknown4, int unknown5);

Object016b7108 *makeBufferObject(Object016baa48 *element, int kind) /* derived name */
{
    if (!element)
        return 0;
    Object016b7108 *object = element->object();
    if (!object) {
        object = new Object016b7108;
        if (FUN_00b89580(object, element, kind, 1, 0, 0)) {
            element->setObject(object);
        } else {
            delete object;
            object = 0;
        }
    }
    return object;
}

Object016b7840::~Object016b7840()
{
    unknown28 = 0;
    releaseAndClear(shared48);
    releaseAndClear(shared50);
    releaseAndClear(shared40);
}

/* derived names: the class whose vtable is at 0x16b7690
 * (config/vtables.derived.base.txt), over Object016b7840 with one more
 * shared object at +0x60. Its complete destructor (0xbc3910; the deleting
 * one 0xbc3a10) drops it, then the base's destructor is inlined.
 * NONMATCHING (0xbc3a10): the base inlines the 245-byte complete destructor
 * into the deleting one; the build calls it. */
class Object016b7690 : public Object016b7840 /* derived name */
{
  public:
    virtual ~Object016b7690();

  private:
    JsUnknown *shared60; /* +0x60 */
};

Object016b7690::~Object016b7690()
{
    releaseAndClear(shared60);
}
