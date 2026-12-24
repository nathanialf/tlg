/* src/include/tlg_game_object00b89eb0.h: the class whose vtable is at
 * 0x16b7128 and the set of slots it is made for (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00B89EB0_H
#define TLG_GAME_OBJECT00B89EB0_H

#include <new>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05835fb0.h"
#include "tlg_game_object016b7108.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_object016baa48.h"

class JsDeviceContext;
class JsUnknown;
class Object00b89eb0;
struct JsComputeShader;
class JsShaderResourceView;

/* derived names: a part of a render shape: where its indices begin in the
 * geometry's (+0x24) and how many triangles it has (0xcfd6ab to 0xcfd6e3) */
class RenderPart00cfcfe0 : public Object016b9108 /* derived name */
{
  public:
    unsigned firstIndex;    /* +0x24 */
    unsigned triangleCount; /* +0x28 */
};

/* derived names: a shape of a geometry, registered "RenderShape": its counts
 * and its parts (0xcfd37a, 0xcfd37e, 0xcfd629, 0xcfd6a0) */
class RenderShape00cfcfe0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x8];
    unsigned numVerts;     /* +0x2c */
    unsigned numTriangles; /* +0x30 */
    u8 unknown34[0x4];
    Array05943280<RenderPart00cfcfe0 *> parts; /* +0x38 */
};

/* derived names: a set of slots, the type registered as GeometryBuffer
 * (registration 0x593a510: 0xa0 bytes, parent RenderResource, its fields
 * format at +0x40, three StreamBuffer at +0x48, +0x50 and +0x58, a
 * StreamBuffer array at +0x60 and a RenderShape at +0x80). The object
 * RenderResource keeps at +0x38 is, for it, the Object00b89eb0 made for it
 * (FUN_00bd7a00 and its siblings make one when there is none); three parts
 * (the first always there; FUN_00b8a230 sets bit 30 of their flags) and an
 * array of the game's slots (+0x60), the game's default slot among them
 * standing for none: all StreamBuffer (Object016baa48), the object made for
 * each at +0x38 (FUN_00b8a310 hands a part and an element to FUN_00b89d00 as
 * one type) */
class Object00b8a230 : public Object016ba268 /* derived name; registered as GeometryBuffer */
{
  public:
    /* the element at an index, null past the end */
    Object016baa48 *element(unsigned index) const /* derived name */
    {
        return index < unknown60.size() ? unknown60.at(index) : 0;
    }

    /* the object made for it at +0x38 (defined below) */
    inline Object00b89eb0 *object() const; /* derived name */

    int format;                /* +0x40: registered */
    u32 flags44;               /* +0x44: bit 1 keeps the buffers' data (FUN_00c6a1a0) */
    Object016baa48 *unknown48; /* +0x48 */
    Object016baa48 *unknown50; /* +0x50 */
    Object016baa48 *unknown58; /* +0x58 */
    Array05943280<Object016baa48 *> unknown60; /* +0x60 */
    u8 unknown78[0x8];
    Array05943280<RenderShape00cfcfe0 *> shapes; /* +0x80: registered "RenderShape" */
};

/* derived name: unless bit 1 of its flags is set, each of the set's buffers
 * that is there purged (leaf_00c6a1a0.cpp) */
void FUN_00c6a1a0(Object00b8a230 *self);

/* derived names: the class whose vtable is at 0x16b7128
 * (config/vtables.derived.base.txt; 0x28 bytes, made by FUN_00bd7a00,
 * FUN_00bd5710 and FUN_00bd7b40 with the vptr stored and +0x20 cleared after
 * the base's constructor, and by FUN_005330f0, FUN_00815930, FUN_0081e8d0
 * and FUN_00b91cc0), over Object016b7670, holding a set of slots at +0x20
 * (FUN_00b89f00 fills it from a source set). Its complete destructor
 * (0xb89eb0, leaf_00b89eb0.cpp, the key function) clears the pointer. */
class Object00b89eb0 : public Object016b7670 /* derived name */
{
  public:
    Object00b89eb0() : unknown20(0) {}

    virtual ~Object00b89eb0();

    /* derived name: fills the object's set from the source set (0xb89f00,
     * not written) */
    void FUN_00b89f00(Object00b8a230 *source);
    /* FUN_00b8a310 (leaf_00b8a310.cpp) */
    void FUN_00b8a310(JsDeviceContext *context, Object00b8a230 *source, int unknown3);

    Object00b8a230 *unknown20; /* +0x20 */
};

inline Object00b89eb0 *Object00b8a230::object() const
{
    return static_cast<Object00b89eb0 *>(getObject());
}

/* derived name: the object made for a set, made the first time it is asked
 * for (FUN_00bd7a00, FUN_00bd5710, FUN_00bd7b40: the renderer read before
 * the allocation of 0x28 bytes (operator new called as a function, then the
 * object constructed in place: the base keeps FUN_00bd5710's null test of
 * the result after FUN_00b8a310), the set filled, kept at +0x38, then FUN_00b8a310 with the
 * renderer's device context and 0); none for no set */
inline Object00b89eb0 *objectFor(Object00b8a230 *set) /* derived name */
{
    Object00b89eb0 *object = 0;
    if (set && !(object = set->object())) {
        Object05835fb0 *renderer = D_5835fb0;
        void *memory = operator new(sizeof(Object00b89eb0));
        object = new (memory) Object00b89eb0;
        object->FUN_00b89f00(set);
        set->setObject(object);
        object->FUN_00b8a310(renderer->context, set, 0);
    }
    return object;
}

#endif
