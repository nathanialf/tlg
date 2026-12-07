/* src/include/tlg_game_command003e4440.h: the commands the script C
 * functions FUN_003e12d0 to FUN_003e38e0 make and append to their object's
 * list (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_COMMAND003E4440_H
#define TLG_GAME_COMMAND003E4440_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* derived names: a reader of one argument of the frame for the readers
 * below (as leaf_002c40a0.cpp's), its index the argument's offset from the
 * first less the count of arguments */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    /* a reader made with its words at +0x14 and +0x18 (FUN_00a9a4b0: the
     * (2, 0) qword stored before the index is worked out, 0xa9a51f) */
    ArgumentReader00c8c290(lua_State *state_, int argument, int unknown14_, int unknown18_)
        : state(state_), unknown8(0), unknown14(unknown14_), unknown18(unknown18_)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* the object the frame's first argument holds, read through FUN_00c8c290:
 * the pointer is a value from here on (FUN_00a089f0, FUN_00cf2930) */
inline Object016b9108 *objectArgument(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    return object;
}

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* the object the frame's first argument holds when it is a node of the type
 * D_5939080 points to (or one derived from it), else null: the reader lives
 * to the return, so the null object and the failed walk leave through one
 * block that ends its lifetime (`xor eax, eax; jmp` at 0x46d31d); the
 * caller converts it to the node after its own null test */
inline Object016b9108 *nodeArgument(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    return object;
}

/* the same for an object of the type a type variable points to (or one
 * derived from it), else null: as nodeArgument, the null object and the
 * failed walk leave through one block (`xor eax, eax; jmp` at 0x46e17d,
 * FUN_0046e0f0); the variable is taken by reference and read after the
 * argument (`mov rax, [D_57d4a68]` at 0x46e156, after the reader's call) */
inline Object016b9108 *objectArgument(lua_State *state,
                                      Type00503fb0 *const &type) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(type))
        return 0;
    return object;
}

void FUN_00c8edb0(ArgumentReader00c8c290 *reader, Float4A *vector); /* derived name */
void FUN_00c8d080(ArgumentReader00c8c290 *reader, long *value);     /* derived name */
void FUN_00c8d380(ArgumentReader00c8c290 *reader, float *value);    /* derived name */
void FUN_00c8c990(ArgumentReader00c8c290 *reader, s64 *value);      /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);      /* derived name */

/* derived names: the names of an enumeration's values as FUN_00c8c570 reads
 * them: slot 6 the value of a name (the tables of tlg_game_name.h hold
 * their find() there and an int at +0x8) */
class ValueNames00c8c570 /* derived name */
{
  public:
    virtual ~ValueNames00c8c570();
    virtual void unknown2();
    virtual const void *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;

    int unknown8; /* +0x8 */
};

/* derived name: reads the reader's argument as an int: a number truncated,
 * a boolean 1 or 0, or with value names a string's value */
void FUN_00c8c570(ArgumentReader00c8c290 *reader, int *value, ValueNames00c8c570 *names);

/* derived names: a command: a counted object that is not of the root class
 * (no call of the root's constructor; tlg_game_object016b9108.h's counted
 * base), with two members of its own stored before the vptr of the class
 * made (`mov dword [r14+0xc], 0x80000000; mov dword [r14+0x10], 0` at
 * 0x3e13cb, then `mov [r14], rax`): the word at +0xc is never read by the
 * makers, the int at +0x10 is the value each one reads last or third from
 * its arguments. Slot 3 is the command's own function (an empty body in
 * each class made here: FUN_003e3be0 and on). */
class Command003e4440 : public Counted00c14bc0 /* derived name */
{
  public:
    Command003e4440() : unknownc(0x80000000), unknown10(0) {}

    virtual void slot3(); /* derived name */

    unsigned unknownc; /* +0xc */
    int unknown10;     /* +0x10 */
};

/* derived names: the commands of the holder below: counted references,
 * appended by add() (FUN_003e4440), which takes its reference by value:
 * each maker passes a temporary it destroys after the call (`lea rsi,
 * [rbp-0xc8]` at 0x3e14b7, the release after it reading the count at the
 * command, `cmp dword [r14+8], 0xdeadc0de` at 0x3e14c6) */
class Commands003e4440 : public Array05943280<Ref00503fb0<Command003e4440>> /* derived name */
{
  public:
    void add(Ref00503fb0<Command003e4440> command); /* derived name */
};

/* derived names: the object a command is appended to, of the type the
 * pointer at 0x5829020 holds: its commands at +0x450; two pairs of lists of
 * names at +0x248 to +0x290, the animation states and their user data
 * (FUN_00a8ff30, "Ai2GetAnimStateTable", reads +0x248 and +0x278 or +0x260
 * and +0x290) */
class Holder003e4440 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x224];
    Array05943280<Name> animStates248;   /* +0x248 */
    Array05943280<Name> animStates260;   /* +0x260 */
    Array05943280<Name> animUserData278; /* +0x278 */
    Array05943280<Name> animUserData290; /* +0x290 */
    u8 unknown2a8[0x1a8];
    Commands003e4440 commands; /* +0x450 */
};

/* derived names: the object the pointer at 0x5938c40 holds, as the makers
 * read it: no command is made unless bit 3 at +0x6c of the object at +0xe8
 * is set and the int at +0x1f4 is not zero */
struct State003e4440 { /* derived name */
    u8 unknown0[0x6c];
    u8 flags6c; /* +0x6c */
};

struct Game003e4440 { /* derived name */
    u8 unknown0[0xe8];
    State003e4440 *unknowne8; /* +0xe8 */
    u8 unknownf0[0x104];
    int unknown1f4; /* +0x1f4 */
};

extern Game003e4440 *D_5938c40;
extern Type00503fb0 *D_5829020; /* derived name: the holder's type */

/* the class of the vtable at 0x16a8f58 (FUN_003e12d0 makes it): two
 * vectors */
class Object016a8f58 : public Command003e4440 /* derived name */
{
  public:
    virtual void slot3(); /* derived name; FUN_003e3be0 */

    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
};

/* the classes of the vtables at 0x16a8f88 and 0x16a8fb8 (FUN_003e1560 and
 * FUN_003e1850 make them): two vectors and a float, cleared by the
 * constructor after the vptr is stored (`mov dword [r14+0x40], 0` at
 * 0x3e1672) */
class Object016a8f88 : public Command003e4440 /* derived name */
{
  public:
    Object016a8f88() : unknown40(0.0f) {}

    virtual void slot3(); /* derived name; FUN_003e3bf0 */

    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40 */
};

class Object016a8fb8 : public Command003e4440 /* derived name */
{
  public:
    Object016a8fb8() : unknown40(0.0f) {}

    virtual void slot3(); /* derived name; FUN_003e3c00 */

    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40 */
};

/* the class of the vtable at 0x16a9048 (FUN_003e2210, "Ai2DrawSphere",
 * makes it): a vector and a float, cleared by the constructor (`mov dword
 * [r14+0x30], 0` at 0x3e2322) */
class Object016a9048 : public Command003e4440 /* derived name */
{
  public:
    Object016a9048() : unknown30(0.0f) {}

    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    float unknown30;   /* +0x30 */
};

/* the class of the vtable at 0x16a9078 (FUN_003e24c0, "Ai2DrawCircle"): a
 * vector, a float and an int, the two cleared (`mov qword [r14+0x30], 0` at
 * 0x3e25d2) */
class Object016a9078 : public Command003e4440 /* derived name */
{
  public:
    Object016a9078() : unknown30(0.0f), unknown34(0) {}

    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    float unknown30;   /* +0x30 */
    int unknown34;     /* +0x34 */
};

/* the class of the vtable at 0x16a90a8 (FUN_003e27d0, "Ai2DrawFan"): two
 * vectors, two floats and an int, the last three cleared (0x3e28e2) */
class Object016a90a8 : public Command003e4440 /* derived name */
{
  public:
    Object016a90a8() : unknown40(0.0f), unknown44(0.0f), unknown48(0) {}

    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40 */
    float unknown44;   /* +0x44 */
    int unknown48;     /* +0x48 */
};

/* the class of the vtable at 0x16a90d8 (FUN_003e2b80, "Ai2DrawArc"): a
 * vector, a rotation and three floats, the floats cleared (0x3e2c92;
 * the base merges the clears of +0x54 and +0x58, this build +0x50 and
 * +0x54) */
class Object016a90d8 : public Command003e4440 /* derived name */
{
  public:
    Object016a90d8() : unknown50(0.0f), unknown54(0.0f), unknown58(0.0f) {}

    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    u8 unknown30[0x10];
    Float4A rotation40; /* +0x40: from the z axis to the second argument's vector */
    float unknown50;    /* +0x50 */
    float unknown54;    /* +0x54 */
    float unknown58;    /* +0x58 */
};

/* the classes of the vtables at 0x16a9108 and 0x16a9138 (FUN_003e2f70,
 * "Ai2DrawEye", and FUN_003e3270, "Ai2DrawSandglass"): a vector and two
 * floats, cleared (`mov qword [r14+0x30], 0` at 0x3e3082) */
class Object016a9108 : public Command003e4440 /* derived name */
{
  public:
    Object016a9108() : unknown30(0.0f), unknown34(0.0f) {}

    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    float unknown30;   /* +0x30 */
    float unknown34;   /* +0x34 */
};

class Object016a9138 : public Command003e4440 /* derived name */
{
  public:
    Object016a9138() : unknown30(0.0f), unknown34(0.0f) {}

    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    float unknown30;   /* +0x30 */
    float unknown34;   /* +0x34 */
};

/* derived names: the class whose vtable is at 0x16a9018
 * (config/vtables.derived.base.txt; FUN_003e1f00, "Ai2DispString2D", makes
 * it): its complete destructor 0x134f430 stores the vtable and destroys the
 * Name at +0x14 (the reference released, the index cleared); the deleting
 * one 0x134f480 is the compiler's (the cleared index is a dead store before
 * operator delete there). The destructor is the class's key function, so
 * leaf_0134f430.cpp emits the vtable. Slot 3 (FUN_003e3d70) draws the
 * name's string as debug text at the two floats from +0x18, in the colour
 * the two words at +0xc and +0x10 make together. The constructor clears the
 * name and the floats, then sets the word at +0xc opaque (`mov dword
 * [r14+0xc], 0xff000000` at 0x3e2022, after the floats' clears: the
 * command's own 0x80000000 a dead store). */
class Object0134f430 : public Command003e4440 /* derived name */
{
  public:
    Object0134f430() : unknown18(0.0f), unknown1c(0.0f)
    {
        unknownc = 0xff000000;
    }

    virtual ~Object0134f430();
    virtual void slot3(); /* derived name; FUN_003e3d70 */

    Name unknown14;  /* +0x14 */
    float unknown18; /* +0x18 */
    float unknown1c; /* +0x1c */
};

/* derived names: the class whose vtable is at 0x16a9198
 * (config/vtables.derived.base.txt; FUN_003e38e0, "Ai2DispNote", makes it):
 * its complete destructor 0x134f580 stores the vtable and destroys the Name
 * at +0x34 (the reference released, the index cleared); the deleting one
 * 0x134f5d0 is the compiler's. The destructor is the class's key function,
 * so leaf_0134f580.cpp emits the vtable. A vector, a float and the name, the
 * last two cleared (`mov qword [r14+0x30], 0` at 0x3e39f2). */
class Object0134f580 : public Command003e4440 /* derived name */
{
  public:
    Object0134f580() : unknown30(0.0f) {}

    virtual ~Object0134f580();
    virtual void slot3(); /* derived name */

    Float4A unknown20; /* +0x20 */
    float unknown30;   /* +0x30 */
    Name unknown34;    /* +0x34 */
};

/* derived names: the class whose vtable is at 0x16a9168
 * (config/vtables.derived.base.txt; FUN_003e3570, "Ai2DrawPolygon", makes
 * it): its complete destructor 0x134f4d0 stores the vtable and gives the
 * points' block back (an array of vectors: no element destructor); the
 * deleting one 0x134f520 is the compiler's. The destructor is the class's
 * key function, so leaf_0134f4d0.cpp emits the vtable. The points (read as
 * vectors by FUN_0134be00; the array's own int at +0x2c cleared), and
 * whether the third argument was not 1 (`setne al; movzx eax, al; mov
 * [r15+0x30], eax` at 0x3e377b). Slot 3 (FUN_003e3e60) takes the count of
 * points up to 32. */
class Object0134f4d0 : public Command003e4440 /* derived name */
{
  public:
    Object0134f4d0() : unknown30(0) {}

    virtual ~Object0134f4d0();
    virtual void slot3(); /* derived name; FUN_003e3e60 */

    Array002e2940<Float4A> points; /* +0x18, its int at +0x2c cleared */
    int unknown30;                 /* +0x30 */
};

/* derived name: reads the reader's argument as an int as FUN_00c8c570 does,
 * the makers passing no value names (`xor edx, edx` at 0x3e3180) */
void FUN_00c8cb60(ArgumentReader00c8c290 *reader, int *value, ValueNames00c8c570 *names);

#endif
