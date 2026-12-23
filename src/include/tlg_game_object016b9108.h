/* src/include/tlg_game_object016b9108.h: the root class of the game's
 * counted objects, whose vtable is at 0x16b9108 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9108_H
#define TLG_GAME_OBJECT016B9108_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_type.h"

/* derived names: the base of every counted object of the game, the root
 * class below among them: a vptr and the count at +0x8, cleared by its own
 * constructor before the derived class stores its vptr (the root's
 * constructor: `mov dword [rbx+8], 0` at 0xcb633f, then `mov [rbx], rax` at
 * 0xcb6346; the same order where a script command is made in place,
 * 0x3e13c3 and 0x3e13db). Three virtuals: the destructor pair and the
 * release a counted reference's last drop calls (`call [rax+0x10]`), whose
 * body here is 0x69a0, `delete this`; the root class overrides it
 * (FUN_00cb66f0). The class ends at +0xc: a derived class's first member
 * goes there (the root's name; a command's word 0x80000000). 146 vtables of
 * the executable keep 0x69a0 in slot 2 (143 of the game's classes; 77 with
 * these three slots alone) against 1,101 with the root's release: the
 * counted classes that are not of the root class (round 473E's census).
 * FUN_00c14bc0, the later release, takes either kind (8,037 call sites),
 * so the class is named after it. The release is declared and not defined:
 * its body in the executable is the library's copy at 0x69a0. */
class Counted00c14bc0 /* derived name */
{
  public:
    Counted00c14bc0() : references(0) {}

    virtual ~Counted00c14bc0() {}

    /* slot 2: the release (the counted reference's last drop calls it,
     * `call [rax+0x10]` at 0xcb65a7 and 0x3e1529) */
    virtual void destroy(); /* derived name */

    /* +0x8: the reference count, 0xdeadc0de once the object is released
     * (FUN_00cb6310: `lock inc` unless dead, the release at the last
     * reference) */
    int references;
};

/* derived names: the class whose vtable is at 0x16b9108
 * (config/vtables.derived.base.txt; no type info or string names it). Its
 * constructor at 0xcb6310 (leaf_00cb65f0.cpp; FUN_00cb6310 in the comments of
 * the files written before its row was named) takes the object's name by
 * reference and is called by the creators of the derived classes
 * (FUN_00206b60 and on) after they allocate the object and take the lock at
 * 0x59458a4: it zeroes the fields, keeps bit 6 of the flags, assigns the
 * name, takes the type the creator left at 0x59458a8 (clearing it and the
 * lock) and registers the object with the registry at 0x5945a38, holding a
 * counted reference to it meanwhile (`lock inc dword [rbx+8]` at 0xcb6537,
 * dropped through slot 2 or FUN_00c14bc0). Its destructor (FUN_00cb65f0,
 * leaf_00cb65f0.cpp) only drops the two names; the derived classes'
 * destructors inline it (0x206cf0 and on: their own vptr store dead). The
 * vtable has five slots: the two destructors, the release FUN_00cb66f0
 * (leaf_00cb66f0.cpp, a free function there: clears flag bit 1, unregisters
 * the object and hands it to its type's function at +0x10; a counted
 * reference's last drop calls it), and two empty slots folded onto 0x1af750,
 * declared here so the derived classes' own slots (5 and on) take their
 * places in the vtable. The classes derived from it put their own members
 * from +0x24 on (tlg_game_object016b85e0.h's Object016b85e0, the scene node;
 * tlg_game_multibase.h's Class137ba70: slots 2 to 4, the int at +0x20). */
class Object016b9108 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b9108(const Name &name); /* 0xcb6310, its row named after it (D15) */
    virtual ~Object016b9108();
    /* slot 2, FUN_00cb66f0: the root's own release */
    virtual void destroy(); /* derived name */
    /* Slots 3 and 4 of 0x16b9108: two empty bodies folded onto 0x1af750;
     * parameters not traced. */
    virtual void slot3(); /* derived name; 0x1af750 */
    virtual void slot4(); /* derived name; 0x1af750 */

    /* whether the object's own type is `wanted` or derives from it: the
     * wanted type is read before the object's (0x848cce, FUN_00848c20) */
    bool isKindOf(const Type00503fb0 *wanted) const /* derived name */
    {
        return ::isKindOf(type, wanted);
    }

    /* the same over the walk in line (tlg_game_type.h's isKindOfInLine): the
     * form of the units whose own passes see the walk; the wanted type is
     * read before the object's here too (0xe75c92, FUN_00e75c20) */
    bool isKindOfInLine(const Type00503fb0 *wanted) const /* derived name */
    {
        return ::isKindOfInLine(type, wanted);
    }

    Name name; /* +0xc: assigned from the constructor's argument */
    /* +0x10: zero in the constructor; the name FUN_00d47a90 gives its made
     * object when the first holds a '#' */
    Name name10;

    /* +0x14: zero in the constructor; the number of the file the object was
     * last written to (0xc72851) */
    u16 unknown14;

    /* +0x16: the constructor keeps bit 6 (`and 0x40`), the release clears
     * bit 1 (`and -3`), a derived constructor sets bit 0 (`or byte
     * [r15+0x16], 1` at 0x8c22a4); bit 2 lets any thread use the object
     * (FUN_00618b00); a word: FUN_00cbd050 ors a 16-bit value into it */
    u16 flags16;

    /* +0x18: the object's type (FUN_00858390), whose function at +0x10
     * frees this object (FUN_00cb66f0: `mov rax, [rbx+0x18]; mov rdi, rbx;
     * jmp [rax+0x10]`) */
    Type00503fb0 *type;

    /* +0x20: zero in the constructor; bit 1 set when a child is taken out
     * of a node (FUN_00c57120); the bits the classes derived from it set and
     * test (FUN_0137ba70 sets them, FUN_0137ba50 clears 0x30, slot 6 of
     * tlg_game_multibase.h's classes returns them) */
    int flags;
};

/* the object when its type is `type` or derives from it, else null
 * (func_00503fb0.cpp; the link inlines it, and the executable keeps no
 * copy). The walk hands back the object, not a bool: where it is inlined
 * the found object is set on each edge out of the walk and tested again
 * after its loop (0x858390: `test r14, r14` at 0x8583ff; 0x6423c0: `mov
 * rbx, r12` before each compare), where isKindOf's bool is threaded away. */
Object016b9108 *kindOf(Object016b9108 *object, const Type00503fb0 *type); /* derived name */

/* kindOf's walk with its body in line: the form of the units whose own
 * passes see the walk. Where several results meet in one test of the found
 * object, the unit's jump threading sends each own-type match past that
 * test and each walk's hit through it (0x8eba90: `je 0x8ebcf4` against `je
 * 0x8ebcef`); with kindOf, inlined only by the link, each return has a join
 * of its own and the found object is tested again (round 1657E). */
inline Object016b9108 *kindOfInLine(Object016b9108 *object,
                                    const Type00503fb0 *type) /* derived name */
{
    const Type00503fb0 *t = object->type;
    if (t == type)
        return object;
    do {
        t = t->parent;
        if (t == type)
            return object;
    } while (t);
    return 0;
}

/* whether the object is of the type: the object's own type is compared in
 * line and only its parents are walked by the call the link inlines
 * (tlg_game_type.h's derivesFrom). Two tests of one object in a row then
 * share the compare at the unit stage: the second walk is entered at the
 * parent load on the first walk's match (0xa08b70, 0xcf29b0) and skipped
 * where the type itself matched (0xa08b81). */
inline bool isA(const Object016b9108 *object, const Type00503fb0 *type) /* derived name */
{
    return object->type == type || derivesFrom(object->type, type);
}

struct lua_State;

/* pushes the object to the script stack as the user value that stands for
 * it (leaf_00c89360.cpp) */
void FUN_00c89360(lua_State *state, Object016b9108 *object); /* derived name */

/* derived names: the object pushed unless its flag 0x20 at +0x16 is set, and
 * the count of results answered, 1 or 0. The script functions FindObject
 * (FUN_00e75b70) and FindObjectW (FUN_00e75c20) return it for the object
 * their argument holds: the base merges its two answers before their
 * scopes end, the flag's block making its own 0 (`xor r14d, r14d` at
 * 0xe75bde and 0xe75cf5) where the null object's 0 is the entry's. */
inline int pushUnlessHidden(lua_State *state, Object016b9108 *object)
{
    if (object->flags16 & 0x20)
        return 0;
    FUN_00c89360(state, object);
    return 1;
}

#endif
