/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern const char D_15a77d9[11];

/* derived name: the path's settings from a holder's record (FUN_00ab68f0); not traced */
void FUN_00ab5110(Object016ab1d8 *path, const u8 *record);

/* derived name: the record and the pointer a path reads while it is walked
 * for a holder (+0x258, +0x260) */
static inline void setSource(Object016ab1d8 *path, void *record, void *pointer)
{
    path->unknown258 = record;
    path->unknown260 = pointer;
}

/* derived name: the path walked along its points by `distance`, from the
 * tail from a copy of its start at +0x2d0 when `fromTail` is set, else from
 * a copy of +0x2e0, the flag handed to each step; 0 when the points end
 * first (as walkFromTail) */
static inline int walkFrom(Object016ab1d8 *path, float distance, int fromTail, int flag)
{
    int index = 0;
    Float4 direction(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4A &start = fromTail ? path->point2d0 : path->vector2e0;
    Float4 at(start.x, start.y, start.z, start.w);
    while (distance > 0.0f) {
        const float walked = FUN_0051b980(path, &at, fromTail, &index, &direction, flag);
        distance -= walked;
        if (walked == 0.0f)
            return 0;
    }
    return 1;
}

/* derived names: a script C function: a holder (D_5829020's type) and a
 * path (D_57dad78's) from its first two arguments, a distance (third), a
 * mode (fourth) and, when there are five, a flag (fifth). The path takes
 * the holder's record at +0x320 and its pointer at +0x430 while it is
 * walked by the distance (mode 1: from its start at +0x2d0, from the tail,
 * and turned (FUN_00517010) only when +0x330 is not above its length
 * ahead; otherwise from +0x2e0 and turned) and +0x3f0 is set; then the two
 * are cleared and FUN_00ab5110 is given the holder's record at +0x70. Pushes
 * a table holding, under the name at 0x15a77d9, whether +0x330 is above the
 * length ahead or the length behind below +0x334; 1 result. */
// NONMATCHING: 1268 bytes for 1202 in the mini pab68f0.sh (round 1466C, 2 compiles): the reads, the
// holder's record and pointer (pointer read first), the flag's phi and the distance read once before the
// mode test are the base's; left: the start copied as two quadwords and four dwords where the base moves
// it whole (`vmovups` from +0x2d0/+0x2e0, `vmovaps` to a 16-byte slot: the supervisor's open question on
// +0x2d0's alignment), the tail walk's end kept in al (`mov al, 1`, `test al, al`) with the turn's call
// shared by both modes in the base, and the state in r15 for r12 (the guard's register swapped)
int FUN_00ab68f0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *first = 0, *second = 0;
    ArgumentReader00c8c290 firstReader(state);
    FUN_00c8c290(&firstReader, &first);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    if (!first || !first->isKindOf(D_5829020) || !second || !second->isKindOf(D_57dad78))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(first);
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(second);
    setSource(path, holder->record320, holder->unknown430);
    float distance = 0.0f;
    ArgumentReader00c8c290 distanceReader(state, 2);
    FUN_00c8d380(&distanceReader, &distance);
    long mode = 0;
    ArgumentReader00c8c290 modeReader(state, 3);
    FUN_00c8d080(&modeReader, &mode);
    long value = 0;
    int flag = 0;
    if (count >= 5) {
        ArgumentReader00c8c290 flagReader(state, 4);
        FUN_00c8d080(&flagReader, &value);
        flag = (int)value;
    }
    path->unknown3f0 = 1;
    if (mode == 1) {
        if (walkFrom(path, distance, 1, flag) && !(path->unknown330 > path->length348))
            FUN_00517010(path, 0.0f, 0);
    } else if (walkFrom(path, distance, 0, flag)) {
        FUN_00517010(path, 0.0f, 0);
    }
    path->unknown3f0 = 0;
    setSource(path, 0, 0);
    FUN_00ab5110(path, holder->record70);
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_15a77d9, 10);
    pushNumber(state, path->unknown330 > path->length348 || path->length34c < path->unknown334
                          ? 1.0f
                          : 0.0f);
    setTable(state);
    return 1;
}
