/* src/include/tlg_game_node.h: the counted references and the name lookups
 * of the game's scene, and the view of a node's components (game region;
 * docs/TARGETS.md). Every name here is derived. The scene node itself is
 * Object016b85e0 (tlg_game_object016b85e0.h); a component is an object of
 * Object01343880's family (below: slot 6 stores the node at its +0x28). Written with FUN_00503fb0 (func_00503fb0.cpp) and the
 * components' type tests (leaf_009f54b0.cpp). */
#ifndef TLG_GAME_NODE_H
#define TLG_GAME_NODE_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_readlock.h"
#include "tlg_game_type.h"
#include "tlg_game_object016b9108.h"

class Object016b85e0; /* tlg_game_object016b85e0.h */

/* derived names: a component, as a node's components array holds it: the
 * class over Object016b9108 with a pointer at +0x28, an int at +0x30 and
 * four slots of its own, named after the slot that stores its pointer
 * (FUN_01343880: `mov [rdi+0x28], rsi; ret`). A node's slot 5 calls its
 * slots 5 and 6 before it appends it (0xc573f2 and 0xc574ce); its type at
 * +0x18, its count at +0x8 (a counted reference holds one: FUN_0083c7f0).
 * Its type registers as "EntityExt" (FUN_00e10cd0, FUN_00cbb0e0 at 0xe1710f:
 * the size 0x38 and one field record, "Entity" at +0x28), the parent 82
 * component types register (GameObjectExt, RenderExt,
 * AttachingProjectileExt and the rest). No vtable of its own is known: its
 * constructor and destructor are inlined wherever a derived class is built
 * or destroyed and its vptr store is dead there. The evidence that it is a
 * class and that its two fields are not the derived classes' own: the
 * constructors of the derived classes clear +0x28 and +0x30 BEFORE they
 * store their vptr and their own members after it (0x2189cb to 0x2189de:
 * `mov qword [r15+0x28], 0; mov dword [r15+0x30], 0; mov [r15], rax; mov
 * qword [r15+0x38], 0`; the same at 0xb0e54e to 0xb0e567), where a class's
 * own members are all cleared after its vptr store (0xceaea1, 0xc91f38).
 * Its own fields end at +0x34, where its derived classes put their first
 * member: the type AttachingProjectileExt registers its "flag" at +0x34,
 * Ai2SurfaceAbstractExt its "assetName"; of the 113 constructors inlined
 * after the root's (0xcb6310) that clear +0x28 and +0x30, none stores a
 * member of its own below +0x34 (the root's flags at +0x16 aside), 23
 * store one at +0x34; and a component of 0x38 bytes has no member of its
 * own (FUN_00a84ed0 makes one of the vtable 0x16b2870).
 * The fields after +0x34 are its derived classes': tlg_game_gameobjectext.h,
 * tlg_game_attachingprojectileext.h, tlg_game_renderable008f3650.h (the
 * class of RenderExt), tlg_game_object016d25b0.h (WindSendExt),
 * tlg_game_charactercontrollerext.h, tlg_game_rigidbodyext.h,
 * tlg_game_smallanimalgeneratorext.h and the classes over it in
 * tlg_game_object01343880.h's includers. Defined here, not in
 * tlg_game_object01343880.h, because its +0x28 is the node and the node's
 * header includes this one. */
class Object01343880 : public Object016b9108 /* derived name */
{
  public:
    /* out of line (leaf_00c5a000.cpp, the unit of EntityExt's creator), so
     * that only the link inlines it: the creators of the derived classes
     * store +0x30 alone and their own members after it (0xd1575c to
     * 0xd15775 in FUN_00d15640), where a unit that sees this body merges
     * +0x30 into its vector of the derived members; the executable has no
     * copy of it */
    Object01343880(const Name &name);

    /* Slots 5 to 8, defined here: the vtables of the derived classes hold
     * bodies the linker folded with other classes' (0x58a0 `mov eax, 1;
     * ret`; 0x1343880; 0x1af750 `ret` twice). Each is named as its
     * address's row names it (D15); slot 8 is the same address as slot 7,
     * and a second member cannot carry the name. */
    /* slot 5: whether the object takes the node; called with the node
     * before slot 6 (a node's slot 5: `mov rsi, r15; call [rax+0x28]` at
     * 0xc573ef; the overrides test it: FUN_00c1efc0) */
    virtual int FUN_000058a0(Object016b85e0 * /* node */)
    {
        return 1;
    }

    /* slot 6: the node that holds it (a node's slot 5 calls it with the
     * node, 0xc573b0) */
    virtual void FUN_01343880(Object016b85e0 *holder)
    {
        node = holder;
    }

    /* slot 7 */
    virtual void FUN_001af750() {}

    /* slot 8: FUN_001af750 again */
    virtual void slot8() {} /* derived name */

    /* +0x28: "Entity", the node that holds it: null from the constructor,
     * set by slot 6 (the marker events read it: FUN_00ad1960, FUN_00ace7a0;
     * a derived class's slot 7 at 0xcabe49; a node's slot 6 tests it,
     * 0xc575d0) */
    Object016b85e0 *node;

    /* +0x30: zero from the constructor; tested non-zero by FUN_01003640 and
     * FUN_0126eb60; slot 11 of the class at 0x16a9ba8 starts its controller
     * only when set (leaf_00471a40.cpp) */
    int unknown30;
};

/* the released mark of a counted object: set when its last reference is
 * dropped on a thread that destroys it at once */
static const int RELEASED = 0xdeadc0de; /* derived name */

extern __thread bool D_16dc088; /* derived name: the thread destroys released objects itself */

/* set for the calling thread while a type's function makes an object
 * (FUN_00cbc5a0: read, set to 1 and put back around `call r13` at 0xcbc759);
 * its readers are not traced */
extern __thread bool D_16dc089; /* derived name */

void FUN_00c14bc0(Counted00c14bc0 *object); /* derived name: releases it later */

/* the value at `value` replaced by `replacement` when it is `expected`;
 * returns the value found (`lock cmpxchg; cmove eax, ecx` at every site: the
 * expected value is returned when the exchange was made). Its users expect
 * a value they read before it (`mov eax, ecx; lock cmpxchg; cmove; cmp; jne`
 * at 0xb45334, 0xce1674, 0xe87b44) or give a lock back; a spin lock is taken
 * with tryLock below */
inline int compareAndSwap(volatile int *value, int expected, int replacement) /* derived name */
{
    __atomic_compare_exchange_n(value, &expected, replacement, false, __ATOMIC_SEQ_CST,
                                __ATOMIC_SEQ_CST);
    return expected;
}

/* a spin lock's word taken when it is free: 0 exchanged for `value`;
 * returns the value found (0: taken). The creation lock and the arrays'
 * locks store 1; the node's writer stores 0x10000 in its reader count
 * (`mov r15d, 0x10000; xor eax, eax; lock cmpxchg [rbx+0x30], r15d; pushfq`
 * at 0xc555ba, the same at 0xc55095 and 0x139fb9a), and 0x90cfe7 stores 2,
 * each with the same flags copy. The exchange is followed by the compiler barrier:
 * every 32-bit exchange of the game with a constant zero expected outside
 * the sound runtime (6,414 sites) copies its flags across a clobber that
 * leaves no bytes before the branch (`xor eax, eax; lock cmpxchg; pushfq;
 * pop rax; push rax; popfq; je`, 0x2188e9, 0x882e07): the barrier's flags
 * clobber. The sound runtime's own exchange (sndxCompareAndSwap, 136 sites
 * from 0xeae9a0 to 0xf1a0e2) and compareAndSwap's users have none
 * (docs/DECISIONS.md D88) */
inline int tryLock(volatile int *word, int value) /* derived name */
{
    int expected = 0;
    __atomic_compare_exchange_n(word, &expected, value, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    COMPILER_BARRIER();
    return expected;
}

/* the same for a pointer (`lock cmpxchg qword; cmove rax, rbx` at 0x45c487),
 * without the barrier: a pointer exchanged against a known null branches on
 * the exchange's flags at once (`xor eax, eax; lock cmpxchg qword [r14+0x30],
 * rcx; je` at 0xc91f5c); relaxed, as the counts are: an ordered exchange is a
 * clobber of every location, and with it 0x5c0fe0 (the reference at +0x50
 * set) takes other registers and 451 bytes for the base's 453; relaxed, all
 * of it but the name's release is the base's. No other function of the
 * module changes */
template <class T>
inline T *compareAndSwap(T **value, T *expected, T *replacement) /* derived name */
{
    __atomic_compare_exchange_n(value, &expected, replacement, false, __ATOMIC_RELAXED,
                                __ATOMIC_RELAXED);
    return expected;
}

/* the same for a 64-bit word, the old value handed back as the integer it
 * is: a counted reference's set exchanges its pointer through this one and
 * compares the integers (AtomicRef0045c470::set). The bytes that show it:
 * 0x1430dfa reads a reference as its own type, tests it and sets it when
 * empty; the first exchange there expects the known zero and its compare is
 * folded with it (`xor eax, eax; lock cmpxchg; sete al; je; test al, al;
 * jne`, 0x1430e17) while the old pointer the counts take after the loop
 * stays the register read before the test (`cmp rcx, rbx`, 0x1430e46). A
 * pointer compare keeps the exchange's result against that register
 * (`cmove rax, rdx; jmp` to the loop's `cmp rax, rbx`); the 365 matched
 * functions holding a 64-bit exchange compile the same either way (round
 * 918B) */
inline s64 compareAndSwap64(s64 *value, s64 expected, s64 replacement) /* derived name */
{
    __atomic_compare_exchange_n(value, &expected, replacement, false, __ATOMIC_RELAXED,
                                __ATOMIC_RELAXED);
    return expected;
}

/* the same without ordering, for the count of a counted object (the
 * exchange that marks it released: see dropReference) */
inline int compareAndSwapRelaxed(int *value, int expected, int replacement) /* derived name */
{
    __atomic_compare_exchange_n(value, &expected, replacement, false, __ATOMIC_RELAXED,
                                __ATOMIC_RELAXED);
    return expected;
}

/* one more reference to a counted object; the count is left alone once it
 * holds the released mark. The raise is a relaxed add: a caller already
 * holds a reference, so nothing is ordered by it (the base keeps a pointer
 * it stored before the `lock inc` in a register after a call, 0xa07550,
 * where an ordered add would make it read the pointer again) */
template <class T> inline void addReference(T *object) /* derived name */
{
    if (object->references != RELEASED)
        __atomic_fetch_add(&object->references, 1, __ATOMIC_RELAXED);
}

/* one reference less: the last one destroys the object at once on a thread
 * whose flag is set (the count swapped for the released mark first), else
 * hands it to FUN_00c14bc0. The fall and the exchange are relaxed like the
 * raise: the base keeps a local array's block in a register across a loop
 * that drops references (FUN_00f707b0 and its 42 copies: `mov r14, [rbp-0x50]`
 * once at 0xf7082e, freed from r14 at 0xf70a08), which an ordered fall or
 * exchange makes it read again at each pass; no other function of the
 * module changes.
 * The body is in line in every unit: the deleting destructors that call
 * their complete one hold its unit-stage cost to this body's exactly. With
 * the fall and the last reference's release as two calls of another unit
 * (60 less at each drop), 0x794470, 0x2bc2a0, 0x79cbc0, 0xae7b00, 0xc32170,
 * 0xd88690, 0xa84630, 0xae88c0, 0xc13dc0 and 0x471910 take their complete
 * destructor in line where the base calls it; over every matched deleting
 * destructor that holds or calls a drop the change allowed is 0 (0x407f50:
 * three drops called at 230 of 225; 0x137e550: two held at 315 of 325;
 * round 1956S) */
template <class T> inline void dropReference(T *object) /* derived name */
{
    if (object->references != RELEASED &&
        __atomic_fetch_sub(&object->references, 1, __ATOMIC_RELAXED) == 1) {
        if (D_16dc088) {
            int count;
            do
                count = object->references;
            while (compareAndSwapRelaxed(&object->references, count, RELEASED) != count);
            object->destroy();
        } else {
            FUN_00c14bc0(object);
        }
    }
}

/* one reference more for a copy of a counted reference: addReference's
 * body, defined out of line (func_00c14bc0.cpp). The link inlines it at
 * every call and the executable keeps no copy of it. Round 473E measured
 * the whole module with every raise of this header written through it (the
 * pointer constructors and the exchange too): three functions change, the
 * rest is equal either way. The copy of a reference raises in line (round
 * 2244D; the constructor below). The root's own constructor calls
 * FUN_0138e360 (0xcb6310), so the body is not in the root class's unit in
 * the original: it is in the counted base's own unit here
 * (func_00c14bc0.cpp) */
void raiseReference(Counted00c14bc0 *object); /* derived name */

template <class T> class AtomicRef0045c470;

inline Object016b9108 *usableNamed(const Name &name); /* derived name; below */

/* a counted reference to a node: the count at +0x8 of the node is left
 * alone once it holds the released mark */
template <class T> class Ref00503fb0 /* derived name */
{
  public:
    Ref00503fb0() : object(0) {}

    /* a reference to an object held by pointer (0xbe7e3f: the count raised
     * behind the null test) */
    explicit Ref00503fb0(T *object) : object(object)
    {
        if (object)
            addReference(object);
    }

    /* a reference to the object a name names, empty when there is none or
     * this thread may not use it: that way out comes first (`mov al, [rax];
     * and al, 1; je` to the null store at 0xc1d743, 0xc70bfc, 0xc72445 and
     * 0xc75538). The pointer is read from the table again for the reference,
     * the count raised in line: the reference is read again behind the raise
     * (0xc1d762, 0xc70c14, 0xc75551, 0x82b323, 0x82b968), as a copied word is
     * and a pointer handed in is not (the constructor above) */
    explicit Ref00503fb0(const Name &name)
    {
        if (!usableNamed(name)) {
            object = 0;
            return;
        }
        object = static_cast<T *>(D_17ac870[name.index].record18);
        raiseInLine();
    }

    /* a copy holds its own reference: the count raised in line, behind the
     * null test. The sorts over references show it (FUN_00b16f00: the copied
     * local is read again after the `lock inc` on the raised path alone,
     * 0xb17519, 0xb17531, 0xb176bb), and FUN_01391cd0, whose last call is a
     * jump (0x1391ed4), so the copy hands its address to nothing. The
     * appends of a reference are calls for another reason: the growth's
     * (tlg_game_array.h's grow()) */
    Ref00503fb0(const Ref00503fb0 &other) : object(other.object)
    {
        raiseInLine();
    }

    /* the count raised, behind the null test: a member of its own, so the
     * copy's pointer is only stored where it is read. FUN_008bfc30 shows
     * it: a reference copied out of an object is tested for null again
     * before its release (0x8bfe3e) though the object was read through it
     * (0x8bfdf0), where the reference made from a pointer there is not
     * (0x8bff30): the copied word is an integer to the unit's optimiser,
     * and the pointer made from it is not the value the test asks about */
    void raiseInLine() const /* derived name */
    {
        if (object)
            addReference(object);
    }

    /* a copy of a reference to a class that converts to this one's: the
     * typed arrays put their elements in the shared array's slots with it
     * (tlg_game_array01343a80.h's RefArray0134f620) */
    template <class U> Ref00503fb0(const Ref00503fb0<U> &other) : object(other.get())
    {
        if (object)
            raiseReference(object);
    }

    /* a copy of an exchanged reference (below: one class with this one in
     * the executable) to a class that converts to this one's: the word is
     * copied and the count raised in line behind the null test, as that
     * class's own copy does. FUN_00b73700 shows it: the subtitle handed to
     * an append (0xb73742) was read through before (0xb7372d), and is tested
     * again after the append on the null path alone (0xb73770): the copied
     * word is an integer to the unit's optimiser, so the raise may write the
     * reference there and the released pointer is read again after it, which
     * the link alone finds unchanged. A pointer handed over is folded on both
     * paths (the constructor above; 0x1331e09, 0x9f95d3). Other calls of the
     * game region test the pointer again so, 0x98e1bf and 0x8e03c4 among
     * them */
    template <class U> Ref00503fb0(const AtomicRef0045c470<U> &other) : object(other.get())
    {
        raiseInLine();
    }

    ~Ref00503fb0()
    {
        release();
    }

    /* the assignment is AtomicRef0045c470's exchange (below; the two are
     * one class in the executable): FUN_00c7aac0 assigns an element of the
     * array it appends to through FUN_0138e360 (`mov rcx, [rsi]; lock
     * cmpxchg qword [rdx], rcx` at 0xc7aaf3) */
    Ref00503fb0 &operator=(const Ref00503fb0 &other)
    {
        Counted00c14bc0 *old, *replacement;
        do {
            old = object;
            replacement = other.object;
        } while (compareAndSwap(&object, old, replacement) != old);
        if (replacement != old) {
            if (replacement)
                addReference(replacement);
            if (old)
                dropReference(old);
        }
        return *this;
    }

    /* drops the reference and leaves this empty: the pointer is cleared
     * first (`mov qword [rdi], 0` before the count is read); the last
     * reference destroys the object at once on a thread whose flag is set,
     * else hands it to FUN_00c14bc0 */
    void release() /* derived name */
    {
        Counted00c14bc0 *released = object;
        if (released) {
            object = 0;
            dropReference(released);
        }
    }

    /* empties the reference by compare-and-swap, as AtomicRef0045c470's
     * clear() does (one class with this one in the executable, see below):
     * Object016cb108's destructor empties each element of its array at
     * +0xc0 this way (`lock cmpxchg qword [rcx], r13` at 0x1358ec6) before
     * the array's own clear() releases them the plain way */
    void clear() /* derived name */
    {
        Counted00c14bc0 *old;
        do
            old = object;
        while (compareAndSwap(&object, old, static_cast<Counted00c14bc0 *>(0)) != old);
        if (old)
            dropReference(old);
    }

    T *get() const
    {
        return static_cast<T *>(object);
    }

    /* another object put in by compare-and-swap, then the counts as
     * AtomicRef0045c470::set leaves them (an array's element at 0x57dc66 in
     * FUN_0057d360: `lock cmpxchg qword [rcx], r14`) */
    void set(T *replacement) /* derived name */
    {
        Counted00c14bc0 *old;
        do
            old = object;
        while (compareAndSwap<Counted00c14bc0>(&object, old, replacement) != old);
        if (replacement != old) {
            if (replacement)
                addReference(replacement);
            if (old)
                dropReference(old);
        }
    }

    /* the objects compared as get() hands them back: the search of
     * FUN_00b74cf0 clears its index in a block of its own after the empty
     * array's test (`xor esi, esi` at 0xb74e17; 0xb74790's two) */
    bool operator==(const Ref00503fb0 &other) const
    {
        return get() == other.get();
    }

  private:
    /* held as the counted base (tlg_game_object016b9108.h), as
     * AtomicRef0045c470 holds it: get() hands it back as a T, the release
     * reads it as the base. With it the constructor 0xc5fb80 (a reference
     * to itself passed by value) takes the base's registers, and
     * FUN_009fa910 reads the count at the object after its raise (`cmp
     * [r14+8]`) where a pointer to the root class read it through the
     * count's address */
    Counted00c14bc0 *object;
};

/* this thread's flag: set, the thread may use an object a name names
 * whatever the object's own flags say (1,158 sites read it) */
extern __thread bool D_16dc098; /* derived name */

/* the flag read out of line (func_00cbb000.cpp); the link inlines it at
 * every call, and the executable keeps no copy of it */
bool threadMayUse(); /* derived name */

/* whether this thread may use an object a name names: any thread when the
 * object's flag 4 at +0x16 is set, else a thread whose own flag is. T has
 * the field `flags16`. */
template <class T> inline bool isUsable(const T *object) /* derived name */
{
    return (object->flags16 & 4) || D_16dc098;
}

/* the object a name names when this thread may use it, else null, its type
 * not looked at: the record read and both flags tested before the caller's
 * name is dropped (FUN_00fa1bf0: `test byte [r15+0x16], 4` at 0xfa1df4,
 * the name's release at 0xfa1e22), as FUN_00c2edd0's */
inline Object016b9108 *usableNamed(const Name &name) /* derived name */
{
    Object016b9108 *object = static_cast<Object016b9108 *>(D_17ac870[name.index].record18);
    return object && ((object->flags16 & 4) || threadMayUse()) ? object : 0;
}

/* the object a name names (the record of its entry in the name table) when
 * this thread may use it and its type at +0x18 is `type` or derives from it,
 * else null; nothing is looked up for a null type. The two flags are tested
 * in place, the object's word read before the thread's flag's address (`movzx
 * r, word [obj+0x16]`, then `mov al, [rax]; xor al, 1; test al, 1`: 903
 * sites); the walk is kindOf's, which hands back the object, so the found
 * object is tested for null again after the walk's loop (0x858390: `test r14,
 * r14` at 0x8583ff). The table's word is tested as it is held, then the root
 * class is made of it once for the flags and the walk (INFERRED from
 * FUN_008eb530, whose found paths meet in one reload at 0x8eb674, and from
 * FUN_008271e0, which tests the found object again behind a lock at 0x8286d6
 * and 0x8287b5). Handed back as the walk does, the root class: the four
 * searches of FUN_00885840 and FUN_00886300 use it so (0x8858d4, 0x885e77,
 * 0x886394, 0x886937). */
inline Object016b9108 *findRootNamed(const Name &name, const Type00503fb0 *type) /* derived name */
{
    if (type) {
        Counted00c14bc0 *record = D_17ac870[name.index].record18;
        if (record) {
            Object016b9108 *object = static_cast<Object016b9108 *>(record);
            if ((object->flags16 & 4) || D_16dc098)
                return kindOf(object, type);
        }
    }
    return 0;
}

/* the same as the class the caller asks for, T derived from Object016b9108 */
template <class T>
inline T *findNamed(const Name &name, const Type00503fb0 *type) /* derived name */
{
    return static_cast<T *>(findRootNamed(name, type));
}

/* findNamed over kindOf's walk in line (tlg_game_object016b9108.h's
 * kindOfInLine): the form of the units whose own passes see the walk
 * (0x8eba90: each own-type match threaded past the test of the found
 * object) */
template <class T>
inline Object016b9108 *findRootNamedInLine(const Name &name,
                                           const Type00503fb0 *type) /* derived name */
{
    if (type) {
        T *object = static_cast<T *>(D_17ac870[name.index].record18);
        if (object && ((object->flags16 & 4) || D_16dc098))
            return kindOfInLine(object, type);
    }
    return 0;
}

/* the same as the class the caller asks for, as findNamed: the whole
 * lookup's result is converted (the nulls and the walk's two hits meet in
 * one test of it, 0xc588c8) */
template <class T>
inline T *findNamedInLine(const Name &name, const Type00503fb0 *type) /* derived name */
{
    return static_cast<T *>(findRootNamedInLine<T>(name, type));
}

/* the same for an object whose type is `type` itself, its parents not
 * walked (`cmp [rbx+0x18], r15; je` at 0xa5ec82) */
template <class T>
inline T *findNamedOf(const Name &name, const Type00503fb0 *type) /* derived name */
{
    if (type) {
        T *object = static_cast<T *>(D_17ac870[name.index].record18);
        if (object && ((object->flags16 & 4) || D_16dc098))
            return object->type == type ? object : 0;
    }
    return 0;
}

/* OPEN (round 473E): this class and Ref00503fb0 are one class in the
 * executable. FUN_00c7aac0 assigns an element of an array by the exchange
 * below (`lock cmpxchg qword [rdx], rcx` at 0xc7aaf9) and appends to the
 * same array through FUN_0138e360, the one append over Ref00503fb0<
 * Object016b9108>; the game has 3,329 such exchanges in 1,214 functions
 * against 4,280 raises in 1,546. Both copies raise in line through a member
 * behind the null test, so the released pointer is read as a pointer again
 * (FUN_00618dc0's copies: the slot read again after the raise, 0x619a7e;
 * round 2244D for Ref00503fb0's). Nothing measured keeps them two any more;
 * the merge is not done.
 * FUN_00ce22e0 no longer does: its two references are made from the pointer.
 *
 * a counted reference another thread may replace: the pointer is exchanged
 * by compare-and-swap, then the new object gains a reference and the old one
 * loses its own (FUN_0045c470 sets one from a pointer, FUN_013cfaa0 from
 * another reference, FUN_0079d400 empties one). The pointer is held as a
 * pointer to the counted base, which is all the exchange and the release need;
 * get() hands it back as a T. The typed read and the release so reach it
 * through different types: a pool's reference tested before its holder's
 * destructor drops it is read again on the null path (0xa83a85 tests it,
 * the null edge goes to the release's read at 0xa83b76; a read of the same
 * type is taken as the tested null), while two releases in a row read it
 * through the same type and the first one's null edge passes the second
 * (0x71806f) */
template <class T> class AtomicRef0045c470 /* derived name */
{
  public:
    /* empty (`mov qword [r14+0x30], 0` at 0xc91f3b, before the constructor's
     * body sets it) */
    AtomicRef0045c470() : object(0) {}

    /* a reference to an object held by pointer, the count raised in line
     * behind the null test (0xceaec0: `je; cmp dword [rbx+8], 0xdeadc0de;
     * lea r15, [rbx+8]; je; lock inc dword [r15]`, the reference
     * Object016d1e20's constructor hands FUN_00ce22e0 by value) */
    explicit AtomicRef0045c470(T *object) : object(object)
    {
        if (object)
            addReference(object);
    }

    /* a copy holds its own reference (0x1391cd0: the first of two
     * exchanged references copied, `mov r14, [rdi]; test r14, r14; je; cmp
     * dword [r14+8], 0xdeadc0de; je; lea rax, [r14+8]; lock inc dword [rax]`) */
    AtomicRef0045c470(const AtomicRef0045c470 &other) : object(other.object)
    {
        raiseInLine();
    }

    /* a copy of a reference to a class that converts to this one's, as
     * Ref00503fb0's from an exchanged reference (FUN_00618dc0: the copy's
     * raise at 0x6199dd and the caller's release at 0x6199ea) */
    template <class U>
    AtomicRef0045c470(const AtomicRef0045c470<U> &other) : object(static_cast<T *>(other.get()))
    {
        raiseInLine();
    }

    /* the count raised, behind the null test: a member of its own, as
     * Ref00503fb0's. FUN_00537910 shows it: the reference held for the search
     * is copied into the array, and its release forms the count's address
     * again (`cmp dword [r13+8], 0xdeadc0de` at 0x53786c in its sibling
     * FUN_00537730) where a copy that raises in its own body shares it */
    void raiseInLine() const /* derived name */
    {
        if (object)
            addReference(object);
    }

    /* an object of a class over T goes in: the pointer is converted where
     * it is exchanged and compared (`cmp rsi, rbx` at 0x45c494, the
     * argument first, where an argument of T's own type compares second) */
    template <class U> void set(U *replacement) /* derived name */
    {
        Counted00c14bc0 *old;
        do
            old = object;
        while (compareAndSwap64((s64 *)&object, s64(old), s64(static_cast<T *>(replacement))) !=
               s64(old));
        exchanged(old, static_cast<T *>(replacement));
    }

    /* what a call handed back goes in; where it handed back nothing the
     * reference keeps what it holds (`mov rsi, rax; test rsi, rsi; je` ahead
     * of the exchange at 0xac37e6; `mov rcx, rax; test rcx, rcx; je` at
     * 0xd87d88 and 0xd87ec2) */
    void setIfAny(T *replacement) /* derived name */
    {
        if (replacement)
            set(replacement);
    }

    /* the other reference is read again at each attempt (`mov rcx, [rsi]`
     * inside the loop at 0x13cfab3); the exchange hands back an integer and
     * the integers are compared, as in set(): a copy into a reference tested
     * empty behind an inner loop folds its first compare with the known zero
     * (`xor eax, eax; lock cmpxchg qword [rsi], rcx; sete al; je; test al,
     * al; jne` at 0x94ca87) */
    AtomicRef0045c470 &operator=(const AtomicRef0045c470 &other)
    {
        Counted00c14bc0 *old, *replacement;
        do {
            old = object;
            replacement = other.object;
        } while (compareAndSwap64((s64 *)&object, s64(old), s64(replacement)) != s64(old));
        exchanged(old, replacement);
        return *this;
    }

    /* the same from a reference to a class that converts to this one's, as
     * Ref00503fb0's converting copy: the kept objects' table hands its values
     * out so (Object016cabc8::find) */
    template <class U> AtomicRef0045c470 &operator=(const AtomicRef0045c470<U> &other)
    {
        Counted00c14bc0 *old;
        T *replacement;
        do {
            old = object;
            replacement = other.get();
        } while (compareAndSwap64((s64 *)&object, s64(old), s64(replacement)) != s64(old));
        exchanged(old, replacement);
        return *this;
    }

    /* the reference is dropped the plain way, the pointer cleared first
     * without an exchange (`mov r12, [r15]; test; mov qword [r15], 0` at
     * 0xf1aa96, after the destructor's body emptied the same member by
     * compare-and-swap; the same at 0x4aca44) */
    ~AtomicRef0045c470();

    void clear() /* derived name */
    {
        Counted00c14bc0 *old;
        do
            old = object;
        while (compareAndSwap(&object, old, static_cast<Counted00c14bc0 *>(0)) != old);
        if (old)
            dropReference(old);
    }

    /* drops the reference without an exchange, as the reference's last
     * use does: the pointer cleared first, then the count lowered (the last
     * element of an array at 0x81abc4: `mov r15, [rcx+rax*8]; test r15,
     * r15; je; mov qword [rcx+rax*8], 0`) */
    void release() /* derived name */
    {
        Counted00c14bc0 *released = object;
        if (released) {
            object = 0;
            dropReference(released);
        }
    }

    /* the object as it is now (`cmp qword [rbx+0x38], 0` at 0x4ab651) */
    bool operator==(const AtomicRef0045c470 &other) const
    {
        return object == other.object;
    }

    /* the same against an object held by pointer (FUN_00a08420's search of
     * the relocater's bodies: the pointer itself is compared, not the word
     * of the reference that holds the body meanwhile) */
    bool operator==(const T *other) const
    {
        return get() == other;
    }

    T *get() const
    {
        return static_cast<T *>(object);
    }

    T *operator->() const
    {
        return static_cast<T *>(object);
    }

  private:
    /* the counts after an exchange: nothing when the same object went in */
    static void exchanged(Counted00c14bc0 *old, Counted00c14bc0 *replacement) /* derived name */
    {
        if (replacement != old) {
            if (replacement)
                addReference(replacement);
            if (old)
                dropReference(old);
        }
    }

    Counted00c14bc0 *object;
};

/* the destructor, defined outside the class: a unit that declares an
 * instantiation external (extern template) calls it, the link inlines it
 * (0x1346b00, the copy leaf_01346b00.cpp instantiates) */
template <class T> AtomicRef0045c470<T>::~AtomicRef0045c470()
{
    Counted00c14bc0 *released = object;
    if (released) {
        object = 0;
        dropReference(released);
    }
}

/* a counted reference emptied, AtomicRef0045c470::clear's body defined out
 * of line (func_00c14bc0.cpp) as raiseReference is: the link inlines it at
 * every call and the executable keeps no copy of it. FUN_00f501f0 shows
 * it: its four `flag ? update : empty` sites (0xf5040a to 0xf506c5) are one
 * loop of four unrolled by its unit, which the unroller takes only while
 * the emptying is a call there (the loop is 63 instructions with clear()
 * in line, against the 39 that four copies within 150 allow; round 914C) */
void clearReference(AtomicRef0045c470<Object016b9108> &reference); /* derived name */

/* derived names: a new object of the type at 0x57c9b08 (its registration
 * names it "DebugGeometry", 0x1bd741) made by FUN_00cbc5a0 with an empty
 * name, given to `parent` as a child (its slot 5, `call [rax+0x28]`; the
 * reference D_57c9c80 holds when `parent` is null) under the world's lock,
 * its bit 4 of +0x38 set unless `flag`; then exchanged into `slot` the way
 * AtomicRef0045c470::set does (0x205650: `lock cmpxchg qword [r12], r14`,
 * then the new count raised, the old one dropped). Whether one was made is
 * handed back as an int (`setne al; movzx eax, al`; its callers test `eax`,
 * 0x6082ca, 0x7eb4b4). Its callers' slots are typed their own way and cast */
int FUN_002054d0(AtomicRef0045c470<Object016b9108> *slot, Object016b9108 *parent,
                 int flag); /* derived name */

/* two values exchanged through a copy of the first (0x1391cd0 over two
 * references another thread may replace; 0xa055f0 has the three statements
 * written out over two members, leaf_00a055f0.cpp: the second's address is
 * formed after the copy there, before it through this function) */
template <class T> inline void exchange(T &first, T &second) /* derived name */
{
    T held(first);
    first = second;
    second = held;
}

#endif
