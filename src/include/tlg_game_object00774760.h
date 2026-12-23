/* derived names: the object the overrides of slot 6 of the classes over
 * the vtable at 0x16acd78 (Object00774560) set, as their bodies read it:
 * slot 6's own body (FUN_00774760, func_00775420.cpp) and the overrides
 * that call it. Class and fields unknown; the fields' meaning is not
 * traced. */
#ifndef TLG_GAME_OBJECT00774760_H
#define TLG_GAME_OBJECT00774760_H

#include "tlg_game_object00774560.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the object at +0x58 of the argument: an int at +0x13c
 * tested by Object016ad480's slot 6 (FUN_00785d40) */
struct Mode00785d40 { /* derived name */
    u8 unknown0[0x13c];
    int unknown13c; /* +0x13c */
    /* +0x140, +0x144: the two scales Object016ad9f8's slot 6 takes when its
     * own is below zero (FUN_0079cbe0) */
    float unknown140;
    float unknown144;
};

struct Start00774760 { /* derived name */
    u8 unknown0[0x8];
    float length; /* +0x8 */
    u8 unknownc[0x24];
    Object016b85e0 *node30; /* +0x30: its mover read by FUN_0079cbe0 */
    u8 unknown38[0x20];
    Mode00785d40 *unknown58; /* +0x58 */
    u8 unknown60[0x70];
    Quaternion rotationd0; /* +0xd0: a rotation (FUN_00778370) */
    Float4A unknowne0;     /* +0xe0: a point, copied by FUN_00799ae0 */
    u8 unknownf0[0x10];
    Float4A unknown100; /* +0x100: a velocity, copied by FUN_0079cbe0 */
};

/* derived names: the body at +0x68 as the overrides of slot 6 read it */
struct Body00774760 { /* derived name */
    u8 unknown0[0x678];
    int unknown678; /* +0x678 */
    u8 unknown67c[0x45d];
    u8 unknownad9; /* +0xad9: its bit 2 read by FUN_00785d40 */
    u8 unknownada[0x1e];
    int unknownaf8; /* +0xaf8 */
    int unknownafc; /* +0xafc */
    int unknownb00; /* +0xb00 */
    u8 unknownb04[0x4];
    int unknownb08; /* +0xb08 */
    int unknownb0c; /* +0xb0c */
    u8 unknownb10[0xf0];
    State00774760 *unknownc00; /* +0xc00 */
    u8 unknownc08[0x48];
    Float4A unknownc50; /* +0xc50 */
    u8 unknownc60[0xfb8];
    int unknown1c18; /* +0x1c18: a mode: 3 to 8 read by FUN_00785d40 */
    u8 unknown1c1c[0x504];
    Float4A unknown2120; /* +0x2120 */
    u8 unknown2130[0x198];
    int unknown22c8; /* +0x22c8 */
    u8 unknown22cc[0x165c];
    int unknown3928; /* +0x3928 */
    u8 unknown392c[0x1dd4];
    /* +0x5700: a direction, four floats read whole without the vector's
     * alignment (`vmovdqu` at 0x77c001, FUN_0077bec0) */
    Float4 unknown5700;
};

/* The object's own vtable is read by FUN_0077bec0 (slot 22, `call
 * [rax+0xb0]` at 0x77bfef); the slots as Object00774560 names them. */
struct Object00774760 : public Object016b9108 {    /* derived name */
    virtual void slot5();                          /* derived name */
    virtual void slot6();                          /* derived name */
    virtual void slot7(Pose0077bac0 *pose);        /* derived name */
    virtual void slot8();                          /* derived name */
    virtual void slot9();                          /* derived name */
    virtual void slot10();                         /* derived name */
    virtual void slot11();                         /* derived name */
    virtual void slot12();                         /* derived name */
    virtual void slot13();                         /* derived name */
    virtual void slot14(Pose0077bac0 *pose);       /* derived name */
    virtual void slot15();                         /* derived name */
    virtual void slot16();                         /* derived name */
    virtual void slot17(Context0079c700 *context); /* derived name */
    virtual void slot18();                         /* derived name */
    virtual void slot19(Pose0077bac0 *pose);       /* derived name */
    virtual int slot20(const Float4A &rotation, const Vector0077bac0 &point, const Float4A &offset,
                       int unknown, int flag); /* derived name */
    virtual int slot21(const Source00774b50 *source, const Vector0077bac0 &point,
                       int flag); /* derived name */
    virtual int slot22();         /* derived name; 1 in the base's */

    Block00774760 unknown24; /* +0x24 */
    u8 unknown64[0x4];
    Body00774760 *unknown68;   /* +0x68 */
    Object0136b6f0 *unknown70; /* +0x70 */
    int unknown78;             /* +0x78 */
    float unknown7c;           /* +0x7c */
    float length;              /* +0x80 */
    float unknown84;           /* +0x84 */
    float unknown88;           /* +0x88 */
    int unknown8c;             /* +0x8c */
    int unknown90;             /* +0x90 */
    int unknown94;             /* +0x94 */
    u8 unknown98[0x8];
    Float4A rotation;  /* +0xa0 */
    Float4A unknownb0; /* +0xb0 */
    Float4A unknownc0; /* +0xc0 */
    u8 unknownd0[0x24];
    int unknownf4;   /* +0xf4 */
    float unknownf8; /* +0xf8 */
};

/* the body of slot 6 of the vtable at 0x16acd78 (func_00775420.cpp) */
void FUN_00774760(Object00774760 *self, const Start00774760 *start); /* derived name */

#endif
