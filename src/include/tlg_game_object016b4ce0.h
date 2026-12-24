/* src/include/tlg_game_object016b4ce0.h: the class whose vtable is at
 * 0x16b4ce0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4CE0_H
#define TLG_GAME_OBJECT016B4CE0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_pair013b4520.h"

struct lua_State; /* tlg_hks.h */

struct Place016b4ce0 { /* derived name: a place on the screen */

    /* assigned a coordinate at a time (FUN_00b1a810: two dword moves for
     * each place it stores, where the implicit assignment moves 8 bytes) */
    Place016b4ce0 &operator=(const Place016b4ce0 &other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }

    Place016b4ce0 operator+(const Place016b4ce0 &other) const
    {
        const Place016b4ce0 sum = {x + other.x, y + other.y};
        return sum;
    }

    float x; /* +0x0 */
    float y; /* +0x4 */
};

/* derived names: a move of an entry's place from one place to another, 28
 * bytes (+0xa8 of an entry, FUN_00b1a810): started on a difference, it runs
 * a length of 1 from the start (time 0); with none it stands finished (time
 * and length 1). Stored in that order; whether it moves is handed back */
struct Move016b4ce0 /* derived name */
{
    bool active;        /* +0x0 */
    float time;         /* +0x4 */
    float length;       /* +0x8 */
    Place016b4ce0 from; /* +0xc */
    Place016b4ce0 to;   /* +0x14 */

    bool start(const Place016b4ce0 &start, const Place016b4ce0 &end)
    {
        if (start.x != end.x || start.y != end.y) {
            active = true;
            time = 0.0f;
        } else {
            active = false;
            time = 1.0f;
        }
        length = 1.0f;
        from = start;
        to = end;
        return active;
    }
};

/* derived names: a piece of an entry drawn at a place plus an offset of its
 * own, 24 bytes: the place (+0x0), the offset (+0x8) and their sum (+0x10)
 * (FUN_00b1a810; FUN_00b14040 sets the offsets) */
struct Part016b4ce0 /* derived name */
{
    Place016b4ce0 place;  /* +0x0 */
    Place016b4ce0 offset; /* +0x8 */
    Place016b4ce0 world;  /* +0x10 */

    void moveTo(const Place016b4ce0 &to)
    {
        place = to;
        world = to + offset;
    }

    /* the offset set, the piece drawn where it then is (FUN_00b15230:
     * 0xb15377 to 0xb153ab, the offset's lanes added to the place's) */
    void setOffset(const Place016b4ce0 &by) /* derived name */
    {
        offset = by;
        world = by + place;
    }
};

/* derived names: a piece of an entry, 0x50 bytes (five of them from +0x100
 * of an entry): the object named at +0x38 is looked up once into the
 * counted reference at +0x48, the byte at +0xc then set (FUN_00b1a200); the
 * piece's part at +0x10 and its alpha at +0x3f. The rest is not traced. */
struct Piece016b4ce0 { /* derived name */
    u8 unknown0[0xc];
    bool resolved; /* +0xc */
    u8 unknownD[0x3];
    Part016b4ce0 part; /* +0x10 */
    u8 unknown28[0x10];
    Name name; /* +0x38: FUN_00b15230 gives the second piece its second argument */
    u8 unknown3C[0x3];
    u8 alpha; /* +0x3f */
    u8 unknown40[0x8];
    AtomicRef0045c470<Object016b9108> reference; /* +0x48 */
};

/* derived names: resolves a piece's name once (leaf_00b1a200.cpp) */
void FUN_00b1a200(Piece016b4ce0 *self);

/* derived names: a fade of a value from one end to the other, 24 bytes:
 * started on a difference over a duration above zero (0.3 unless given), it
 * runs that long from the start (time 0); with neither it stands finished
 * (time and length 1). Stored in that order (0xb168ed to 0xb16919; with a
 * duration FUN_00b1aad0: `vucomiss xmm0, 0; seta` and the alpha's `test al,
 * al; setne` joined by `and`). */
struct Fade016b4ce0 /* derived name */
{
    bool active;    /* +0x0 */
    float time;     /* +0x4 */
    float length;   /* +0x8 */
    float distance; /* +0xc */
    float from;     /* +0x10 */
    float to;       /* +0x14 */

    void start(float start, float end, float duration = 0.3f)
    {
        const float difference = end - start;
        const bool moving = difference != 0.0f && duration > 0.0f;
        const float begun = moving ? 0.0f : 1.0f;
        const float span = moving ? duration : 1.0f;
        const float covered = moving ? difference : 0.0f;
        active = moving;
        time = begun;
        length = span;
        distance = covered;
        from = start;
        to = end;
    }
};

/* derived names: an object Object016b4ce0 holds, found by the name whose
 * index is at +0x310 (FUN_01390e90): a counted object (the arrays hold it as the root class's
 * references, the instantiation 0x134f620 is, but its own fields start at
 * +0x10: an int state where the root class has its second name, bytes at
 * +0x16 and +0x17, FUN_00b16780). A guide's count down at +0xc8 out of
 * +0xcc, a level at +0xd8 raised up to +0xdc each time the count reaches
 * 0, and the alpha at +0xef faded at +0x90. */
struct Handler016b4ce0 { /* derived name */
    u8 unknown0[0x20];
};

struct Entry016b4ce0 : Counted00c14bc0 /* derived name */
{
    unsigned orderC; /* +0xc: the key of the sort of the lists at +0x50 and +0x68, highest first
                        (unsigned: `ja` at 0x1391f3a) */
    int state10;     /* +0x10: 2 and up shown, 4 faded, 5 fading, 7 not changed */
    u8 shown14;      /* +0x14: 1 while the entry is in its list (`movzx eax, byte [r14+0x14];
                     cmp eax, 1` at 0x1390cd7) */
    /* +0x15: cleared, with "GuideSystem.CallOutOfView" when +0x85 is
     * set, as the guide's entries are hidden (FUN_00b12fd0) */
    u8 outOfView15;
    u8 waiting16; /* +0x16: set where the state is not 4 */
    bool full17;  /* +0x17: the fade goes to 255 whatever the count */
    /* the object the handlers run on and the handlers run when the entry is
     * shown (+0x38) and hidden (+0x48), member pointers (`test al, 1` for a
     * virtual one, `lea rdi, [r14+rcx+0x18]` at 0x1390d00) */
    Handler016b4ce0 handler18;            /* +0x18 */
    void (Handler016b4ce0::*onEnter38)(); /* +0x38 */
    void (Handler016b4ce0::*onExit48)();  /* +0x48 */
    u8 unknown58[0x10];
    /* +0x68: run on the object at +0x18 when the entry fades out, with
     * whether it changed (+0xd1) and the fade's length (FUN_00b1aad0) */
    void (Handler016b4ce0::*onFade68)(bool changed, float length);
    u8 unknown78[0xa];
    bool callEnter82; /* +0x82: "GuideSystem.CallEnter" called when shown */
    bool callExit83;  /* +0x83: "GuideSystem.CallExit" called when hidden */
    u8 unknown84;
    bool callOutOfView85; /* +0x85: "GuideSystem.CallOutOfView" called when the guide hides it */
    u8 unknown86[0x2];
    int unknown88;       /* +0x88: cleared when shown or hidden */
    int id8C;            /* +0x8c: the argument of the two script calls (type 3) */
    Fade016b4ce0 fade90; /* +0x90 */
    Move016b4ce0 moveA8; /* +0xa8: the move to a new place (FUN_00b1a810) */
    int listC4;          /* +0xc4: set for the entries of the list at +0x68 of the guide */
    int countC8;         /* +0xc8 */
    int totalCC;         /* +0xcc */
    bool shownD0;        /* +0xd0 */
    u8 changedD1;        /* +0xd1: cleared when the entry is shown or hidden */
    u8 unknownD2;
    bool snapD3; /* +0xd3: a shown entry's parts go to a new place at once (FUN_00b1a810) */
    int levelD4; /* +0xd4: the guide's level (+0x110) it is shown from (`cmp ecx, [rax+0xd4]; jl`
                     at 0x875360) */
    int levelD8; /* +0xd8 */
    int limitDC; /* +0xdc */
    /* +0xe0, +0xe4, +0xe8: the keys of the guide's three sorts
     * (tlg_game_guidesort.h): unsigned (`jb` at 0xb19a00, 0xb19e30, 0xb195d0) */
    unsigned orderE0;
    unsigned orderE4;
    unsigned orderE8;
    u8 unknownEC[0x3];
    u8 alphaEF; /* +0xef */
    /* derived names: five more alphas cleared with it by a fade out of no
     * time (FUN_00b1aad0) */
    u8 unknownF0[0x4];
    Place016b4ce0 placeF4; /* +0xf4: where the entry is */
    u8 unknownFC[0x4];
    Piece016b4ce0 piece100; /* +0x100 */
    Piece016b4ce0 piece150; /* +0x150 */
    Piece016b4ce0 piece1A0; /* +0x1a0 */
    u8 unknown1F0[0x4];
    /* +0x1f4: the entry's height: the guide's arrange() steps down by it
     * (0xb13f5f) */
    float height1F4;
    Piece016b4ce0 piece1F8; /* +0x1f8 */
    Piece016b4ce0 piece248; /* +0x248: placed at piece1F8's sum */
    u8 unknown298[0x78];
    unsigned name310; /* +0x310: the index of the entry's name */

    /* an entry as the arrays hold it */
    static Entry016b4ce0 *of(Object016b9108 *object)
    {
        return static_cast<Entry016b4ce0 *>(static_cast<Counted00c14bc0 *>(object));
    }

    /* the entry as the arrays hold it, of()'s converse */
    Object016b9108 *object() /* derived name */
    {
        return static_cast<Object016b9108 *>(static_cast<Counted00c14bc0 *>(this));
    }
};

static_assert(__builtin_offsetof(Entry016b4ce0, height1F4) == 0x1f4 &&
                  __builtin_offsetof(Entry016b4ce0, piece1F8.alpha) == 0x237 &&
                  __builtin_offsetof(Entry016b4ce0, moveA8) == 0xa8 &&
                  __builtin_offsetof(Entry016b4ce0, listC4) == 0xc4 &&
                  __builtin_offsetof(Entry016b4ce0, snapD3) == 0xd3 &&
                  __builtin_offsetof(Entry016b4ce0, placeF4) == 0xf4 &&
                  __builtin_offsetof(Entry016b4ce0, piece100.part) == 0x110 &&
                  __builtin_offsetof(Entry016b4ce0, piece100.alpha) == 0x13f &&
                  __builtin_offsetof(Entry016b4ce0, piece150.part) == 0x160 &&
                  __builtin_offsetof(Entry016b4ce0, piece150.name) == 0x188 &&
                  __builtin_offsetof(Entry016b4ce0, piece1A0.alpha) == 0x1df &&
                  __builtin_offsetof(Entry016b4ce0, piece1F8.part) == 0x208 &&
                  __builtin_offsetof(Entry016b4ce0, piece248.part) == 0x258 &&
                  __builtin_offsetof(Entry016b4ce0, piece248.alpha) == 0x287 &&
                  __builtin_offsetof(Entry016b4ce0, name310) == 0x310,
              "Entry016b4ce0 layout");

/* derived names: the object the guide holds at +0x98, where its entries go
 * (the guide's arrange(), 0xb13e80): the place of the entry at +0x18
 * (+0x24, copied whole), the place the list starts at (+0x2c, +0x30), the part
 * of the first entry's height the list rises by (+0x3c) and the space
 * between the list's entries (+0x5c); not traced further */
struct Layout016b4ce0 : Object016b9108 /* derived name */
{
    Place016b4ce0 origin24; /* +0x24 */
    float left2C;           /* +0x2c: where the list starts, across */
    float top30;            /* +0x30: and down */
    u8 unknown34[0x8];
    float rise3C; /* +0x3c */
    u8 unknown40[0x1c];
    float spacing5C; /* +0x5c */
};

static_assert(__builtin_offsetof(Layout016b4ce0, origin24) == 0x24 &&
                  __builtin_offsetof(Layout016b4ce0, spacing5C) == 0x5c,
              "Layout016b4ce0 layout");

/* derived names: a change held back while the guide holds its changes: the
 * entry and whether it is shown, 16 bytes (`shl rbx, 4` at 0x1390984) */
struct Change016b4ce0 {   /* derived name */
    Entry016b4ce0 *entry; /* +0x0 */
    bool shown;           /* +0x8 */
};

/* derived names: a record of the array at +0xa0, 40 bytes (`lea rsi,
 * [rcx + 4*rcx]` over the index, then `[rdx + 8*rsi]`): what the script's
 * "Guide_SetButtonData(name,uv,uv,x,y)" hands over (FUN_00b15640): the
 * button's name, two pairs of texture coordinates, a place and the name's
 * string. When the record is copied the texture coordinates go over as floats
 * (`vmovss`, 0xb158ea to 0xb15910), one block the two pairs share, and the
 * place as two integers (0xb15916, 0xb1591a), the padding behind it never: the
 * place is a pair with a copy of its own. Inferred: that it is this pair */
struct RecordA0016b4ce0 { /* derived name */
    Name name;            /* +0x0 */
    Place016b4ce0 uv0;    /* +0x4 */
    Place016b4ce0 uv1;    /* +0xc */
    Pair013b4520 place;   /* +0x14 */
    const char *string;   /* +0x20: the name's string */
};

/* derived names: the names whose entries fade and the names kept out of
 * the fade, with the flag that is cleared when the first are all taken out,
 * 0x38 bytes: the constructor value-initialises it, so the whole of it is
 * zeroed first (`vmovups ymm [rbx+0xd0]; vmovups ymm [rbx+0xb8]` at
 * 0xb12702) and its arrays are built over the zeros */
struct FadeNames016b4ce0 {       /* derived name */
    int active;                  /* +0x0: cleared when the names are all taken out */
    int unknown4;                /* +0x4 */
    Array01343a80<Name> names;   /* +0x8 */
    Array01343a80<Name> ignored; /* +0x20: the names Guide_SetIgnoreFade keeps out */
};

/* derived names: the class whose vtable is at 0x16b4ce0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b12590
 * and its destructor 0xb129d0, its row named for it, D15), 0x118 bytes (a
 * member at +0x98 of Object00875120, tlg_game_object00875120.h, whose
 * registration, "GuideSystemTask", puts its own "IsSkipJumpCheck" at +0x1b0,
 * in a class of 0x1b8 bytes: `mov edi, 0x1b8` at 0x872a98 in its creator
 * FUN_00872a80, which stores that field after this class's constructor). Its fields are
 * traced where FUN_00b12e50 and FUN_01390e90 read them and where the
 * destructor (leaf_00b129d0.cpp) tears them down: the last entry found at
 * +0x10, a counted reference at +0x18, the entries at +0x20 (counted
 * references: their array's destructor is 0x134f620), an array of arrays of
 * counted references at +0x38, three more at +0x50, +0x68 and +0x80, the
 * counted reference at +0x98, the records at +0xa0, two arrays of names at
 * +0xc0 and +0xd8 and a heap block at +0xf8. Each array holds its lock:
 * the constructor stores the free word at +0x14 of each after its owner's
 * index (`mov dword [rbx+0x34], 0` at 0xb125df). */
class Object016b4ce0 /* derived name */
{
  public:
    Object016b4ce0(); /* FUN_00b12590 (func_00b12590.cpp) */
    virtual ~Object016b4ce0();

    /* 0xb12e50: FUN_00b127e0 with 1, then the reference at 0x5832910 and
     * the one at +0x98 emptied (the destructor calls it first; so does
     * FUN_001f4f10 for the member at +0x98 of the object at +0xf0 of its
     * own) */
    void stop(); /* derived name */

    /* 0x1390e90: the entry whose name at +0x310 is `name` (its index
     * compared): the last one found when it is, else the first of the array,
     * kept as the last found; null when none is (its callers pass the
     * pointer at 0x581e3a8, FUN_00b16780 its own argument: `mov rsi` kept),
     * returned as the arrays hold it (the callers cast it to the entry);
     * not written equal, so it keeps its address's name */
    friend Object016b9108 *FUN_01390e90(Object016b4ce0 *self, const Name &name);

    /* 0xb15640: the body of the script's Guide_SetButtonData: a record
     * appended to the array at +0xa0 (leaf_00b15640.cpp) */
    friend void FUN_00b15640(Object016b4ce0 *self, lua_State *state);

    /* 0xb13e80: the list at +0x80 sorted (0xb16f00) and its entries
     * moved to their places (leaf_00b13e80.cpp) */
    void arrange();

    /* each list of +0x38 sorted by its entries' +0xe8, then the entries at
     * +0x20 by their +0xe0 (Guide_Mediate holds it in line: 0x875a10 to
     * 0x875a34, its one caller; the sorts themselves stand with the guide's
     * functions, 0xb188a0 and 0xb17bd0) */
    void sortLists(); /* derived name */
                      /* derived name */

    /* 0xb16780: the entry of the name counted down and shown again */
    void countDown(const Name &name); /* derived name */

    /* 0xb16a90: the name taken out of the names at +0xc0 (every copy, or the
     * last one only), unless it is held at +0xd8 */
    void remove(const Name &name, bool every); /* derived name */

    /* 0xb16bd0: Guide_SetIgnoreFade(keycode, isIgnore): the name added to
     * the names at +0xd8 and taken out of the names at +0xc0, or taken out
     * of the names at +0xd8 */
    void setIgnoreFade(lua_State *state); /* derived name */

    /* 0xb16940: the entry the script's string names finished, its level
     * raised when the second argument is true (leaf_00b16940.cpp) */
    friend void FUN_00b16940(Object016b4ce0 *self, lua_State *state);

    /* 0xb16110: the entry the script's string names given the second
     * argument's number as its count (leaf_00b16110.cpp) */
    friend void FUN_00b16110(Object016b4ce0 *self, lua_State *state);

    /* 0xb15480: Guide_SetGuideNum(size): the guide emptied, room made for
     * the first argument's number of entries and the arrays at +0x38 made
     * that many (leaf_00b15480.cpp) */
    friend void FUN_00b15480(Object016b4ce0 *self, lua_State *state);

    /* 0xb16380: the entry the script's string names counted again from its
     * total (leaf_00b16380.cpp) */
    friend void FUN_00b16380(Object016b4ce0 *self, lua_State *state);

    /* the entry given a count and shown when marked and the count is not
     * 0 (FUN_013907f0), then faded when shown with its count changed
     * (below; held in line by FUN_00b16110 and twice by FUN_00b16380; the
     * old count read before the mark's test with the count: `mov ecx,
     * [r12+0xc8]` before `setg dl` at 0xb161e5) */
    void setCount(Entry016b4ce0 *entry, int count, bool marked); /* derived name */

    /* the name added to the names whose entries fade (+0xc0) unless it is
     * held at +0xd8; the first one fades the entries of the array at +0x80
     * over the time and marks the fade active (below; held in line by
     * FUN_00875600 and by FUN_00b61f90 with 0.5) */
    void fadeOut(const Name &name, float time); /* derived name */

    /* the fade started over: unless it is active, the entries of the array
     * at +0x80 faded out at once; then its names and its ignored names
     * emptied and the fade made active for the name "Restart" alone (below;
     * held in line by FUN_00875bd0) */
    void restartFade(); /* derived name */

    /* the level entries are shown from (+0x110) */
    int level() const /* derived name */
    {
        return level110;
    }

    /* 0xb127e0: the guide emptied: its entries hidden, its arrays released,
     * the flags of the guide's conditions cleared and the fade's names
     * emptied (leaf_00b127e0.cpp) */
    friend void FUN_00b127e0(Object016b4ce0 *self, bool stopping);

    /* 0xb12fd0: the entries of the three lists hidden unless stopping, the
     * lists and the held changes released (leaf_013907f0.cpp) */
    friend void FUN_00b12fd0(Object016b4ce0 *self, bool stopping);

    /* 0x13907f0: an entry shown or hidden (leaf_013907f0.cpp) */
    friend void FUN_013907f0(Object016b4ce0 *self, Entry016b4ce0 *entry, bool shown);

    /* 0x8759e0: the script's Guide_Mediate (leaf_008759e0.cpp) */
    friend int FUN_008759e0(lua_State *state);

  private:
    /* the object at +0x98 as arrange() reads it */
    Layout016b4ce0 *layout() const /* derived name */
    {
        return static_cast<Layout016b4ce0 *>(held98.get());
    }

    u8 unknown8; /* +0x8: cleared by the constructor */
    u8 unknown9; /* +0x9: cleared by the constructor */
    u8 unknownA[0x6];
    AtomicRef0045c470<Object016b9108> found10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18;        /* +0x18 */
    /* the five arrays of entries: one append for all of them, called on nothing else (0xb16e40:
     * +0x20 at 0xb1514e, an array of +0x38 at 0xb150c1, +0x50 and +0x68 at 0xb13c17, 0xb13ca4,
     * 0x1390a9f and 0x1390b6e, +0x80 at 0x13906ff), over the destructor every array of counted
     * references shares */
    RefArray0134f620<Entry016b4ce0> entries; /* +0x20 */
    /* +0x38: arrays with their own lock, each made free when Guide_SetGuideNum
     * builds them (`mov dword [r14+r12*8+0x14], 0` at 0xb1561d) */
    Array01343a80<RefArray0134f620<Entry016b4ce0>> arrays38;
    RefArray0134f620<Entry016b4ce0> array50;   /* +0x50 */
    RefArray0134f620<Entry016b4ce0> array68;   /* +0x68 */
    RefArray0134f620<Entry016b4ce0> array80;   /* +0x80 */
    AtomicRef0045c470<Object016b9108> held98;  /* +0x98 */
    Array01343a80<RecordA0016b4ce0> recordsA0; /* +0xa0 */
    FadeNames016b4ce0 fadeB8; /* +0xb8: value-initialised (zeroed whole, then its arrays built) */
    bool holdingF0;           /* +0xf0: the changes are held in the array at +0xf8 */
    u8 unknownF1[0x7];
    Array01343a80<Change016b4ce0> changesF8; /* +0xf8: its block given back by FUN_00ebf3f0,
                                                 the release of an array of elements with no
                                                 destructor (tlg_game_array.h) */
    int level110;   /* +0x110: compared with an entry's level at +0xd4 before it is shown */
    int unknown114; /* +0x114: cleared by the constructor */
};

/* derived name: an entry shown or not after its count changed
 * (FUN_00b16780; leaf_013907f0.cpp) */
void FUN_013907f0(Object016b4ce0 *self, Entry016b4ce0 *entry, bool shown);

/* the append of a reference to one of the guide's arrays: push's instance
 * over the guide's references (leaf_00b16e40.cpp); its seven call sites push to
 * the arrays at +0x38 (an element of it: `lea rdi, [rcx+rax*8]` over the
 * index times 3 at 0xb150b4), +0x50, +0x68 and +0x80 (`sub rdi, -0x80` at
 * 0x13906e9), whose destructor is the one over the root class's references
 * (0x134f620); its users name its explicit instantiation declaration */

/* derived names: an entry moved to a place (func_00b1acf0.cpp): a faded
 * entry (state 4) moves from where it is and is marked moving (6) when it
 * moves; a shown one (2) either takes the place at once with its parts and
 * moves from there, or comes in from across (the settings' +0x64) and is
 * marked coming in (3) */
void FUN_00b1a810(Entry016b4ce0 *entry, const Place016b4ce0 &place);

/* derived names: the guide while it lives (the script functions of
 * FUN_00874ec0 read it) */
extern Object016b4ce0 *D_581e3a8;

/* derived names: the guide's progress, the object the name "_guideProgress"
 * names, of the type D_5833b80 points to: the guide's checksum of its
 * entries' names at +0x24 and their counts at +0x28 (Guide_SaveData,
 * leaf_008757a0.cpp, writes them; Guide_Mediate, leaf_008759e0.cpp, reads
 * them back) */
struct Progress008757a0 : Object016b9108 /* derived name */
{
    int checksum24;              /* +0x24 */
    Array05943280<int> values28; /* +0x28 */
};

extern const Type00503fb0 *D_5833b80; /* derived name: the progress object's type */

/* derived names: the script's Guide_SetNorma, Guide_ResetNorma and
 * Guide_ClearNorma (FUN_008753d0, FUN_008753f0, FUN_008754d0 pass the
 * guide and their state) */
void FUN_00b16110(Object016b4ce0 *self, lua_State *state);
void FUN_00b16380(Object016b4ce0 *self, lua_State *state);
void FUN_00b16940(Object016b4ce0 *self, lua_State *state);

/* derived names: an entry faded out over the time (leaf_00b1aad0.cpp) */
void FUN_00b1aad0(Entry016b4ce0 *entry, bool out, float time);

/* the tests and the fade of countDown() (leaf_00b16780.cpp), written in
 * its order (the base tests state 7 first, `cmp eax, 7` at 0xb16205, as
 * countDown's build does): from the alpha to 255, to 0 with no count left, or
 * to 155 and up by the share of the count left */
inline void Object016b4ce0::setCount(Entry016b4ce0 *entry, int count, bool marked)
{
    const int previous = entry->countC8;
    const bool shown = marked && count > 0;
    entry->countC8 = count;
    FUN_013907f0(this, entry, shown);
    if (!shown || entry->state10 < 2 || previous == count || entry->state10 == 7)
        return;
    if (entry->state10 != 4) {
        entry->waiting16 = 1;
        return;
    }
    entry->waiting16 = 0;
    const float from = entry->alphaEF;
    u8 to;
    if (entry->full17)
        to = 255;
    else if (entry->countC8 <= 0)
        to = 0;
    else if (entry->totalCC < 2)
        to = 255;
    else
        to = u8(float(entry->countC8 - 1) / float(entry->totalCC - 1) * 100.0f + 155.0f);
    entry->fade90.start(from, to);
    if (entry->fade90.active)
        entry->state10 = 5;
}

/* the ignored names searched first (`test ecx, ecx; jns` at 0xb6205f), the
 * entries indexed through at(int) under an unsigned counter (`movsxd rbx,
 * ebx` at 0xb62087) */
inline void Object016b4ce0::fadeOut(const Name &name, float time)
{
    if (fadeB8.ignored.indexOf(name) >= 0)
        return;
    if (fadeB8.active == 0) {
        for (unsigned i = 0; i < array80.size(); ++i)
            FUN_00b1aad0(Entry016b4ce0::of(array80.slot(i).get()), false, time);
        fadeB8.active = 1;
    }
    fadeB8.names.add(name);
}

/* the flag cleared after the entries' loop and set again after the two
 * arrays are emptied (`mov dword [r13+0xb8], 0` at 0x875c2d, `1` at
 * 0x875c55); the name appended in line, the growth through the owner the
 * block's header names (pushOwned: `cmp edx, 0xa` at 0x875ce8) */
inline void Object016b4ce0::restartFade()
{
    if (fadeB8.active == 0) {
        for (unsigned i = 0; i < array80.size(); ++i)
            FUN_00b1aad0(Entry016b4ce0::of(array80.slot(i).get()), false, 0.0f);
    }
    fadeB8.active = 0;
    fadeB8.names.clear(0);
    fadeB8.ignored.clear(0);
    fadeB8.active = 1;
    fadeB8.names.pushOwned(Name("Restart"));
}

/* derived name: the guide emptied (leaf_00b127e0.cpp), with true by stop()
 * and false by the constructor */
void FUN_00b127e0(Object016b4ce0 *self, bool stopping);

/* derived name: the guide's entries hidden (leaf_013907f0.cpp; `test r14b,
 * r14b` on its flag at 0xb13094); Guide_Reset (leaf_00875d70.cpp) calls it
 * with false */
void FUN_00b12fd0(Object016b4ce0 *self, bool stopping);

/* derived name: a counted reference another thread may replace, emptied by
 * stop(); its readers are not traced */
extern AtomicRef0045c470<Object016b9108> D_5832910;

/* derived names: the object the reference at 0x5832910 holds (0x1db8b0
 * sets it from the object at +0x130 of its own; FUN_00b14040 reads the
 * offsets of an entry's parts from +0x34 on): the offset of an entry's
 * first piece (+0x40 across, +0x48 down: FUN_00b15230, 0xb153c3), of its
 * second (+0x54, +0x58), and how far across an entry comes in from (+0x64); the
 * rest is not traced */
struct Settings05832910 : Object016b9108 /* derived name */
{
    u8 unknown24[0x1c];
    float offsetX40; /* +0x40 */
    u8 unknown44[0x4];
    float offsetY48; /* +0x48 */
    u8 unknown4C[0x8];
    float offsetX54; /* +0x54 */
    float offsetY58; /* +0x58 */
    u8 unknown5C[0x8];
    float enterX64; /* +0x64 */
};

#endif
