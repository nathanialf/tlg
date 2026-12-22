/* src/include/tlg_game_counted00969010.h: the class of the objects the
 * append FUN_00969010 takes references to, and the record that holds the
 * array (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_COUNTED00969010_H
#define TLG_GAME_COUNTED00969010_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: a counted object made by slot 9 of the objects
 * FUN_00963120 to FUN_00964020 hold: the count at +0x8 and nothing else that
 * they all share (FUN_00963830's has a base at +0x20, 0x9628d1). The array of
 * references to it has its append as a function of its own in the
 * executable, FUN_00969010 (leaf_00969010.cpp), called from 11 sites in 6
 * functions. */
struct Counted00969010 : Counted00c14bc0 {}; /* derived name */

typedef Array05943280<Ref00503fb0<Counted00969010>> Array00969010; /* derived name */

/* derived names: the bases a made object has behind the counted one, each
 * a vtable pointer as far as the functions show, named for the array of the
 * record, of its owner or of the renderable a pointer to it goes in: the
 * record's +0x60, +0x78, +0x90 and +0xb0, the owner's +0xa8, the
 * renderable's +0x180 and +0x198; and three the owner keeps a pointer to
 * each, at +0x98 (its slot 1 answers an int), +0xa0 and +0xd8. Their other
 * slots are not traced. */
struct Part00969010_60 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00969010_78 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00969010_90 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00969010_b0 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00963260_30 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
    virtual int slot1();  /* derived name */
};

struct Part00961d90_a0 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00961d90_a8 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00961d90_d8 {  /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00961d90_180 { /* derived name */
    virtual void slot0(); /* derived name; not traced */
};

struct Part00961d90_198 { /* derived name */
    virtual void slot0(); /* derived name; not traced */

    int unknown8; /* +0x8: the renderable's +0x1f0 (FUN_00961d90) */
};

/* derived names: what the counted object is followed by, up to the first
 * base of the made ones: not traced */
struct Head00969010 : Counted00969010 { /* derived name */
    u8 unknownc[0x1c];
};

struct Unknown00961d90 { /* derived name */
    u8 unknown0[8];
};

/* derived names: the renderable FUN_00963d70 has made ("ParticleRenderable"
 * and its bases, regs FUN_0092ddb0 0x9398e5 and 0x93a2d5: "ParticleRenderExt"
 * is 0x120 bytes and "TricoParticleRenderableObject" over it 0x210): the
 * bases from +0x120 and the arrays of the parts that take part in its draw */
struct Head00963d70 : Counted00969010 { /* derived name */
    u8 unknownc[0x114];
};

struct Made00963d70 : Head00963d70,
                      Part00961d90_180,
                      Part00969010_b0,
                      Part00961d90_198 { /* derived name */
    u8 unknown140[0x40];
    Array05943280<Part00961d90_180 *> parts180; /* +0x180 */
    Array05943280<Part00961d90_198 *> parts198; /* +0x198 */
    u8 unknown1b0[0x40];
    int unknown1f0; /* +0x1f0 */
};

struct Made00963120 : Head00969010, Part00961d90_198 {}; /* derived name */

/* derived names: FUN_00963260's, with an array of its own */
struct Made00963260 : Head00969010,
                      Part00961d90_180,
                      Part00963260_30,
                      Part00969010_60,
                      Part00969010_78 { /* derived name */
    u8 unknown48[0x40];
    Array05943280<Part00969010_90 *> parts88; /* +0x88 */
};

/* derived names: FUN_00963830's: its base at +0x20 */
struct Head00963830 : Counted00969010 { /* derived name */
    u8 unknownc[0x14];
};

struct Made00963830 : Head00963830, Part00961d90_180 {}; /* derived name */

struct Made00963950 : Head00969010,
                      Part00969010_60,
                      Unknown00961d90,
                      Part00961d90_180,
                      Part00969010_90,
                      Part00961d90_a8,
                      Part00969010_b0,
                      Part00961d90_198 {}; /* derived name */

struct Made00963610 : Head00969010,
                      Part00961d90_180,
                      Part00961d90_a0,
                      Part00969010_60 {}; /* derived name */

struct Made00964020 : Head00969010,
                      Part00969010_90,
                      Part00961d90_d8,
                      Part00961d90_180 {}; /* derived name */

/* derived names: what slot 9 of the holder's swing set at +0x90 makes
 * (FUN_009643f0 and FUN_009668e0, 0x966d7a), handed to every array */
struct Made00b3de50 : Head00969010,
                      Part00969010_60,
                      Unknown00961d90,
                      Part00961d90_180,
                      Part00969010_90,
                      Part00969010_b0,
                      Part00961d90_198 {}; /* derived name */

/* derived names: what the record's first member points to, one of the
 * 0x100-byte entries of a "ParticleInstanceSet" (FUN_0092cec0 constructs it,
 * its class Object016b0ea0 of leaf_0092d1a0.cpp), as the functions that fill
 * the record and FUN_00961d90 read it */
struct Owner00963120 { /* derived name */
    u8 unknown0[8];
    void *unknown8; /* +0x8 */
    u8 unknown10[8];
    int unknown18; /* +0x18: FUN_00963260 stores a made object's answer */
    u8 unknown1c[8];
    int flags24; /* +0x24: FUN_00963260 stores the holder's flags */
    u8 unknown28[8];
    char *unknown30;                        /* +0x30: FUN_00963260 hands on its +0x190 too */
    void *unknown38;                        /* +0x38 */
    Ref00503fb0<Made00963d70> renderable40; /* +0x40 */
    Array00969010 objects48;                /* +0x48 */
    u8 unknown60[8];
    Array05943280<Part00969010_60 *> parts68; /* +0x68 */
    Array05943280<Part00969010_78 *> parts80; /* +0x80 */
    Part00963260_30 *part98;                  /* +0x98 */
    Part00961d90_a0 *parta0;                  /* +0xa0 */
    Array05943280<Part00961d90_a8 *> partsa8; /* +0xa8 */
    Array05943280<Part00969010_b0 *> partsc0; /* +0xc0 */
    Part00961d90_d8 *partd8;                  /* +0xd8 */
};

/* derived names: the record FUN_00963120 to FUN_00964020 fill, each from
 * one of the holder's objects: the object each one makes is kept at its
 * own offset, a reference to it appended to the array at +0x30 and, for
 * some, a pointer to one of its bases to the arrays at +0x60, +0x78,
 * +0x90 and +0xb0. Offsets and widths from the six functions' loads and stores. */
struct Record00963120 {                       /* derived name */
    Owner00963120 *owner;                     /* +0x0 */
    void *unknown8;                           /* +0x8 */
    Made00963d70 *made10;                     /* +0x10: FUN_00963d70's */
    Made00963120 *made18;                     /* +0x18: FUN_00963120's */
    Made00963260 *made20;                     /* +0x20: FUN_00963260's */
    Made00963830 *made28;                     /* +0x28: FUN_00963830's */
    Array00969010 objects;                    /* +0x30 */
    Array05943280<Made00963950 *> made48;     /* +0x48: FUN_00963950's */
    Array05943280<Part00969010_60 *> parts60; /* +0x60 */
    Array05943280<Part00969010_78 *> parts78; /* +0x78 */
    Array05943280<Part00969010_90 *> parts90; /* +0x90 */
    Made00963610 *madea8;                     /* +0xa8: FUN_00963610's */
    Array05943280<Part00969010_b0 *> partsb0; /* +0xb0 */
    Made00964020 *madec8;                     /* +0xc8: FUN_00964020's */
    Made00b3de50 *maded0;                     /* +0xd0: the swing set's */
};

/* derived names: one of the holder's objects, of the root class's, with
 * the function that makes the object at slot 9 of its vtable (`call [rax +
 * 0x48]`); slots 5 to 8 are not traced. Each kind takes its own
 * arguments. */
struct Maker00969010 : Object016b9108 { /* derived name */
    virtual void slot5();               /* derived name; not traced */
    virtual void slot6();               /* derived name; not traced */
    virtual void slot7();               /* derived name; not traced */
    virtual void slot8();               /* derived name; not traced */
};

/* derived names: the holder, as the six functions read it */
struct Holder00963120 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc: handed to the maker at +0x88 (FUN_00963d70) */
    u8 unknown10[0x30];
    Maker00969010 *maker40;                    /* +0x40 */
    Array05943280<Object016b9108 *> objects48; /* +0x48 */
    u8 unknown60[0x18];
    Maker00969010 *maker78;   /* +0x78 */
    Maker00969010 *maker80;   /* +0x80 */
    Maker00969010 *unknown88; /* +0x88: of the type at 0x5821200 (FUN_00963d70) */
    Object016b9108 *object90; /* +0x90 */
    Maker00969010 *maker98;   /* +0x98 */
    Maker00969010 *makera0;   /* +0xa0 */
    int flagsa8;              /* +0xa8 */
};

#endif
