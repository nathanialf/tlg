/* src/include/tlg_game_fixcamera.h: FixCamera, a camera fixed at a point
 * (game region; docs/TARGETS.md). The class's name is from its messages
 * "FixCamera(%s)::Init" and "FixCamera(%s)::Term"; derived names otherwise.
 * Its vtable is at 0x16abef8 (config/vtables.derived.base.txt; stored by
 * FUN_0061ab50 and the destructors FUN_0061adc0 and FUN_0061ae10). Its base's
 * destructor FUN_00afd410 is Object016c7d08's (it stores the vtable at
 * 0x16c7d08, tlg_game_object016c7d08.h); the name at +0xc is the root
 * class's, released there. The destructor is the key function, so
 * leaf_0061ae60.cpp emits the vtable. FUN_0061ab50 allocates 0x160 bytes and
 * sets the fields from +0x80 (70 at +0x80, the two followers below from the
 * point with a rate of 1). */
#ifndef TLG_GAME_FIXCAMERA_H
#define TLG_GAME_FIXCAMERA_H

#include "tlg_game_fieldvector.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"

/* derived names: a value eased toward a target, 0x40 bytes: the value, the
 * target, a speed (cleared by a reset) and a rate (1 from the constructor) */
struct Follow0061bd60 { /* derived name */

    /* at rest at the value: the value and the target copied from it, no
     * speed, a rate of 1 (FixCamera's constructor, in FUN_0061ab50:
     * 0x61acfd..0x61ad35 and 0x61ad3f..0x61ad77) */
    Follow0061bd60(const Vector4 &at)
        : value(at), target(at), speed(0.0f, 0.0f, 0.0f, 0.0f), rate(1.0f)
    {
    }

    Float4A value;     /* +0x0 */
    Float4A target;    /* +0x10 */
    FieldVector speed; /* +0x20: stored unaligned by the constructor (0x61ad2d, 0x61ad6f) */
    float rate;        /* +0x30: 1 from the constructor; not traced */
    u8 unknown34[0xc];
};

/* derived names: what slots 7 and 10 of the vtable (FUN_0061aeb0,
 * FUN_0061bd60) are handed: a point at +0xf0, a rotation at +0x110, rows at
 * +0x120 and +0x140, and a float copied at +0x400 */
struct Source0061aeb0 { /* derived name */
    u8 unknown0[0xf0];
    Float4A position; /* +0xf0 */
    u8 unknown100[0x10];
    Float4A rotation;   /* +0x110 */
    Float4A unknown120; /* +0x120 */
    u8 unknown130[0x10];
    Float4A unknown140; /* +0x140 */
    u8 unknown150[0x2b0];
    float unknown400; /* +0x400: copied to the camera's +0x80 */
};

class FixCamera : public Object016c7d08
{
  public:
    /* defined in func_0061bfa0.cpp (its VECTOR_W is that file's) */
    FixCamera(const Name &name);

    virtual ~FixCamera();

    /* slot 5: FUN_0061ae60: the entries (26 of them, each record's value
     * 2), then the Init message; FUN_0061ab50 calls it directly too */
    virtual void Init();
    virtual void slot6(); /* FUN_0061aea0: empty */

    /* FUN_0061aeb0, slot 7: the source's row at +0x120 kept at +0x60, its
     * row at +0x140 through FUN_0134ab60 at +0x70 */
    virtual void slot7(const Source0061aeb0 *source);
    virtual void slot8(const Source0061aeb0 *source);  /* FUN_0061af10; not traced */
    virtual void slot10(const Source0061aeb0 *source); /* FUN_0061bd60 (func_0061bfa0.cpp) */
    virtual void slot11(Object016b85e0 *node);         /* FUN_0061bf20; not traced */

    /* the field names are the registration's ("FixCamera", 0x580f2d8,
     * FUN_005fb1d0 0x5ffd23: 0x160 bytes, parent "BaseCamera") */
    Float4A pos; /* +0x60: FUN_0061aeb0; the point (FUN_0061bd60) */
    Float4A rot; /* +0x70: FUN_0061aeb0; the angles (FUN_0061bd60) */
    float fov;   /* +0x80: 70 from the constructor */
    u8 unknown84[0xc];
    /* +0x90: its y is the height the target is raised by along y, its z the
     * distance the target is set back by along z (FUN_0061bd60) */
    Float4 targetOfs;        /* stored unaligned (`vmovups` at 0x61ac9b) */
    Object016b85e0 *target;  /* +0xa0: the record's +0x210 while bit 0 of flags is set */
    float moveSpd0;          /* +0xa8: 5 from the constructor (0x61b0a2) */
    float moveSpd1;          /* +0xac: 100 from the constructor (0x61b0b4) */
    float moveTime0;         /* +0xb0: 1 from the constructor (0x61b094) */
    float moveTime1;         /* +0xb4: 10 from the constructor (0x61b0ac) */
    float unknownb8;         /* +0xb8: a time, cleared and advanced (0x61b078, 0x61b08c) */
    float rotSpd;            /* +0xbc: 180 from the constructor (0x61b000) */
    float filterCheckRadius; /* +0xc0 */
    u32 filter;              /* +0xc4 */
    u32 flags;               /* +0xc8: bit 0: the target is followed (read whole at 0x61afda) */
    int controllerId;        /* +0xcc: an index (`movsxd rsi, [rbx+0xcc]` at 0x61b012) */
    float posOmega;          /* +0xd0 */
    float rotOmega;          /* +0xd4 */
    u8 unknownd8[0x8];
    Follow0061bd60 position; /* +0xe0 */
    Follow0061bd60 angles;   /* +0x120 */
};

#endif
