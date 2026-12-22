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
    /* inlined into the creator FUN_0061c160 (leaf_0061c420.cpp, with Init):
     * the base built from the name with one, the reference and the 32 bytes
     * from +0x70 empty, the float at +0x90 one, then Init through the class's
     * own vtable (0x61c272 to 0x61c2f3) */
    FollowCamera(const Name &name)
        : Object016c7d08(name, 1), unknown70(0.0f), unknown74(0.0f), unknown78(0.0f),
          unknown7c(0.0f), unknown80(0.0f, 0.0f, 0.0f, 0.0f), unknown90(1.0f)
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
    virtual void slot10(const Source0061aeb0 *source); /* FUN_0061ca10; not traced */
    virtual void slot11(Object016b85e0 *node);         /* 0x1af750: empty */

    Ref00503fb0<Object016b9108> unknown60; /* +0x60: released by the destructor */
    u8 unknown68[0x8];
    float unknown70;   /* +0x70: added to by slot 8 (0x61c5ab) */
    float unknown74;   /* +0x74: added to by slot 8 (0x61c5dc) */
    float unknown78;   /* +0x78 */
    float unknown7c;   /* +0x7c */
    Float4A unknown80; /* +0x80: a vector slot 8 stores whole (0x61c54d) */
    float unknown90;   /* +0x90: 1 from the constructor (0x61c29b); slot 7 sets it */
    u8 unknown94[0xc];
    float unknownA0; /* +0xa0: 3 from Init */
    float unknownA4; /* +0xa4: 0.5 from Init */
    float unknownA8; /* +0xa8: 180 from Init */
    int unknownAC;   /* +0xac */
    int unknownB0;   /* +0xb0 */
};

#endif
