/* src/include/tlg_game_constants01376390.h: the constant blocks a drawn
 * part's view holds at +0x5b0 (game region; docs/TARGETS.md). Every name is
 * derived: the executable is stripped and no string names them. */
#ifndef TLG_GAME_CONSTANTS01376390_H
#define TLG_GAME_CONSTANTS01376390_H

#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_jsunknown.h"

/* derived name: one block, its values and the buffer they go to
 * (FUN_01376390 makes each buffer when it is missing, of the values' size:
 * 96 bytes at +0x10, 144 at +0x80, 48 at +0x120, 80 at +0x160 and 48 at
 * +0x1c0). A writer fills the values in place and hands them back whole:
 * their first 16 bytes are read and written again at the same address
 * (0x138060d, 0x1380959, 0x13765fe). */
template <class T> struct ConstantBlock01376390 {
    T values;
    JsUnknown *buffer;

    void set(const T &from) /* derived name */
    {
        values = from;
    }
};

/* derived name: the first block's values, assigned one by one */
struct SurfaceValues01376390 {
    Float4A color;     /* +0x0 */
    Float4 lanes;      /* +0x10 */
    Float4A vector20;  /* +0x20 */
    Float4A vector30;  /* +0x30 */
    Float4 parameters; /* +0x40: z is the decayApply FUN_01376390 copies */
    Float4A vector50;  /* +0x50 */

    SurfaceValues01376390 &operator=(const SurfaceValues01376390 &o)
    {
        color = o.color;
        lanes = o.lanes;
        vector20 = o.vector20;
        vector30 = o.vector30;
        parameters = o.parameters;
        vector50 = o.vector50;
        return *this;
    }
};

/* derived names: the fourth block's first four ints */
struct FrameCounts01376390 {
    unsigned count;
    int frames; /* +0x4 */
    int index;  /* +0x8 */
    int unknownc;
};

/* derived name: the fourth block's values, an animated texture's
 * (FUN_01396e90), assigned one by one: its first 16 bytes are written back
 * with the alignment of an int (`vmovups` at 0x1396fc6) */
struct FrameValues01376390 {
    FrameCounts01376390 counts; /* +0x0 */
    Float4A vector;             /* +0x10 */
    Float4 vector20;            /* +0x20 */
    Float4 vector30;            /* +0x30 */
    Float4 vector40;            /* +0x40 */

    FrameValues01376390 &operator=(const FrameValues01376390 &o)
    {
        counts = o.counts;
        vector = o.vector;
        vector20 = o.vector20;
        vector30 = o.vector30;
        vector40 = o.vector40;
        return *this;
    }
};

/* derived names: the fifth block's values, the motion of a part's points in
 * two layers, a pair for each in the first two vectors (FUN_01397b50 fills
 * both), assigned one by one: the third is copied alone (0x1397ffb) */
struct alignas(16) MotionValues01376390 {
    /* one layer: the second's pairs and the blend are zero */
    MotionValues01376390(float damping, float acceleration, float directionX, float directionY)
        : strength(damping, acceleration, 0.0f, 0.0f),
          direction(directionX, directionY, 0.0f, 0.0f), blend(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    MotionValues01376390 &operator=(const MotionValues01376390 &o)
    {
        strength = o.strength;
        direction = o.direction;
        blend = o.blend;
        return *this;
    }

    Float4 strength;  /* +0x0: a layer's damping and acceleration */
    Float4 direction; /* +0x10: a layer's direction of the acceleration */
    Float4 blend;     /* +0x20: x the blend of the two layers */
};

/* derived name: a block's values not read yet, by their size */
template <unsigned N> struct alignas(16) ConstantBytes01376390 {
    u8 bytes[N];
};

/* derived name: the five blocks and, after them, four marks that a block's
 * values have changed */
struct Constants01376390 {
    virtual ~Constants01376390(); /* the vtable at 0x16b9290 */

    u32 flags; /* +0x8 */
    u8 unknownc[4];
    ConstantBlock01376390<SurfaceValues01376390> surface;      /* +0x10 */
    ConstantBlock01376390<ConstantBytes01376390<144>> block80; /* +0x80 */
    ConstantBlock01376390<ConstantBytes01376390<48>> block120; /* +0x120 */
    ConstantBlock01376390<FrameValues01376390> frame;          /* +0x160 */
    ConstantBlock01376390<MotionValues01376390> motion;        /* +0x1c0 */
    int changed[4];                                            /* +0x200 */

    void setSurface(const SurfaceValues01376390 &values) /* derived name */
    {
        surface.set(values);
        changed[0] = 1;
    }

    void setFrame(const FrameValues01376390 &values) /* derived name */
    {
        frame.set(values);
        changed[3] = 1;
    }

    void setMotion(const MotionValues01376390 &values) /* derived name */
    {
        motion.set(values);
        changed[3] = 1;
    }
};

/* derived names: the view a part is drawn into, as far as FUN_013984e0
 * touches it: a plain view with its scale, and the view a part is given,
 * which adds the constant blocks */
struct View013984e0 {
    u8 unknown0[0xf0];
    Float4 scale; /* +0xf0 */
    u8 unknown100[0x5b0 - 0x100];
};

struct ConstantsView013984e0 : View013984e0 {
    Constants01376390 *constants; /* +0x5b0 */
};

/* derived name: the context a part's state is handed over with */
struct Context013984e0 {
    u8 unknown0[0x10];
    ConstantsView013984e0 *view; /* +0x10: may be null */
    u8 unknown18[4];
    int unknown1c; /* +0x1c: 2 when the part's flag at +0x98 is set, else 1 */
};

#endif
