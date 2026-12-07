/* src/include/tlg_game_sensors002dab30.h: the object that keeps the impulse
 * sensors of a record (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_SENSORS002DAB30_H
#define TLG_GAME_SENSORS002DAB30_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7ff8.h"
#include "tlg_game_object05945a38.h"

/* derived names: the object at +0x238 of the record the script C function
 * "Ai2ImpulseSensorDelete" finds (leaf_002dab30.cpp): its sensors
 * (Object016a7ff8, the class FUN_002bc7f0 takes) are counted references (AtomicRef0045c470: FUN_002da330 assigns one from an element, the element read again at each attempt, 0x2da647) in
 * the array at +0x140 (`cmp dword [r13+0x148], r14d` at 0x2da224, the
 * element released at 0x2da284); the ones taken out are kept, once each, in
 * the array at +0x328 (FUN_002db990 at 0x2da26c). The fields between are
 * not traced. */
struct Record057cb848; /* derived name; tlg_game_record057cb848.h */

/* the same object is the class at 0x16a8110 (tlg_game_object016a8110.h:
 * slot 10 its own, arrays at +0x140, +0x328 and +0x340, FUN_002c1f50 its
 * own); the two models are not merged yet (notes, round 1455B) */
class Sensors002dab30 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */
    virtual void slot8(); /* derived name; not traced */
    virtual void slot9(); /* derived name; not traced */
    /* given an object and the record that holds this (FUN_002c4210, `call
     * qword [rax+0x50]`); not traced */
    virtual void slot10(Object016b9108 *object, Record057cb848 *record); /* derived name */

    u8 unknown8[0x28];
    /* +0x30: names (Object016c7cb8's names30 in the other model); the
     * owner's slot 8 (FUN_002c4300) adds a volume's component's name to it
     * through the record, unless it is there */
    Array05943280<Name> names30;
    u8 unknown48[0xd4];
    /* +0x11c to +0x128: set by "Ai2VolumePrepareRestart" (FUN_002c40a0):
     * 1 at +0x120, 10 at +0x128, +0x11c to whether its second argument is
     * not 0 (0 without one) */
    int unknown11c; /* +0x11c */
    int unknown120; /* +0x120 */
    u8 unknown124[4];
    int unknown128; /* +0x128 */
    u8 unknown12c[0x14];
    Array05943280<AtomicRef0045c470<Object016a7ff8>> sensors; /* +0x140 */
    u8 unknown158[0x1d0];
    Array05943280<AtomicRef0045c470<Object016a7ff8>> removed328; /* +0x328 */
    /* +0x340: the objects a sensor held at its +0x30, kept once each when
     * the sensor is taken out (FUN_002d9fd0: the elements compared, then
     * the block grown through the owner its header names, 0x2da0ae) */
    Array05943280<Ref00503fb0<Object016b9108>> pool340; /* derived name */

    /* whether one of the sensors is over `target` (the loop at 0x2da5f0:
     * the array read at the object's own +0x140 and +0x148, its address
     * formed only where the new sensor is kept, 0x2da995 and 0x2da9f6) */
    inline bool has(const Object016b9108 *target) const; /* derived name */

    /* a sensor to use, stopped: the first of the ones taken out, which
     * leaves that array (0x2da620 to 0x2da8ae), else a new one of the type
     * D_57cb838 points to under the empty name. The reference that held it
     * ends here (0x2da8c1) */
    inline AtomicRef0045c470<Object016a7ff8> take(); /* derived name */

    /* a sensor over `target` set up (FUN_002bca80) and kept, unless one of
     * the sensors is over it already */
    inline void add(Object016b9108 *object, Object016b9108 *target, float unknown1, float unknown2,
                    const Name &name1, const Name &name2); /* derived name */
};

static_assert(offsetof(Sensors002dab30, names30) == 0x30 &&
                  offsetof(Sensors002dab30, unknown11c) == 0x11c &&
                  offsetof(Sensors002dab30, unknown128) == 0x128 &&
                  offsetof(Sensors002dab30, sensors) == 0x140 &&
                  offsetof(Sensors002dab30, removed328) == 0x328,
              "Sensors002dab30");

/* derived name: the type of a sensor (`mov rsi, [0x57cb838]` at 0x2da709) */
extern Type00503fb0 *D_57cb838;

void FUN_002d9fd0(Sensors002dab30 *sensors,
                  Object016a7ff8 *sensor);              /* derived name; leaf_002d9fd0.cpp */
void FUN_002bc7f0(Object016a7ff8 *object);              /* derived name; not traced */
void FUN_002da210(Sensors002dab30 *sensors, int index); /* derived name */

/* derived name: sets the sensor up over `target` for `object` (it stops it
 * first, 0x2bcaaa; the names are read through their addresses, `cmp dword
 * [r15], 0` at 0x2bcac1); not traced otherwise */
void FUN_002bca80(Object016a7ff8 *sensor, Object016b9108 *object, Object016b9108 *target,
                  float unknown1, float unknown2, const Name *name1, const Name *name2);

/* derived name: a new sensor, the making as its own inline function (the
 * name's temporary ends inside it, as Value006910d0's, leaf_006910d0.cpp) */
inline Object016a7ff8 *makeSensor002dab30()
{
    return static_cast<Object016a7ff8 *>(FUN_00cbc5a0(D_5945a38, D_57cb838, Name(), 0));
}

inline AtomicRef0045c470<Object016a7ff8> Sensors002dab30::take()
{
    AtomicRef0045c470<Object016a7ff8> sensor;
    if (removed328.size()) {
        sensor = removed328.at(0);
        removed328.removeAt(0);
    } else {
        sensor.set(makeSensor002dab30());
    }
    FUN_002bc7f0(sensor.get());
    return sensor;
}

inline bool Sensors002dab30::has(const Object016b9108 *target) const
{
    for (unsigned i = 0; i < sensors.size(); ++i)
        if (sensors.at(i).get()->target() == target)
            return true;
    return false;
}

inline void Sensors002dab30::add(Object016b9108 *object, Object016b9108 *target, float unknown1,
                                 float unknown2, const Name &name1, const Name &name2)
{
    if (has(target))
        return;
    Object016a7ff8 *sensor = take().get();
    FUN_002bca80(sensor, object, target, unknown1, unknown2, &name1, &name2);
    sensors.addUnique(AtomicRef0045c470<Object016a7ff8>(sensor));
}

#endif
