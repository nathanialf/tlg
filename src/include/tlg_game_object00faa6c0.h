/* src/include/tlg_game_object00faa6c0.h: the object of slot 4 of the vtable
 * at 0x16d4130 (stored by FUN_00f9ab50) and what FUN_00faa6c0 is given
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00FAA6C0_H
#define TLG_GAME_OBJECT00FAA6C0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fademodel00f9ab50.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_plane00fbb4b0.h"
#include "tlg_game_step00fb5c50.h"

/* derived names: the classes of the vtables at 0x16d41d0, 0x16d4180 and
 * 0x16d4130 (all stored by FUN_00f9ab50), fading states of the unit's own
 * model: FUN_00fa5620 reads the first two's owner and model through the
 * base's members (0xfa5721, 0xfa5900) and keeps a float of theirs at +0x70 */
class PlaneState00fa5620 : public Object016d3ef8 /* derived name */
{
  public:
    /* the unit's own model (Object016c00e8::context) */
    FadeModel00f9ab50 *ownModel() const /* derived name */
    {
        return static_cast<FadeModel00f9ab50 *>(model);
    }
};

class Object00fa5620 : public PlaneState00fa5620 /* derived name */
{
  public:
    float unknown70; /* +0x70: eased toward what the planes are turned by (0xfa64e2) */
};

class Object00fa67e0 : public Object00fa5620 /* derived name: the class of 0x16d41d0 */
{
};

class Object00fa6a10 : public Object00fa5620 /* derived name: the class of 0x16d4180 */
{
};

class Object00faa6c0 : public PlaneState00fa5620 /* derived name: the class of 0x16d4130 */
{
};

/* derived name: fills the planes of the object over the argument, the info's
 * record of the index (0x140 bytes each) chosen by the fourth argument (0 from
 * FUN_00fa67e0, 1 from FUN_00fa6a10); 0x11bd bytes, func_00fba4b0.cpp */
void FUN_00fa5620(Object00fa5620 *self, StepContext00fb5c50 *argument,
                  Array01343a80<Plane00fbb4b0> *planes, int index); /* derived name */

void FUN_00fa67e0(Object00fa67e0 *self, StepContext00fb5c50 *argument); /* derived name */
void FUN_00fa6a10(Object00fa6a10 *self, StepContext00fb5c50 *argument); /* derived name */
void FUN_00faa6c0(Object00faa6c0 *self, StepContext00fb5c50 *argument); /* derived name */

#endif
