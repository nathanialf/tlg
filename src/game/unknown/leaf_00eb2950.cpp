/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hk_reflect.h"
#include "tlg_lib_unknown.h"
#include "tlg_game_name.h"
#include "tlg_game_referenced.h"

/* derived names: the table of named shapes at +0x370 of the object the
 * pointer at 0x5a8dbc0 holds (Object016be610, tlg_game_object016be610.h:
 * its NameTable at +0x8, seen here through its fields, as that header's
 * table brings the game's placement new, which tlg_hk_reflect.h defines
 * again). An entry is the hash, the name, 8 bytes not traced, the next. */
struct ShapeName00eb2950 { /* derived name */
    u32 hash;              /* +0x0 */
    Name name;             /* +0x4 */
    u8 unknown8[0x8];
    ShapeName00eb2950 *next; /* +0x10 */
};

struct ShapeNames00eb2950 { /* derived name */

    /* the entry of a hash taken out of its bucket (the names not compared,
     * `cmp [rbx], ecx` alone), destroyed and put at the head of the free
     * list, then the count lowered */
    void removeByHash(unsigned hash)
    {
        ShapeName00eb2950 *previous = 0;
        for (ShapeName00eb2950 *entry = buckets[hash % 512]; entry;
             previous = entry, entry = entry->next)
            if (entry->hash == hash) {
                if (previous)
                    previous->next = entry->next;
                else
                    buckets[hash % 512] = entry->next;
                entry->~ShapeName00eb2950();
                entry->next = freeList;
                freeList = entry;
                --count;
                return;
            }
    }

    u8 unknown0[0x8];
    ShapeName00eb2950 *buckets[512]; /* +0x8 */
    void *blocks;                    /* +0x1008 */
    ShapeName00eb2950 *freeList;     /* +0x1010 */
    u32 bucketCount;                 /* +0x1018 */
    u32 entrySize;                   /* +0x101c */
    int count;                       /* +0x1020 */
};

struct Physics05a8dbc0 { /* derived name */
    u8 unknown0[0x370];
    ShapeNames00eb2950 *names370; /* +0x370 */
};

extern Physics05a8dbc0 *D_5a8dbc0;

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
     * the recorded size or 0x80. Havok's class allocator macro spelled out:
     * the heap's object expression (the thread's router) is evaluated before
     * the size argument, so the thread-local is read before the size */
    static void operator delete(void *object, unsigned long numBytes)
    {
        const hkReferencedObject *referenced = static_cast<hkReferencedObject *>(object);
        D_16dc070->temp58->blockFree(object, (referenced->memSizeAndRefCount >> 16) == 0xffff
                                                 ? int(numBytes)
                                                 : int(referenced->memSizeAndRefCount >> 16));
    }

  private:
    Referenced00eaaec0 *reference70; /* +0x70: released by the destructor, with no null test */
    Name name78;                     /* +0x78 */
};

/* FUN_00eb2950, the complete destructor: the shape's entry dropped from the
 * table by its name's hash (when the table's owner is there), the reference
 * let go, then the name and the shape go */
Object016ca040::~Object016ca040()
{
    if (D_5a8dbc0)
        D_5a8dbc0->names370->removeByHash(name78.index);
    reference70->removeReference();
}
