/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0042e5e0: equal in its probe (c1066/p42e.sh) but for the register pair of the entries1820 teardown loop: the base holds the array pointer in rdx and the index in ecx (`mov rdx, [r15+0x1820]; mov ecx, ebx` at 0x42ecc0), the compiled form the reverse; 1185/1193, same size. */
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016a9a38.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: the types of the four objects the constructor makes (the
 * record read for each, `mov rsi, [0x57d5610]` at 0x42e0e0 and on; the one
 * at +0x438 is Ai2ApproachData's, tlg_game_object016b2930.h) */
extern Type00503fb0 *D_57d5610; /* derived name */
extern Type00503fb0 *D_57d5618; /* derived name */
extern Type00503fb0 *D_57d7eb0; /* derived name */

/* FUN_0042dd90, the constructor: SimpleAi2Ext's, the members set, then
 * the kind 5, the references at +0x340 and +0x348 made (FUN_00cbc5a0, mode
 * 1), the four objects from +0x370 made, the references at +0x438 and +0x350
 * made, the one at +0x390 emptied, three fields cleared and slot 9 run */
Object016a9a38::Object016a9a38(const Name &name)
    : SimpleAi2Ext(name), object370(0), unknown3a0(0), unknownd80(0x40), unknownd84(8),
      unknown5c0(0), unknown5c4(0), unknown5c8(0), unknown5d0(0.0f, 0.0f, 0.0f, 0.0f)
{
    charaType = 5;
    reference340.set(FUN_00cbc5a0(D_5945a38, D_57d5610, Name(), 1));
    reference348.set(FUN_00cbc5a0(D_5945a38, D_57d5618, Name(), 1));
    object370 = new Object00abf490(this);
    object378 = new Object00abc3b0(this);
    object380 = new Part016a9a38_380;
    object388 = new Part016a9a38_388;
    reference438.set(FUN_00cbc5a0(D_5945a38, D_5828c68, Name(), 1));
    reference350.set(FUN_00cbc5a0(D_5945a38, D_57d7eb0, Name(), 1));
    reference390.clear();
    unknown3a8 = 0;
    object370->flag80 = 1;
    unknownd68 = 0;
    unknown15f0 = 0;
    reset();
}

/* FUN_0042e5e0, the complete destructor (tlg_game_object016a9a38.h): the
 * references at +0x350, +0x438 and +0x390 emptied by exchange, the objects
 * at +0x388, +0x380, +0x378 and +0x370 deleted, the references at +0x340
 * and +0x348 emptied by exchange; then the members released, the last
 * first, and SimpleAi2Ext's destructor (0x42ca10). FUN_0042f930, slot 1,
 * is the deleting one. */
Object016a9a38::~Object016a9a38()
{
    reference350.clear();
    reference438.clear();
    reference390.clear();
    delete object388;
    delete object380;
    delete object378;
    delete object370;
    reference340.clear();
    reference348.clear();
}

/* the second point by value: its three lanes are loaded ahead of the first one's (0x43cdc4 to
 * 0x43cddb, 0x43cf84 to 0x43cf9b). The base holds no copy of it out of line, and standsBy()'s other
 * two sites have the point in registers from above their loops (0x44a8c3, 0x452044): they show
 * nothing for or against. Not excluded: a copy of the point made in standsBy() */
static inline float distance(const Float4A &a, Float4A b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* The base holds it at no address: its link took it in line in FUN_0043c7b0 (0x43cda1 to 0x43ce96,
 * 0x43cf60 to 0x43d056, where the infinity and the answer go on through one merge), FUN_004477a0
 * (0x44a8a3 to 0x44a9a0) and FUN_0044f9e0 (0x452022 on, with a radius of its own) */
bool SimpleSoldierAi2Ext::standsBy(const Float4A &point, float radius,
                                   float *length) const /* derived name */
{
    const Float4A &last = history.size() ? history.at(history.size() - 1) : pos;
    if (distance(last, point) <= radius) {
        *length = distance(pos, point);
        return true;
    }
    *length = HUGE_VALF;
    return false;
}

/* the state (+0x48 of the part) to go to: in the modes other than 7 only 3, once the time at +0x2c
 * is above 4. The base holds it at no address: its link took it in line in FUN_00463a90
 * (0x464895 to 0x46499b), its one caller, whose unit had compiled a call: the part's state and the
 * far limit are read again behind it (0x46489c, 0x464a09) */
int SimpleSoldierAi2Ext::nextCondorState(const Part016a9a38_388 *part,
                                         bool noticed) const /* derived name */
{
    const int state = part->unknown48;
    const State00abf750 *mode = modes->mode;
    if (mode && mode->kind == 7) {
        if (unknown368 != 9) {
            if (part->unknown2c > 4.0f)
                return 3;
            if (unknown499)
                return 1;
            if (state390 && state390->unknown3a)
                return 1;
            if (unknown368 != 10 && noticed)
                return 1;
            int next = state;
            switch (state) {
            case 0:
                if (part->unknown24 > 4.0f)
                    next = 1;
                else if (part->unknown28 > 7.0f)
                    next = 2;
                break;
            case 1:
                if (part->unknown24 < 0.0f || part->unknown50 > 8.0f)
                    next = 0;
                break;
            case 3:
                next = 0;
                break;
            default:
                if (part->unknown28 <= 2.0f)
                    next = 0;
                break;
            }
            return next;
        }
    } else if (part->unknown2c > 4.0f) {
        return 3;
    }
    return 0;
}
