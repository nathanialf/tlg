/* src/include/tlg_game_object016ca040.h: the game's mesh shape, the class
 * whose vtable is at 0x16ca040, and the mesh source it holds (game region;
 * docs/TARGETS.md). Moved from leaf_00eb2950.cpp. */
#ifndef TLG_GAME_OBJECT016CA040_H
#define TLG_GAME_OBJECT016CA040_H

#include "tlg_hk_reflect.h"
#include "tlg_lib_unknown.h"
#include "tlg_game_name.h"
#include "tlg_game_referenced.h"

/* derived names: a triangle's record in the mesh source, 20 bytes
 * (FUN_00eac1c0: `lea rcx, [rcx + rcx*4]` .. `[rax + rcx*4 + 6]`): a signed
 * word at +0x6 and three ints from +0x8; the rest is not traced */
struct MeshRecord00eac1c0 { /* derived name */
    u8 unknown0[0x6];
    s16 unknown6;  /* +0x6: negative on a record whose +0xc and +0x10 are not read */
    int unknown8;  /* +0x8 */
    int unknownc;  /* +0xc */
    int unknown10; /* +0x10 */
};

/* derived names: the referenced object the mesh shape holds at +0x70: its
 * triangles' records at +0x20 and their count at +0x2c (FUN_00eac1c0,
 * 0xeac2ac to 0xeac2cc). The rest is not traced. */
class MeshSource00eac1c0 : public Referenced00eaaec0 /* derived name */
{
  public:
    /* the record of a triangle, null for an index that is negative or not
     * below the count */
    const MeshRecord00eac1c0 *recordAt(int index) const /* derived name */
    {
        if (index >= 0 && count > unsigned(index))
            return &records[index];
        return 0;
    }

  private:
    u8 unknown10[0x10];
    MeshRecord00eac1c0 *records; /* +0x20 */
    u8 unknown28[0x4];
    unsigned count; /* +0x2c */
};

/* derived names: the class whose vtable is at 0x16ca040
 * (config/vtables.derived.base.txt, stored by FUN_00ea53a0 FUN_00ea5be0 and
 * its complete destructor FUN_00eb2950), a mesh shape of Havok's
 * (hknpExternMeshShape, whose destructor 0x166180 ends it as a tail call)
 * with a referenced object and a name of its own after the shape's members;
 * the shape is entered under its name in the table at +0x370 of the object
 * 0x5a8dbc0 holds. The rest is not traced. */
class Object016ca040 : public hknpExternMeshShape /* derived name */
{
  public:
    virtual ~Object016ca040();

    /* the reference-counted classes' delete: FUN_00eb2aa0, slot 1, frees at
     * the recorded size or 0x80 (freeReferencedObject: the thread's router
     * read before the size) */
    static void operator delete(void *object, unsigned long numBytes)
    {
        freeReferencedObject(object, numBytes);
    }

    /* +0x70: the triangles' records (FUN_00eac1c0) */
    const MeshSource00eac1c0 *source() const /* derived name */
    {
        return source70;
    }

  private:
    MeshSource00eac1c0 *source70; /* +0x70: released by the destructor, with no null test */
    Name name78;                  /* +0x78 */
};

#endif
