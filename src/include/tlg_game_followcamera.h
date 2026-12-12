/* src/include/tlg_game_followcamera.h: FollowCamera (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_FOLLOWCAMERA_H
#define TLG_GAME_FOLLOWCAMERA_H

#include "tlg_game_node.h"
#include "tlg_game_object016c7d08.h"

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
    virtual void slot8(const Source0061aeb0 *source); /* FUN_0061c4b0; not traced */

    Ref00503fb0<Object016b9108> unknown60; /* +0x60: released by the destructor */
    u8 unknown68[0x28];
    float unknown90; /* +0x90: 1 from the constructor (0x61c29b); slot 7 sets it */
    u8 unknown94[0xc];
    float unknownA0; /* +0xa0: 3 from Init */
    float unknownA4; /* +0xa4: 0.5 from Init */
    float unknownA8; /* +0xa8: 180 from Init */
    int unknownAC;   /* +0xac */
    int unknownB0;   /* +0xb0 */
};

#endif
