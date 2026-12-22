/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016c1128.h"
#include "tlg_game_vector.h"
#include "tlg_game_fadeparam013f9ca0.h"
#include "tlg_game_clipposition01475660.h"

/* derived names: FUN_01067d40 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 11 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca27a[9];
extern const char D_15ca283[10];
extern const char D_15ca28d[10];
extern const char D_15ca367[8];
extern const char D_15caff8[15];
extern const char D_15cb04a[15];
extern const char D_15cb21f[8];
extern const char D_15cb254[8];
extern const char D_15cb266[10];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad0a40(D_15cb5dd, false);
Name D_5ad0a44(D_15cb5e6, false);
Name D_5ad08e0(D_15ca367, false);
Name D_5ad08e4(D_15ca27a, false);
Name D_5ad08e8(D_15ca283, false);
Name D_5ad08ec(D_15ca28d, false);
Name D_5ad08f0(D_15cb266, false);
Name D_5ad08f4(D_15cb04a, false);
Name D_5ad08f8(D_15caff8, false);
Name D_5ad08fc(D_15cb254, false);
Name D_5ad0900(D_15cb21f, false);

/* derived name: the name the object is made under (15 characters) */
extern const char D_15c6b1d[16];

/* derived name: the complete constructor (called by the factory
 * FUN_01064370): Object00c1b7f0's and the parts' constructors inlined, the
 * vptr, the fields after the parts, then the name set and the pointers
 * after it cleared. The clear of +0x194 to +0x1c7 (0x1064689, 0x1064691)
 * sits where the first part's Member010644d0 constructor, a call at the
 * unit stage, ended its scan. */
Object016c1128::Object016c1128(const Name &name) : Object00c1b7f0(name), unknown194(), unknown1c0(0)
{
    unknown1c8 = false;
    unknown1cc = -1;
    unknown1d0 = -1;
    active1d4 = 0;
    unknown1d8 = 0;
    name1c4 = Name(D_15c6b1d, false);
    registry = 0;
    unknown1f8 = 0;
    unknown200 = 0;
}

// NONMATCHING: 52/99, 340 bytes against 372: the type-0 cases 2 to 4 share
// their offset load and store in the build (`mov eax, [rcx+0x50]; jmp`), each
// keeps its own in the base, and the type-1 cases share only the store there
// (round 669D: the group as `groups + group` and writeParam's integer address
// put rax/rcx and the stores' operands as the base has them)
/* derived name: the records of one of the target's groups applied in order,
 * each into the target itself or into the owner's element it names */
void FUN_013f9ca0(ParamOwner013f9ca0 *owner, ParamTarget013f9ca0 *target,
                  int group) /* derived name */
{
    const ParamGroup013f9ca0 *records = target->groups + group;
    const int count = records->count;
    const ParamRecord013f9ca0 *next = records->records;
    for (int i = 0; i < count; ++i, ++next) {
        const ParamRecord013f9ca0 &record = *next;
        if (record.disabled != 0)
            continue;
        if (record.destination == 0) {
            writeParam(record, reinterpret_cast<u64>(target));
        } else if (record.destination == 1) {
            if (record.elementId) {
                ParamElement013f9ca0 *element = findParamElement(owner, record.elementId);
                if (element)
                    writeParam(record, reinterpret_cast<u64>(element));
            }
        }
    }
}

/* derived name: the applier this file's copy of FUN_013fa6f0 calls
 * (leaf_013f9e20.cpp): the owner, a mode (1 here), a key, the clip's
 * position, the weight */
void FUN_013f9e20(ClipOwner013f9e20 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 *position, float weight);

/* derived name: each clip of the list at its time, the time brought into
 * the clip's span (wrapped when it loops, else held at its ends), handed to
 * the applier with the weight; a clip without frames is handed as all zero */
void FUN_013fa6f0(ClipOwner013f9e20 *owner, const ClipList013fa6f0 *clips,
                  float weight) /* derived name */
{
    const int count = clips->count;
    for (int i = 0; i < count; ++i) {
        ClipPosition013fa6f0 position;
        const ClipEntry013fa6f0 &entry = clips->entries[i];
        placeClip(&position, entry.time, entry.clip);
        FUN_013f9e20(owner, 1, clipKey(clips->entries[i]), &position, weight);
    }
}
