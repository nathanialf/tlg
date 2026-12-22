/* src/include/tlg_game_object016c7560.h: the class whose vtable is at 0x16c7560
 * (game region; docs/TARGETS.md). Every name here is derived but the
 * registered ones. */
#ifndef TLG_GAME_OBJECT016C7560_H
#define TLG_GAME_OBJECT016C7560_H

#include "tlg_libc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16c7560
 * (config/vtables.derived.base.txt, stored by its constructor 0x33e000 and
 * FUN_0134cb30), registered "CondorAreaSearch" (regs FUN_002370b0 0x25b35c:
 * 0x1e0 bytes, parent Object): the area it searches (a CondorAreaInfo it
 * makes), what the last search found and the cells it went through. The
 * destructor's body is empty: the references and the arrays' blocks go. */
class Object016c7560 : public Object016b9108 /* derived name */
{
  public:
    /* 0x33e000 (leaf_0033e000.cpp) */
    Object016c7560(const Name &name);
    virtual ~Object016c7560();

  private:
    AtomicRef0045c470<Object016b9108> areaInfo; /* +0x28: registered "CondorAreaInfo" */
    int unknown30;                              /* +0x30 */
    int unknown34;                              /* +0x34 */
    int unknown38;                              /* +0x38 */
    int isNarrow;                               /* +0x3c: registered, as the next three */
    int isCharaInPillarArea;                    /* +0x40 */
    int isGoalInPillarArea;                     /* +0x44 */
    float charaSpaceRadius;                     /* +0x48 */
    u8 unknown4c[0x14];
    int unknown60; /* +0x60 */
    /* +0x64: whether a cell was gone through (FUN_0033eac0 clears them and
     * sets them by index) */
    bool visited[17 * 17];                       /* derived name */
    int debugType;                               /* +0x188: registered */
    AtomicRef0045c470<Object016b9108> entity190; /* +0x190: registered "Entity" */
    AtomicRef0045c470<Object016b9108> entity198; /* +0x198: registered "Entity" */
    int debugWidth;                              /* +0x1a0: registered, as the next two */
    int debugThr;                                /* +0x1a4 */
    int debugDisp;                               /* +0x1a8 */
    Array01343a80<int> values1b0;                /* +0x1b0: the elements' type is not traced */
    Array01343a80<int> values1c8;                /* +0x1c8: the same */
};

static_assert(sizeof(Object016c7560) == 0x1e0, "Object016c7560");

#endif
