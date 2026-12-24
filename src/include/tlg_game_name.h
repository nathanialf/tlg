/* src/include/tlg_game_name.h: the game's interned name and the tables of
 * named values built from it (game region; docs/TARGETS.md). Every name here
 * is derived (the executable is stripped and no string names them). */
#ifndef TLG_GAME_NAME_H
#define TLG_GAME_NAME_H

#include "tlg_types.h"
#include "tlg_libc.h"

class Counted00c14bc0; /* tlg_game_object016b9108.h, which holds two names of its own */

/* derived names: one entry of the name table at 0x17ac870, 32 bytes,
 * indexed by a Name's index (`shl 5`): the string at +0x0 (read by
 * FUN_0138d9d0) and the reference count at +0x10, which the Name's
 * destructor decrements (`lock xadd`, FUN_00a660b0). */
struct NameTableEntry017ac870 /* derived name */
{
    const char *string0; /* +0x0 */
    u32 hash8;           /* +0x8: the string's hash, compared before the strings (0x845482);
                            its low 16 bits pick the entry's bucket (FUN_00d66e30) */
    u32 nextc;           /* +0xc: the index of the next entry of the bucket's chain */
    int references10;    /* +0x10 */
    u16 length14;        /* +0x14: the string's length (`movzx` at 0x88171b) */
    u16 holds16;         /* +0x16: dropped under the bucket's lock, the entry freed with the last */
    /* +0x18: the object the name names, null for none. One function writes an
     * object here (0xcbc07f, FUN_00cbb990: its argument, whose name at +0xc,
     * flags at +0x16 and type at +0x18 it sets) and one the null (0xcbc103,
     * FUN_00cbc0d0). Held as the counted base, as Ref00503fb0 holds its object
     * (INFERRED: the readers make the root class of it for the flags and the
     * type; see findRootNamed()) */
    Counted00c14bc0 *record18;
};

extern NameTableEntry017ac870 D_17ac870[];

/* derived names: FUN_013bad90 hashes a string (it takes its length itself,
 * strlen at 0x13bad9a; leaf_013bad90.cpp), FUN_013baad0 interns it under
 * that hash and its length and returns its index (leaf_013baad0.cpp): a new
 * entry keeps the caller's pointer when literal is true and a copy of the
 * string otherwise (0x13bac84: `test al, al`, the copy's block from the
 * arena and strncpy); FUN_00d66e30 frees the entry of an index whose last
 * reference is gone. */
unsigned FUN_013bad90(const char *string); /* derived name */
unsigned FUN_013baad0(const char *string, unsigned hash, size_t length,
                      bool literal); /* derived name */
void FUN_00d66e30(unsigned index);   /* derived name */

struct lua_State;

/* derived names: a string as the script VM hands an argument over: the
 * string, its hash and length, and a mark set when the argument held no
 * string (the string then the empty one). 16 bytes. */
struct HashedString /* derived name */
{
    /* no string: the empty one, marked (0xe759e8 to 0xe759f6) */
    HashedString() : string(""), hash(0), length(0), unknownE(1) {}

    /* a literal with its hash and length (0xe76048 to 0xe76068: the empty
     * literal, its hash the seed), the mark set as for the empty string */
    HashedString(const char *string_, u32 hash_, u16 length_, bool literal)
        : string(string_), hash(hash_), length(length_), unknownE(literal)
    {
    }

    /* FUN_00e81bd0: an argument of a state (the string at +0x14 of the VM's
     * string object, the hash at +0x10, the length at +0x8). It returns
     * nothing (rax holds the guard at its end, 0xe81f82), and a name made
     * from one has its stack slot before the string's (0xe7cc98, 0xe759a2,
     * 0xe70a2c): the string is a temporary of the name's initialiser */
    HashedString(lua_State *state, int argument);

    const char *string; /* +0x0 */
    u32 hash;           /* +0x8 */
    u16 length;         /* +0xc */
    u16 unknownE;       /* +0xe */
};

/* derived names: an interned name, the 4-byte index of its entry. Built from
 * a string array its length is the array's (the callers pass a constant,
 * `mov edx, 5` for "FALSE" in FUN_00a653b0); the destructor drops the
 * entry's reference, inlined in the array destructors FUN_00a660b0 and on. */
struct String01331840; /* tlg_game_string01331840.h */
struct Text004a6d50;   /* tlg_game_string01331840.h */
struct String01342e50; /* tlg_game_string01342e50.h */

class Name /* derived name */
{
  public:
    /* literal false has the table copy the string (0x5066c5: `xor ecx,
     * ecx`) */
    template <size_t N>
    Name(const char (&string)[N], bool literal = true)
        : index(FUN_013baad0(string, FUN_013bad90(string), N - 1, literal))
    {
    }

    /* from a string with its hash and length, taken by value (the two
     * words read back whole, the length and the mark split out of the
     * second, `bextr` at 0xe70d00); the mark is the last argument */
    explicit Name(HashedString string)
        : index(FUN_013baad0(string.string, string.hash, string.length, string.unknownE))
    {
    }

    /* the name of a formatted text (tlg_game_string01331840.h, where it is
     * defined): the text copied into the table (literal false), the empty name for
     * an empty text; the index is stored once, after the text's test
     * (0x823a79: `mov [rbp-0x1040], ebx`, ebx cleared before the test) */
    explicit Name(const String01331840 &text);
    explicit Name(const Text004a6d50 &text); /* the same for a text of 0x80 bytes (0x489cad) */
    explicit Name(
        const String01342e50 &text); /* and of 0x100 bytes (0x858662), tlg_game_string01342e50.h */

    /* the empty name, index 0, which release() leaves alone (a file's name
     * cleared by its initializer before its destructor is registered:
     * 0x4aa8ee, `movl $0` to 0x57d7338) */
    Name() : index(0) {}

    /* the name's string, from its entry of the table (FUN_00d0cf80 compares
     * a prefix of a text with it) */
    const char *string() const /* derived name */
    {
        return D_17ac870[index].string0;
    }

    /* the string's length, from its entry of the table (0x615178: `cmp
     * word [rax+rcx+0x14], 0` before an empty name is skipped) */
    u16 length() const /* derived name */
    {
        return D_17ac870[index].length14;
    }

    /* a copy holds its own reference: the count at +0x10 of the entry raised
     * before the index is taken (0x8aefb0, 0x8af269) */
    Name(const Name &other)
    {
        __sync_fetch_and_add(&D_17ac870[other.index].references10, 1);
        index = other.index;
    }

    /* the index with one more reference taken, for a name made from it
     * later (Name(unsigned)): the copy constructor's raise without its
     * store (0xe5fa30, the index stored once after the choice) */
    unsigned retained() const /* derived name */
    {
        __sync_fetch_and_add(&D_17ac870[index].references10, 1);
        return index;
    }

    /* one entry per string: names compare by index (0x8af27f) */
    bool operator==(const Name &other) const
    {
        return index == other.index;
    }

    /* the new reference raised before the old one is dropped, and nothing
     * done when the two are the same name (0x8abaf0) */
    Name &operator=(const Name &other)
    {
        if (index != other.index) {
            __sync_fetch_and_add(&D_17ac870[other.index].references10, 1);
            release();
            index = other.index;
        }
        return *this;
    }

    ~Name()
    {
        release();
    }

    /* drops this name's reference: the entry is freed with its last one */
    void release() /* derived name */
    {
        if (index != 0) {
            if (__sync_fetch_and_sub(&D_17ac870[index].references10, 1) == 1)
                FUN_00d66e30(index);
            index = 0;
        }
    }

    /* the index of a C string's name as a script hands it over, interned
     * as a copy (literal false) with its reference taken, or 0, the empty
     * name's, for a null or empty string (FUN_00875410) */
    static unsigned intern(const char *string); /* derived name */

    /* the same from a hashed string by its fields, each read at the call: an
     * empty string made in the other arm of a choice hands its constants on
     * (0xe759e8 to 0xe759f6) */
    static unsigned intern(const HashedString &string) /* derived name */
    {
        return FUN_013baad0(string.string, string.hash, string.length, string.unknownE);
    }

    /* a name over an index whose reference is already taken (intern()'s):
     * the index worked out before the name is made is stored once, the
     * empty name's 0 made on each path into the store (0x87546f to
     * 0x87547c; `xor ebx, ebx` at 0x875424 and 0x875439) */
    explicit Name(unsigned interned) : index(interned) {}

    unsigned index; /* +0x0 */
};

/* the name a script argument holds as a hashed string, the
 * string's own storage given up once the name is made (FUN_001b5740: the
 * copy of the name it hands on takes the string's stack slot). derived
 * name */
inline Name nameArgument(lua_State *state, int argument)
{
    HashedString string(state, argument);
    return Name(string);
}

/* derived name: a function's own static name written where it is used, inside
 * an expression: the guard is tested and the name built in that operand's
 * arm only, and the expression's value is the static itself. Two sites of
 * the base hold a guarded static name inside a conditional's operand:
 * FUN_00203850 (`cmp ebx, 3; jb 0x203e20`: the guard at 0x57c9968 tested at
 * 0x203e20, "_world" at 0x57c9970 copied in that arm, the one lookup at the
 * join 0x203ea3) and FUN_00b4b3d0 (`test r15, r15; je 0xb4b568`: the guard
 * at 0x5833c20 tested at 0xb4b568, "standalone" at 0x5833c28 taken by
 * address in that arm, the join at 0xb4b5d8). The table copies the string
 * (literal false, `xor ecx, ecx` at both). */
#define STATIC_NAME(variable, string)                                                              \
    (*({                                                                                           \
        static Name variable(string, false);                                                       \
        &variable;                                                                                 \
    }))

/* derived names: one value of a NamedValueTable: its name, a display colour
 * (three bytes) and the value. 12 bytes. */
struct NamedValue /* derived name */
{
    Name name;    /* +0x0 */
    u8 colour[3]; /* +0x4 */
    int value;    /* +0x8 */
};

/* derived names: the data of a table of named values over a static array
 * of them, shared by the nine classes whose vtables are 0x16ce490 to
 * 0x16ce6d0 (0x48 apart; each the guarded local static of its accessor,
 * FUN_00a64740 and FUN_00a65190 to FUN_00a65bd0). The int at +0xc is 4 in
 * all nine. Each class declares its own virtual functions: their bodies are
 * the same but for slot 3, and the linker folded them (slots 0 and 1 on the
 * shared empty and deleting bodies 0x1af750 and 0x21a00, slot 2 on 0x1af750,
 * slot 4 on 0xdde740, which returns its int argument, slot 5 on FUN_0138d9d0,
 * the name's string of an index or else the second argument, slot 6 on
 * FUN_0138da00, a lookup by string). Slot 3 is each class's own
 * (FUN_0138d450 and on: the name of the entry of an index, else the class's
 * static "<ERROR>" name, a Name: the nine are 4 bytes apart from 0x5828ac0,
 * each registered with Name's destructor). The classes have no common polymorphic base: an empty
 * destructor inherited from one is called through a cast in the complete
 * destructor and its __cxa_atexit is then kept, which the accessors do not
 * register (GlobalOpt drops the registration of an empty destructor). */
struct NamedValueTable /* derived name */
{
    template <int N>
    explicit NamedValueTable(const NamedValue (&values)[N])
        : unknown8(0), unknownC(4), values(values)
    {
        /* the count is set after the values pointer: the base's accessors
         * store +0x18 before +0x10 */
        count = N;
    }

    int unknown8;             /* +0x8 */
    int unknownC;             /* +0xc */
    int count;                /* +0x10 */
    const NamedValue *values; /* +0x18 */
};

/* derived names: the nine tables (the class names are the vtable rows of
 * config/vtables.derived.base.txt); slot 3 is each one's own. */
class Object016ce490 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce490(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce490() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce4d8 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce4d8(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce4d8() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce520 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce520(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce520() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce568 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce568(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce568() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce5b0 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce5b0(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce5b0() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce5f8 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce5f8(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce5f8() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce640 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce640(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce640() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce688 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce688(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce688() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

class Object016ce6d0 : public NamedValueTable /* derived name */
{
  public:
    template <int N>
    explicit Object016ce6d0(const NamedValue (&values)[N]) : NamedValueTable(values)
    {
    }

    virtual ~Object016ce6d0() {}

    virtual void unknown2() {}

    virtual const Name *entry(int index) const;
    virtual int value(int index) const;
    virtual const char *name(int index, const char *fallback) const;
    virtual int find(const char *string) const;
};

#endif
