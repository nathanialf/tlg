/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8650.h"

/* FUN_0032e7e0: the fields set in declaration order, the members made (the
 * 54 by FUN_013455b0, the array, the member at +0x2640), the constants
 * from +0x2740; then the array emptied with a capacity of 27 and the
 * member at +0x2640 reset again */
// NONMATCHING: equal in a mini (this unit, func_00503fb0.cpp, leaf_0139e0d0.cpp) but for the
// constants from +0x2740: SLP's 16-store chunks (SLPVectorizer.cpp:4024) over the unit-stage entry
// block. Here 7 simple stores precede +0x2740 (the vptr, +0x40, +0x88, +0xb0, +0x2610, +0x2628,
// +0x2630; the rest are memsets), so the first chunk ends at +0x2760 (+0x2740..+0x275c one ymm). The
// base's ends at +0x2758 (+0x2740 xmm, three scalars, then +0x275c and +0x277c as ymm): 9 before.
// Also +0x26f0 is `vmovups` there (its 20-byte zeroing has a lowest store aligned below 16). Next:
// which two zero stores stay out of the memsets (0x84, 0xe0 and 0x2700 lower the same either way).
Object016a8650::Object016a8650(const Name &name)
    : Object016b9108(name), unknown24(0), unknown28(0), unknown2c(0), unknown30(0), unknown34(0),
      unknown38(0), unknown3c(0), unknown40(-1.0f), unknown44(0), unknown48(0), unknown4c(0),
      unknown50(0.0f, 0.0f, 0.0f, 0.0f), unknown60(0.0f), unknown64(0), unknown68(0), unknown6c(0),
      unknown70(0), unknown74(0), unknown78(0), unknown7c(0), unknown80(0), unknown88(4.0f),
      unknown90(0.0f, 0.0f, 0.0f, 0.0f), unknownA0(0.0f, 0.0f, 0.0f, 0.0f), unknownB0(-1),
      unknownC0(0.0f, 0.0f, 0.0f, 0.0f), unknownD0(0.0f, 0.0f, 0.0f, 0.0f), unknownE0(0),
      unknown2610(0), unknown2630(0), unknown26f0(0.0f, 0.0f, 0.0f, 0.0f),
      unknown2710(0.0f, 0.0f, 0.0f, 0.0f), unknown2720(0.0f, 0.0f, 0.0f, 0.0f),
      unknown2730(0.0f, 0.0f, 0.0f, 0.0f), unknown2740(4.0f, 15.0f, 4.0f, 90.0f),
      unknown2750(90.0f), unknown2754(270.0f), unknown2758(4.0f), unknown275c(1.2f),
      unknown2760(2.0f), unknown2764(10.0f), unknown2768(3.5f), unknown276c(3.0f),
      unknown2770(3.5f), unknown2774(4.0f), reach2778{1.0f, 0.5f, 0.0f}, unknown2784(0.5f),
      unknown2788(2.5f), unknown278c(2.0f), unknown2790(0.5f), unknown2794(2.0f), unknown2798(2.5f),
      unknown279c(0.8f), unknown27a0(1.8f), unknown27a4(5.0f), unknown27a8(0), unknown27ac(3.0f)
{
    points2618.clear(27);
    member2640.reset();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base. FUN_0032f090, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8650::~Object016a8650() {}
