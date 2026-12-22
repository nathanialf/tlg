/* src/include/tlg_game_object013e99e0.h: the objects that keep the triangles
 * they take from a node's mesh (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT013E99E0_H
#define TLG_GAME_OBJECT013E99E0_H

#include <functional>

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_rig00ca30a0.h"

extern const Type00503fb0 *D_59453d0; /* derived name: the type of the child looked up */
extern Object016c7020 *D_5945e00;     /* derived name: the slots' names (leaf_013668d0.cpp) */

/* derived name: what fill() asks about each triangle before it takes it, by
 * its index; 0 passes the triangle over. A std::function: its caller lets it
 * go through the implementation's slot 4, told whether that lies outside the
 * function's own space (0xfec231 to 0xfec24c), and fill() calls slot 2 with
 * the index by reference (0x13e98a0 to 0x13e98ab), the answer 32 bits wide
 * (`test eax, eax`) */
typedef std::function<int(int)> Filter013e96f0;

/* derived names: the array of the triangles one owner keeps, over the
 * locked array (FUN_00ff1940 makes one: the lock word stored after the
 * heap's index, 0xff1a3e). The executable holds ONE destructor for the
 * arrays of both owners (0x13e9a00, called from 0x13e99ee and 0x147fb2e),
 * one emptying (0x1005130, 0x1270650) and one append (0x1005270,
 * 0x1270790) for each: members of a layer that knows its owner, as
 * tlg_game_array01343a80.h's RefArray0134f620 knows its class. The
 * emptying is a call at every site (0x13e9732, on an array just made at
 * 0xff1b72): defined in the class with no `inline`, which gives it no
 * inline hint, so its cost keeps it out of line. */
template <class Owner>
class Triangles013e96f0 : public Array01343a80<Entry013e9a00> /* derived name */
{
  public:
    void clear()
    {
        for (unsigned i = 0; i < count; ++i)
            data[i].~Entry013e9a00();
        count = 0;
        if (capacity != 0) {
            capacity = 0;
            data = static_cast<Entry013e9a00 *>(
                reallocateBlock(data, 0, alignof(Entry013e9a00), D_5943280[allocator].get()));
        }
    }

    void push(const Entry013e9a00 &value)
    {
        unsigned index = count++;
        if (count > capacity)
            grow(count);
        new (&data[index]) Entry013e9a00(value);
    }
};

/* derived name: the mesh of a node's part when the part is on and the mesh
 * has triangles, else none */
static inline const Mesh05945e10 *meshOf(Object016b85e0 *node)
{
    const Part05945e10 *part = static_cast<const Part05945e10 *>(
        static_cast<Object016b9108 *>(node->componentInLine(D_5945e10)));
    if (part && part->state58) {
        const Mesh05945e10 *mesh = part->mesh;
        if (mesh && mesh->triangleCount && mesh->triangles)
            return mesh;
    }
    return 0;
}

/* derived names: a class whose vtable is at 0x16d5120
 * (config/vtables.derived.base.txt): slot 0 its complete destructor, slot 1
 * the deleting one; its member at +0x8 an array of
 * tlg_game_object0139b6b0.h's triangles, which FUN_013e96f0 fills. */
class Object013e99e0 /* derived name */
{
  public:
    virtual ~Object013e99e0();

    /* FUN_013e96f0 */
    int fill(Object016b85e0 *node, const char *slots, const Filter013e96f0 &filter);

  private:
    Triangles013e96f0<Object013e99e0> triangles; /* +0x8 */
};

/* derived names: the same class in another unit, its vtable at 0x16d7820
 * (config/vtables.derived.base.txt) */
class Object0147fb20 /* derived name */
{
  public:
    virtual ~Object0147fb20();

    /* FUN_0147f830 */
    int fill(Object016b85e0 *node, const char *slots, const Filter013e96f0 &filter);

  private:
    Triangles013e96f0<Object0147fb20> triangles; /* +0x8 */
};

#endif
