/* src/include/tlg_game_object016cb108.h: the class whose vtable is at 0x16cb108
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB108_H
#define TLG_GAME_OBJECT016CB108_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_parameters01358c30.h"

/* derived names: a work's default rate, 1/30 s and 30 a second, defined in
 * leaf_01358c30.cpp. Read from another unit, each load is only stored, so
 * the unit stage turns it into an integer load and store (InstCombine's
 * load canonicalization) and the link stage folds it to an integer
 * constant: the two stores then never meet the float run the DAG would
 * merge into one qword (FUN_013589f0 keeps `mov dword [+0x15c]` and `mov
 * dword [+0x160]`, as FUN_00f320c0 does when it resets a work it finds). */
extern const float workInterval;  /* derived name */
extern const float workFrequency; /* derived name */

/* derived names: a work's timing (+0x148 of PaVariableExt, up to its
 * name): zeroed whole by the constructor (two overlapping 16-byte stores
 * over +0x148..+0x164), then reset to one step at the default rate
 * (FUN_013589f0; FUN_00f320c0 resets or makes a work of the array at
 * +0x170 the same way and reads the ints at +0x0 and +0x4) */
struct Timing016cb108 /* derived name */
{
    u8 unknown0[0x8];
    int steps;       /* +0x8 (+0x150): 1 */
    int unknownc;    /* +0xc */
    int unknown10;   /* +0x10 (+0x158): 0 */
    float interval;  /* +0x14 (+0x15c): 1/30 */
    float frequency; /* +0x18 (+0x160): 30 */
};

/* derived names: the work record at +0x148: its timing, its name (+0x164,
 * "DUMMYWORK" when made by PaVariableExt) and a word after it */
struct Work016cb108 /* derived name */
{
    Work016cb108(const Name &name) : timing(), name(name), unknown20(0)
    {
        reset();
    }

    /* one step at the default rate (FUN_00f320c0 calls it on a work it
     * finds by name) */
    void reset() /* derived name */
    {
        timing.steps = 1;
        timing.unknown10 = 0;
        timing.interval = workInterval;
        timing.frequency = workFrequency;
    }

    Timing016cb108 timing;
    Name name;     /* +0x1c */
    int unknown20; /* +0x20 */
};

/* derived names: the second base of PaVariableExt, at +0x28 of it, its
 * fields +0x28..+0xb0: made after the root class and before PaVariableExt's
 * vptr store (FUN_013589f0 stores 0x16cb108 after +0x28..+0xa8), released
 * after PaVariableExt's own members and before the root class (0x1358d70
 * reaches the shared count behind +0xa8 and the tables at +0x58 and +0x68
 * after the reference at +0xb8, with no vptr store before them: the class
 * has no vtable of its own). */
class Base016cb108 /* derived name */
{
  public:
    Base016cb108() : unknown28(0), unknown30(0), parameters(), unknown78() {}

    /* one object less: when the last one goes the tables' names are
     * deleted (0x1359362 to 0x135950b: the count lowered only when it is
     * above zero, read again through the object for the test) */
    ~Base016cb108()
    {
        if (*usersa8 > 0) {
            --*usersa8;
            if (*usersa8 == 0) {
                const int n = parameters.tableCount;
                NameTable016cb108 *table = parameters.tables;
                for (int i = 0; i < n; ++i, ++table) {
                    const int entryCount = table->count;
                    NameEntry016cb108 *entry = table->entries;
                    for (int j = 0; j < entryCount; ++j)
                        entry[j].slot.unbind();
                }
                parameters.unbindNames();
            }
        }
    }

  protected:
    /* derived name: a derived class's constructor hands over its tables
     * and the count of its live objects; the first object made binds every
     * table's names (FUN_00ad8d30, FUN_0057c270: the tables unrolled, their
     * count stored just before), and the destructor 0x1358d70 releases them
     * when the last one goes. The tables and the counts are read once (`mov
     * r13d, [0x17ac708]` before the loop, counted down): the names' stores
     * could reach them otherwise (no type-based aliasing). */
    void attachParameters(int kind, NameTable016cb108 *tables, int tableCount,
                          Parameter01358c30 *entries, int count, int *users) /* derived name */
    {
        parameters.kind18 = kind;
        parameters.tables = tables;
        parameters.tableCount = tableCount;
        parameters.entries30 = entries;
        parameters.count38 = count;
        usersa8 = users;
        if (*usersa8 == 0) {
            const int n = parameters.tableCount;
            NameTable016cb108 *table = parameters.tables;
            for (int i = 0; i < n; ++i, ++table) {
                const int entryCount = table->count;
                NameEntry016cb108 *entry = table->entries;
                for (int j = 0; j < entryCount; ++j)
                    entry[j].slot.bind();
            }
            parameters.bindNames();
        }
        ++*usersa8;
    }

  private:
    u64 unknown28; /* +0x28: zero */
    int unknown30; /* +0x30: zero */
    u8 unknown34[0x4];
    /* +0x38: the tables; the destructor deletes their names once the
     * count behind +0xa8 drops to zero */
    Parameters01358c30 parameters;
    u64 unknown78[0x6]; /* +0x78: zero (two overlapping 32-byte stores) */
    int *usersa8;       /* +0xa8: the count of the derived class's live objects */
};

/* derived names: an element of the array at +0xd8, 16 bytes, its name at
 * +0x8 (0x1359250: `shl rcx, 4; mov edx, [rsi+rcx+8]`, released) */
struct Named016cb108 { /* derived name */
    u64 unknown0;
    Name name; /* +0x8 */
};

/* derived names: an element of the array at +0xf8, 0xa8 bytes (`add rbx,
 * 0xa8` at 0x135915a), the block it owns at +0x0, released and cleared by
 * the holder's destructor */
struct Entry016cb108 { /* derived name */
    void *block;       /* +0x0 */
    u8 unknown8[0xa0];
};

/* derived names: the class whose vtable is at 0x16cb108
 * (config/vtables.derived.base.txt, stored by its constructor FUN_013589f0
 * and by its base-object destructor 0x1358d70), 0x188 bytes (`mov edi,
 * 0x188` before operator new in its creator FUN_005ab9e0), derived from
 * Object016b9108 (0xcb6310 called first) and Base016cb108. The destructor is inline in the
 * base (D45: slot 0, 0x13595e0, is `jmp 0x1358d70`, slot 1, 0x13595f0, calls
 * 0x1358d70 before operator delete); 0x1358d70 is not written, so it is
 * declared here and the classes derived from this one tail-call it from
 * their own destructors (leaf_0057c670.cpp, leaf_00ad8ef0.cpp,
 * leaf_00ad96a0.cpp). Fields from the constructor's stores and the
 * destructor's releases. */
class PaVariableExt : public Object016b9108, public Base016cb108 /* derived name */
{
  public:
    PaVariableExt(const Name &name); /* FUN_013589f0 */
    virtual ~PaVariableExt();        /* 0x1358d70 */

    /* derived names: the five virtuals the class adds to the root's (slots 5
     * to 9 of 0x16cb108, 0x16cb140 to 0x16cb160; the classes over it hold the
     * same ten slots): 1 returned (0x58a0), the word at +0x28 set (0x1343880),
     * two that do nothing (0x1af750) and 0 returned (0x42d0) */
    virtual int paSlot5() const;
    virtual void paSlot6(u64 value);
    virtual void paSlot7();
    virtual void paSlot8();
    virtual int paSlot9() const;

  private:
    int unknownb0; /* +0xb0: zero, stored after the vptr */
    u8 unknownb4[0x4];
    /* +0xb8: a counted reference (the destructor clears it and drops the
     * count, `cmp dword [r+8], 0xdeadc0de`) */
    Ref00503fb0<Object016b9108> heldb8;
    /* +0xc0: counted references, each released by the destructor */
    Array01343a80<Ref00503fb0<Object016b9108>> arrayc0;
    Array01343a80<Named016cb108> arrayd8; /* +0xd8 */
    /* +0xf0: zero; a block the destructor releases */
    void *unknownf0;
    Array01343a80<Entry016cb108> arrayf8; /* +0xf8 */
    u64 unknown110[0x2];                  /* +0x110: zero */
    u64 unknown120;                       /* +0x120: zero */
    int unknown128;                       /* +0x128: 1 */
    int unknown12c;                       /* +0x12c: 1 */
    u64 unknown130[0x2];                  /* +0x130: zero */
    float unknown140;                     /* +0x140: -1 */
    float unknown144;                     /* +0x144: 1 */
    Work016cb108 work;                    /* +0x148 */
    /* +0x170: the works made by name (FUN_00f320c0), each deleted by the
     * destructor */
    Array01343a80<Work016cb108 *> array170;
};

#endif
