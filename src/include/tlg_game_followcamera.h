/* src/include/tlg_game_followcamera.h: FollowCamera (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_FOLLOWCAMERA_H
#define TLG_GAME_FOLLOWCAMERA_H

#include "tlg_game_frame0063399a.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7d08.h"

/* leaf_00613130.cpp: the point the cameras look at, with an offset */
Float4A FUN_00613130(Cameras057c9390 *cameras, const Float4A &offset); /* derived name */

/* FollowCamera (the class's name from its messages "FollowCamera(%s)::Init"
 * and "FollowCamera(%s)::Term"; derived names otherwise), its vtable at
 * 0x16abf70 (config/vtables.derived.base.txt, stored by FUN_0061c160, whose
 * body inlines Init, and FUN_0061c330). The name at +0xc is the base's (the
 * root class's, through Object016c7d08: tlg_game_object016c7d08.h). The
 * destructor is the class's key function, so leaf_0061c420.cpp emits the
 * vtable. */
class FollowCamera : public Object016c7d08
{
  public:
    /* inlined into the creator FUN_0061c160 (leaf_0061c420.cpp, with Init):
     * the base built from the name with one, the reference and the 32 bytes
     * from +0x70 empty, the float at +0x90 one, then Init through the class's
     * own vtable (0x61c272 to 0x61c2f3) */
    FollowCamera(const Name &name) : Object016c7d08(name, 1)
    {
        Init();
    }

    /* FUN_0061c330: the Term message, then the reference at +0x60
     * released; FUN_0061c400, slot 1, is the deleting one */
    virtual ~FollowCamera();

    /* slot 5: FUN_0061c420: the entries (one, its record's value 2), the
     * floats at +0xa0 and the ints at +0xac set, then the Init message */
    virtual void Init();
    virtual void slot6(); /* FUN_0061c490: empty */

    /* FUN_0061c4a0, slot 7: the float at +0xa0 copied to +0x90; the source
     * is not read */
    virtual void slot7(const Source0061aeb0 *source);
    virtual void slot8(const Source0061aeb0 *source);  /* FUN_0061c4b0; not traced */
    virtual void slot10(const Source0061aeb0 *source); /* FUN_0061ca10 (func_0061cd20.cpp) */
    virtual void slot11(Object016b85e0 *node);         /* 0x1af750: empty */

    /* derived name: the point the camera follows, its target's own or the
     * cameras' without one (0x61ca36 to 0x61ca86 in slot 10, the call in
     * slot 8 at 0x61c512) */
    Float4A followed()
    {
        if (const Object016b85e0 *node = target.get())
            return Float4A(node->unknown1c0.x, node->unknown1c0.y, node->unknown1c0.z,
                           node->unknown1c0.w);
        return FUN_00613130(cameras(), Float4A(0.0f));
    }

    /* the names are the registration's (leaf_005fb1d0.cpp) but for the frame */
    Ref00503fb0<Object016b85e0> target; /* +0x60: released by the destructor */
    u8 unknown68[0x8];
    Frame0063399a frame70; /* +0x70: slot 8 adds to its angles (0x61c5ab, 0x61c5dc) */
    float distance;        /* +0xa0: 3 from Init */
    float offsetY;         /* +0xa4: 0.5 from Init: how far over the target the rod's root is */
    float keyRotSpd;       /* +0xa8: 180 from Init */
    int isPitchReverse;    /* +0xac */
    int isYawReverse;      /* +0xb0 */
};

#endif
