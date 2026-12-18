/* src/include/tlg_game_object016c9fe8.h: the mesh geometry the game hands
 * Havok's extern mesh shape for an entry of a resource (game region;
 * docs/TARGETS.md), moved from leaf_013cca90.cpp and leaf_00eb2890.cpp.
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C9FE8_H
#define TLG_GAME_OBJECT016C9FE8_H

#include "tlg_lib_unknown.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9b20.h"

/* derived names: the class whose vtable is at 0x16d3578
 * (config/vtables.derived.base.txt), over hknpExternMeshShape::Geometry:
 * slots 2 to 4 hkReferencedObject's, 5 to 7 the geometry's pure ones (null
 * in the executable's vtable), 8 the geometry's own (0x1bad0); its
 * destructor empty (slot 0 the shared empty body 0x1af750, slot 1
 * 0x13cca40's body). FUN_00e9a5f0 builds one on its stack before the class
 * at 0x16c9fe8 is set over it (its vptr stored at 0xe9a6ce). */
class Object016d3578 : public hknpExternMeshShape::Geometry /* derived name */
{
  public:
    virtual ~Object016d3578() {}
};

/* derived names: what the class at 0x16c9fe8 holds: the resource it was
 * made for, held counted at +0x10, and the part of its mesh one entry of
 * the resource's view names: the entry's vertices and triangles, their
 * counts, and the entry's index; an index past the entries gives none.
 * Each field tests the index on its own (FUN_00ea53a0, the entry 0:
 * `cmp dword [rdx + 0x80], 0` before each of them, 0xea55df to 0xea563f). */
struct Input016c9fe8 /* derived name */
{
    Input016c9fe8(Object016b9b20 *resource, unsigned entry)
        : resource(resource),
          vertices(entry < unsigned(resource->view.count20)
                       ? resource->view.pointer0 + resource->view.pointer10[entry].firstVertex
                       : 0),
          triangles(entry < unsigned(resource->view.count20)
                        ? resource->view.pointer8 + resource->view.pointer10[entry].firstTriangle
                        : 0),
          vertexCount(entry < unsigned(resource->view.count20)
                          ? resource->view.pointer10[entry].vertexCount
                          : 0),
          triangleCount(entry < unsigned(resource->view.count20)
                            ? resource->view.pointer10[entry].triangleCount
                            : 0),
          entry(entry)
    {
    }

    Ref00503fb0<Object016b9b20> resource; /* +0x10 */
    const float (*vertices)[3];           /* +0x18 */
    const Triangle00eb28a0 *triangles;    /* +0x20 */
    int vertexCount;                      /* +0x28 */
    int triangleCount;                    /* +0x2c: slot 5 (FUN_00eb2890) returns it */
    unsigned entry;                       /* +0x30 */
};

/* derived names: the class whose vtable is at 0x16c9fe8 (stored by
 * FUN_00e9a5f0, FUN_00ea53a0 and FUN_00ea5be0), 0x38 bytes: the geometry
 * at 0x16d3578 and its input. Slots 5 to 7 are the geometry's: the number
 * of triangles (FUN_00eb2890), a triangle's corners (FUN_00eb28a0) and its
 * material (FUN_00eb2930). Its destructor stores no vptr: its own body and
 * fields are empty, the counted reference is the input's (as cookbook 91's
 * array). Its delete frees the class's own size (0x13ccb20: `mov edx, 0x38`
 * after a null test). */
class Object016c9fe8 : public Object016d3578, public Input016c9fe8 /* derived name */
{
  public:
    /* defined with the destructor (leaf_013cca90.cpp), so the units that
     * build one (FUN_00e9a5f0, FUN_00ea53a0, FUN_00ea5be0) are given it by
     * the link: the fields read as the constructor's own passes left them,
     * the resource's table read again for each (0xe9a6f5, 0xe9a716,
     * 0xe9a730, 0xe9a73c) */
    Object016c9fe8(Object016b9b20 *resource, unsigned entry);

    virtual ~Object016c9fe8(); /* leaf_013cca90.cpp */

    int unknownVirtual5() const;                                      /* FUN_00eb2890 */
    void unknownVirtual6(int triangleIndex, Vec4 *verticesOut) const; /* FUN_00eb28a0 */
    u16 unknownVirtual7(int triangleIndex) const;                     /* FUN_00eb2930 */

    static void operator delete(void *object, unsigned long numBytes)
    {
        if (object) {
            D_16dc070->temp58->blockFree(object, int(numBytes));
        }
    }
};

#endif
