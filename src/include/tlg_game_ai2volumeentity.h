/* src/include/tlg_game_ai2volumeentity.h: the entity that holds the
 * volumes entered in it (game region; docs/TARGETS.md). The class's name and
 * the names of its three fields are the registration's (0x23b920: size
 * 0x270, parent "Entity"); its vtable is at 0x16a80b0. */
#ifndef TLG_GAME_AI2VOLUMEENTITY_H
#define TLG_GAME_AI2VOLUMEENTITY_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the class of the objects the array at +0x258 of
 * Ai2VolumeEntity holds, over the root (not traced). The array at +0x240
 * holds plain references to the root: the destructor tears it down through
 * the shared 0x134f620 (tlg_game_object0134f620.h), where the one at +0x258,
 * an instantiation of its own, is inlined */
class Item016a80b0_258 : public Object016b9108 /* derived name */
{
};

/* derived name: the locked array of a volume entity's volumes: the shared
 * array (its destructor 0x134f620 is the holder's) with the entering of a
 * volume, whose references are all raised in line (0x2af443, 0x2af544) */
class Volumes016a80b0 : public Array01343a80<Ref00503fb0<Object016b9108>> /* derived name */
{
  public:
    /* whether an element holds the volume (0x2af470) */
    bool contains(const AtomicRef0045c470<Object016b9108> &volume) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (data[i].get() == volume.get())
                return true;
        return false;
    }

    /* a reference to the volume appended unless an element holds the volume,
     * the block grown through the owner its header names (0x2af45b to
     * 0x2af552), as Array05943280's pushUnique() does */
    void pushUnique(AtomicRef0045c470<Object016b9108> volume) /* derived name */
    {
        if (contains(volume))
            return;
        unsigned index = count++;
        if (count > capacity)
            growOwned(count);
        new (&data[index]) Ref00503fb0<Object016b9108>(volume.get());
    }
};

/* the entity of the type at 0x57cb848 (registered "Ai2VolumeEntity", its
 * record stored at 0x23b92e), 0x270 bytes (`mov edi, 0x270` before operator
 * new in its creator FUN_002bfc20), derived from Object016b85e0 (the
 * constructor calls 0xc55320 first). The vtable at 0x16a80b0
 * (config/vtables.derived.base.txt) is stored by the constructor
 * FUN_002bfd90 (leaf_002bfd90.cpp) and the complete destructor FUN_002bff40
 * (leaf_002bff40.cpp, the class's key function, so that file emits the
 * vtable), which empties the reference and the two arrays, then the
 * members' destructors run last first and the base's as a tail call;
 * FUN_002c0400, slot 1, is the deleting one. The volumes are
 * Object016a7ea8s (tlg_game_object016a7ea8.h): their slots 7 and 8 enter
 * them and take them out, and FUN_002d9720 reads their mode, name and paths
 * through FUN_002c0550. */
class Ai2VolumeEntity : public Object016b85e0
{
  public:
    Ai2VolumeEntity(const Name &name); /* 0x2bfd90, its row named after it (D15) */
    virtual ~Ai2VolumeEntity();

    /* the number of volumes, read under the array's lock */
    int FUN_002c0420(); /* derived name */

    /* the volume at `index`, read under the array's lock; null past the count */
    Object016b9108 *FUN_002c0550(int index); /* derived name */

    /* a volume entered once in the volumes under the array's lock (0x2af372
     * to 0x2af5c0 in FUN_002af320, its one caller, which holds it in line):
     * the counterpart of FUN_002c0750 */
    void addVolume(Object016b9108 *volume) /* derived name */
    {
        Ai2VolumeObject.lock.lock();
        Ai2VolumeObject.pushUnique(AtomicRef0045c470<Object016b9108>(volume));
        Ai2VolumeObject.lock.unlock();
    }

    /* the first element that holds the volume taken out under the array's lock */
    void FUN_002c0750(Object016b9108 *volume); /* derived name */

  private:
    /* +0x238: set by compare-and-swap to the object the constructor makes */
    AtomicRef0045c470<Object016b9108> Ai2VolumeSensors;
    Volumes016a80b0 Ai2VolumeObject;                                     /* +0x240 */
    Array01343a80<Ref00503fb0<Item016a80b0_258>> Ai2PathSpaceCheckParam; /* +0x258 */
};

#endif
