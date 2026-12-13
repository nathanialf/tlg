/* src/include/tlg_game_object016ae290.h: the class whose vtable is at 0x016ae290 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016AE290_H
#define TLG_GAME_OBJECT016AE290_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ae290
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00806650
 * and its destructor FUN_0080a370), derived from Object016b9108. The
 * destructor (the key function; FUN_0080a940 the deleting one) has an empty
 * body: its members are released last first, then the base's. The fields
 * are traced where it tears them down. */
/* derived names: the classes of the references at +0x50, +0x80 and +0x98,
 * each one no other array holds: their arrays' destructors are in line
 * here (cookbook 6801) */
struct Element0080a370a : Object016b9108 {};

struct Element0080a370b : Object016b9108 {};

struct Element0080a370c : Object016b9108 {};

class Object016ae290 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00806650 (DemoState, regs FUN_008068c0
     * 0x80a1bb: 0xf8 bytes): the names and values zero, the frames -1, the
     * arrays empty with their owner indices and locks, the camera's values
     * zero, the words at +0xdc and +0xe0 -1, the control flags 3 and the
     * whole frame -1 (one 16-byte store from 0x1537b20), the debug name
     * empty (0x806650 to 0x806884) */
    Object016ae290(const Name &name)
        : Object016b9108(name), transCond(0), timer(0.0f), startFrame(-1), endFrame(-1),
          cam_interpIn(0.0f), cam_interpOut(0.0f), cam_interpCam(0.0f), cam_interpType(0),
          cam_rodPitch(0.0f), cam_rodYaw(0.0f), cam_flags(0), cam_cancelFlags(0), unknowndc(-1),
          unknowne0(-1), ctrlFlags(3), wholeFrame(-1)
    {
    }

    virtual ~Object016ae290();

  private:
    Name stateName;                                         /* +0x24 */
    Name nextStateName;                                     /* +0x28 */
    Name regionName;                                        /* +0x2c */
    Name prevFunc;                                          /* +0x30 */
    Name postFunc;                                          /* +0x34 */
    Name transFunc;                                         /* +0x38 */
    int transCond;                                          /* +0x3c */
    float timer;                                            /* +0x40 */
    u32 startFrame;                                         /* +0x44 */
    u32 endFrame;                                           /* +0x48 */
    Array01343a80<Ref00503fb0<Element0080a370a>> objects50; /* +0x50: registered DemoObjAnim */
    Array01343a80<Ref00503fb0<Object016b9108>> objects68;   /* +0x68: registered DemoCharaAnim */
    Array01343a80<Ref00503fb0<Element0080a370b>> objects80; /* +0x80: registered DemoCamAnim */
    Array01343a80<Ref00503fb0<Element0080a370c>> objects98; /* +0x98: registered DemoLightAnim */
    float cam_interpIn;                                     /* +0xb0 */
    float cam_interpOut;                                    /* +0xb4 */
    float cam_interpCam;                                    /* +0xb8 */
    int cam_interpType;                                     /* +0xbc */
    float cam_rodPitch;                                     /* +0xc0 */
    float cam_rodYaw;                                       /* +0xc4 */
    u32 cam_flags;                                          /* +0xc8 */
    Name cam_parentName;                                    /* +0xcc */
    Name cam_callbackFunc;                                  /* +0xd0 */
    u32 cam_cancelFlags;                                    /* +0xd4 */
    Name cam_cancelFunc;                                    /* +0xd8 */
    int unknowndc;  /* +0xdc: -1 from the constructor; not traced */
    int unknowne0;  /* +0xe0: -1 from the constructor; not traced */
    u32 ctrlFlags;  /* +0xe4 */
    int wholeFrame; /* +0xe8 */
    u8 unknownec[0x4];
    Name dbgStateName; /* +0xf0 */
};

#endif
