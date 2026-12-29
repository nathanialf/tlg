/* src/include/tlg_game_record057cb848.h: the record a node holds of the
 * type D_57cb848 points to (FUN_00c57870 finds it under an object's node
 * at +0x28): its entries at +0x258, each a name at +0x24 and a start at
 * +0x64 (FUN_00370e40), and the object that keeps its sensors at +0x238
 * (tlg_game_sensors002dab30.h; read by the impulse sensors' C functions,
 * the two "Ai2Volume" ones FUN_002c4210 and FUN_002c40a0, FUN_00301740 and
 * FUN_00471b70). Every name here is derived. */
#ifndef TLG_GAME_RECORD057CB848_H
#define TLG_GAME_RECORD057CB848_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_sensors002dab30.h"

/* derived names: one entry of the record: the name it is found by and the
 * index of the point a path made for it starts from (negative for the
 * first) */
struct Entry057cb848 /* derived name */
{
    u8 unknown0[0x24];
    Name name; /* +0x24 */
    u8 unknown28[0x4];
    float unknown2c; /* +0x2c: FUN_00370820 gives a path's points this and +0x30, each less +0x80 */
    float unknown30; /* +0x30 */
    float
        unknown34; /* +0x34: 1 more for one check of FUN_00334620's (0x334a14), put back behind it */
    float unknown38; /* +0x38 */
    float unknown3c; /* +0x3c: over 0, the first path's in place of +0x2c (0x370996) */
    float unknown40; /* +0x40: over 0, the first path's in place of +0x34 (0x370a2a) */
    u8 unknown44[0xc];
    /* +0x50: the "turn" entry's: set while a surface's width ahead is
     * under 5.4 (FUN_00307100) */
    int blocked; /* derived name */
    u8 unknown54[0x10];
    int start; /* +0x64 */
    u8 unknown68[0x18];
    float unknown80; /* +0x80 */
};

struct Record057cb848 : Object016b85e0 /* derived name */
{
    Sensors002dab30 *sensors; /* +0x238: "Ai2VolumeSensors" */
    /* +0x240: "Ai2VolumeObject": the volume objects under the entity, each
     * entered by its slot 8 (FUN_002af320) under the array's lock */
    Array01343a80<AtomicRef0045c470<Object016b9108>> volumeObjects;
    Array05943280<Entry057cb848 *> entries; /* +0x258 */

    /* the entry of a name, the first entry for a name it does not hold, none
     * when it holds none (0x370f48 to 0x370f83: the counter compared
     * unsigned and sign-extended at each step, `movsxd rsi, ecx` under `cmp
     * ecx, eax; jb`, the name on the left, `cmp r15d, [r14+0x24]`) */
    Entry057cb848 *entry(const Name &name) /* derived name */
    {
        for (unsigned i = 0; i < entries.size(); ++i)
            if (name == entries.at(i)->name)
                return entries.at(i);
        return entries.size() ? entries.at(0) : 0;
    }
};

static_assert(offsetof(Record057cb848, sensors) == 0x238 &&
                  offsetof(Record057cb848, volumeObjects) == 0x240 &&
                  offsetof(Record057cb848, entries) == 0x258,
              "Record057cb848");

extern const Type00503fb0 *D_57cb848; /* derived name: the record's type (leaf_002c4210.cpp) */

/* derived name: the record a node holds, the search's cursor its own
 * (cleared after the node is read: 0x307182, 0x3017a4) */
inline Record057cb848 *recordOf(Object016b85e0 *node) /* derived name */
{
    int cursor = 0;
    return static_cast<Record057cb848 *>(FUN_00c57870(node, D_57cb848, &cursor));
}

#endif
