/* src/include/tlg_game_links00aabe40.h: the tables of links between names
 * a holder of D_5829020's type keeps at +0x138, which the script C
 * functions FUN_00aabe40 and FUN_00aac0d0 read (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LINKS00AABE40_H
#define TLG_GAME_LINKS00AABE40_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_namelists01347f20.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

class Object016b85e0;
struct GameObjectExt; /* tlg_game_gameobjectext.h */

/* a link from a name to another, one entry of a table of 256 buckets (the
 * key's index is its hash, its low byte the bucket): the tables at +0x120
 * and +0x1160, both set by FUN_00ab2b50 (0xaabd50, 0xaacffe) */
struct Link00aabe40 {   /* derived name */
    unsigned hash;      /* +0x0 */
    Name name;          /* +0x4: the key */
    Name value;         /* +0x8: the name it links to */
    Link00aabe40 *next; /* +0x10 */
};

/* what an instruction holds (+0x8 of it, 0x28 bytes, cleared whole when
 * made: `vmovups [r14+8], ymm0; mov qword [r14+0x28], 0` at 0xaaabf2): the
 * four values FUN_00aaa750 is given, the time and the number of updates since
 * then (both cleared with them; FUN_00aab080 adds to them, `vaddss` at
 * 0xaab30b, `lea ecx, [rax+1]` at 0xaab31b), a hold time (FUN_00aaac60 sets
 * it; -1 when new) and the time counted against it, the pair cleared while
 * the int at +0x28 is set (FUN_00aaadc0). FUN_00aab080 takes the
 * instruction out when a time or the count is reached. Offsets from the
 * instruction's own */
struct InstructionData00aaadc0 { /* derived name */
    float unknown8;              /* +0x8: summed into the object's event level */
    float unknownc;              /* +0xc: how long it lasts after +0x14, no end when negative */
    int unknown10;               /* +0x10: how many updates it lasts, no end when negative */
    float unknown14;             /* +0x14: the time before it counts */
    float unknown18;             /* +0x18: the time since it was given */
    int unknown1c;               /* +0x1c: the updates since it was given */
    float value;                 /* +0x20: the hold time, none when negative */
    float unknown24;             /* +0x24: the time held */
    int unknown28;               /* +0x28 */
    int unknown2c;               /* +0x2c: its object's name was put at the links' +0xe0 */
};

/* an instruction of an interest (16 buckets of 0x38-byte entries, its next
 * at +0x30) */
struct Instruction00aaadc0 {      /* derived name */
    u32 hash;                     /* +0x0 */
    Name name;                    /* +0x4 */
    InstructionData00aaadc0 data; /* +0x8 */
    Instruction00aaadc0 *next;    /* +0x30 */
};

/* an entry of a level's table of interests (64 buckets): the name of an
 * object and the table of its instructions, which it owns (0xaab589: the
 * table destroyed and freed, then the name released, where FUN_00aab080
 * takes an entry out) */
struct Interest00aaadc0 { /* derived name */

    Interest00aaadc0() {}

    ~Interest00aaadc0()
    {
        delete instructions;
    }

    u32 hash;                                         /* +0x0 */
    Name name;                                        /* +0x4 */
    NameTable<Instruction00aaadc0, 16> *instructions; /* +0x8 */
    Interest00aaadc0 *next;                           /* +0x10 */
};

typedef NameTable<Interest00aaadc0, 64> Interests00aaadc0; /* derived name */

/* also the interest system, the class registered "Ai2InterestSystem" (the
 * type D_582a7a0, FUN_00a9fcb0, under the root class): the same pointer at
 * +0x138 of a holder of D_5829020's type goes to FUN_00aaadc0 (FUN_00aae230)
 * and to FUN_00aaac60 (FUN_00aad580; Object016a9518's slot 7 hands it
 * Object003319f0's +0x138), which reads the buckets at +0x120 and the
 * tables at +0x1988/+0x1ba8 through one register (0xaaac92, 0xaaad44) */
class Object00aabe40; /* Ai2InterestObject, below */

struct Links00aabe40 : Object016b9108 { /* derived name */

    const Link00aabe40 *find(const Name &key) const
    {
        for (const Link00aabe40 *link = links.buckets[key.index & 0xff]; link; link = link->next) {
            if (link->hash == key.index && link->name == key)
                return link;
        }
        return 0;
    }

    u8 unknown24[0x4];
    /* +0x28 to +0x60: eight references to interest objects, each emptied when
     * its object is taken out (FUN_00aa91f0: `cmp qword [r15+0x28], r12` and
     * the exchange at 0xaa93c1, seven more after it) */
    AtomicRef0045c470<Object00aabe40> unknown28; /* +0x28: its type read by FUN_0032f230 */
    AtomicRef0045c470<Object00aabe40> target;    /* +0x30: the target (FUN_00aba610) */
    AtomicRef0045c470<Object00aabe40> unknown38;
    AtomicRef0045c470<Object00aabe40> unknown40;
    AtomicRef0045c470<Object00aabe40> unknown48;
    AtomicRef0045c470<Object00aabe40> unknown50;
    AtomicRef0045c470<Object00aabe40> unknown58;
    AtomicRef0045c470<Object00aabe40> unknown60;
    u8 unknown68[0x38];
    /* +0xa0: every interest object, held (FUN_00aa91f0 takes one out); its
     * count is room enough for any list's objects (FUN_00aac0d0) and at most
     * 255 are added to (0xaabb89); its lock, at +0xb4, is held around the
     * append (0xaabba7, 0xaabd33). The typed layer's array: its append is
     * FUN_00ab2a90, one of the layer's instances, called at both its sites
     * (0xaabcb3 and in FUN_00aa55a0) */
    RefArray0134f620<Object00aabe40> objects;
    u8 unknownb8[0x28];
    /* +0xe0: the name of the last object an instruction with its int at +0x28
     * set began to count for (0xaab49a, 0xaab511) */
    Name unknowne0;
    u8 unknowne4[0x4];
    int unknowne8; /* +0xe8: tested by FUN_0032f230 */
    u8 unknownec[0x34];
    /* +0x120: the links from an entity's name (Ai2InterestObject's
     * "sensorEntityName") */
    NameTable<Link00aabe40, 256> links;
    /* +0x940: the interest objects' names by their type */
    NameTable<Entry01347f20, 256> lists;
    NameTable<Link00aabe40, 256> table1160; /* +0x1160: a third table, set by FUN_00aace90 */
    u8 unknown1980[0x8];
    Interests00aaadc0 level0; /* +0x1988: the interests of level 0 */
    Interests00aaadc0 level1; /* +0x1ba8: and of level 1 */
};

/* the holder (of D_5829020's type) and its links at +0x138 */
class Holder00aabe40 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x2c];
    float x, y, z; /* +0x50: its position */
    u8 unknown5c[0x14];
    u8 record70[0xc8];    /* +0x70: handed to FUN_00ab5110 with a path (FUN_00ab68f0); not traced */
    Links00aabe40 *links; /* +0x138 */
    u8 unknown140[0x1e0];
    u8 record320[0x110]; /* +0x320: its address put in a path's +0x258 (FUN_00ab68f0) */
    void *unknown430;    /* +0x430: put in the path's +0x260 (FUN_00ab68f0) */
};

static_assert(__builtin_offsetof(Links00aabe40, objects) == 0xa0, "the objects' offset");
static_assert(__builtin_offsetof(Links00aabe40, unknowne8) == 0xe8, "the int's offset");
static_assert(__builtin_offsetof(Links00aabe40, lists) == 0x940, "the lists' offset");
static_assert(__builtin_offsetof(Links00aabe40, level0) == 0x1988, "the levels' offset");
static_assert(__builtin_offsetof(Holder00aabe40, links) == 0x138, "the links' offset");
static_assert(__builtin_offsetof(Holder00aabe40, record320) == 0x320, "the record's offset");
static_assert(__builtin_offsetof(Holder00aabe40, unknown430) == 0x430, "the pointer's offset");

/* the object a link names, of D_582a300's type (as leaf_00aac4b0.cpp's):
 * FUN_00a9af80 registers the type (FUN_00cbb0e0 at 0xa9e818: the name
 * "Ai2InterestObject", the root as parent, the size 0xd0) with the field
 * records named in quotes below; the other names are derived */
class Object00aabe40 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    /* +0x28: "Entity", the node whose component FUN_00ab0250 looks up
     * (0xab0528) */
    AtomicRef0045c470<Object016b85e0> node28;
    AtomicRef0045c470<GameObjectExt> gameObjectExt; /* +0x30: "GameObjectExt" */
    /* +0x38: "sensorEntityName", the name FUN_00ab06d0 pushes */
    Name sensorEntityName;
    Name gameObjectName; /* +0x3c: "gameObjectName" */
    Name type;           /* +0x40: "type" */
    Name instEntityName; /* +0x44: "instEntityName" */
    u8 unknown48[0x8];
    Float4 pos;             /* +0x50: "pos", its position (record kind 7) */
    Float4 rotation;        /* +0x60: "rotation" (record kind 7) */
    float distance;         /* +0x70: "distance" */
    Name levelParam;        /* +0x74: "levelParam" */
    float level;            /* +0x78: "level" */
    float baseLevel;        /* +0x7c: "baseLevel" */
    float eventLevel;       /* +0x80: "eventLevel" */
    float distanceLevel;    /* +0x84: "distanceLevel" */
    float inflateLevel;     /* +0x88: "inflateLevel" */
    int levelState;         /* +0x8c: "levelState" */
    float stateElapsedTime; /* +0x90: "stateElapsedTime" */
    u8 unknown94[0x4];
    /* +0x98: "Ai2InstabilityEvaluator", a reference */
    Object016b9108 *instabilityEvaluator;
    float gazeLevel;            /* +0xa0: "gazeLevel" */
    float gazeEventLevel;       /* +0xa4: "gazeEventLevel" */
    float gazeInflateLevel;     /* +0xa8: "gazeInflateLevel" */
    u32 recognitionFlags;       /* +0xac: "recognitionFlags" */
    u32 recognitionCauseFlags;  /* +0xb0: "recognitionCauseFlags" */
    float unsenseElapsedTime;   /* +0xb4: "unsenseElapsedTime" */
    float lostStateElapsedTime; /* +0xb8: "lostStateElapsedTime" */
    int requestRemove;          /* +0xbc: "requestRemove", set to 1 by FUN_00aaf170 */
    float debugLevel;           /* +0xc0: "debugLevel" */
    float debugGazeLevel;       /* +0xc4: "debugGazeLevel" */
    u8 unknownc8[0x8];
};

static_assert(__builtin_offsetof(Object00aabe40, node28) == 0x28 &&
                  __builtin_offsetof(Object00aabe40, gameObjectExt) == 0x30 &&
                  __builtin_offsetof(Object00aabe40, sensorEntityName) == 0x38 &&
                  __builtin_offsetof(Object00aabe40, instEntityName) == 0x44 &&
                  __builtin_offsetof(Object00aabe40, pos) == 0x50 &&
                  __builtin_offsetof(Object00aabe40, rotation) == 0x60 &&
                  __builtin_offsetof(Object00aabe40, levelParam) == 0x74 &&
                  __builtin_offsetof(Object00aabe40, stateElapsedTime) == 0x90 &&
                  __builtin_offsetof(Object00aabe40, instabilityEvaluator) == 0x98 &&
                  __builtin_offsetof(Object00aabe40, recognitionFlags) == 0xac &&
                  __builtin_offsetof(Object00aabe40, requestRemove) == 0xbc &&
                  __builtin_offsetof(Object00aabe40, debugGazeLevel) == 0xc4 &&
                  sizeof(Object00aabe40) == 0xd0,
              "Ai2InterestObject");

extern Type00503fb0 *D_582a300; /* the class asked for */

/* the set of a table of links is compiled once, in its own unit
 * (func_00ab2b50.cpp), and called by both its users (FUN_00aaba60,
 * FUN_00aace90) */
extern template void NameTable<Link00aabe40, 256>::setCopy<const Name &>(const Name &, unsigned,
                                                                         const Name &);

/* appends to `found` each object of the list linked from the name whose
 * index is `key` (FUN_00aa9b10) */
void FUN_00aa9b10(Links00aabe40 *links, Array05943280<Object016b9108 *> *found, unsigned key,
                  int unknown, int all);

/* whether something stands between a node and the interest (leaf_00aba240.cpp) */
int FUN_00aba240(Object016b85e0 *node, const Object00aabe40 *interest);
/* whether the interest is the one another owner aims at (leaf_00aba610.cpp) */
int FUN_00aba610(const Object00aabe40 *interest);

#endif
