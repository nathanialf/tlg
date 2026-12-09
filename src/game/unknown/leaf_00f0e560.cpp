/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00f0e560.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_parameter00f0e220.h"
#include "tlg_sce_kernel.h"

/* FUN_00f0e560 */
/* FUN_00f0e5a0, the deleting destructor, drops the base's vtable store and
 * the clearing before operator delete. Object013cd310's vtable is stored
 * last (0xf0e591): its SoundHandle's destructor is not seen here, so the
 * store stays (CGClass.cpp CanSkipVTablePointerInitialization) and the
 * empty call goes at the link. */
Object00f0e560::~Object00f0e560()
{
    if (next18)
        next18->link10 = link10;
    if (link10)
        *link10 = next18;
    link10 = 0;
    next18 = 0;
}

/* FUN_013cd2a0; its deleting destructor FUN_013cd2e0: Object00f0e560's
 * destructor inlined */
Object016d3650::~Object016d3650() {}

/* derived names: the classes whose vtables are at 0x16beca8 and 0x16bed98
 * (config/vtables.derived.base.txt), entries of an intrusive list over
 * Object00f0e560: each destructor runs the class's own function first
 * (0xf0e0d0, 0xf0e430, below), then the base's, inlined (the entry
 * taken out of its list). */
class Object016beca8 : public Object00f0e560 /* derived name */
{
  public:
    /* made for a sound by FUN_00ebeda0 (0xebeedb on), entered in the sound
     * system's list */
    explicit Object016beca8(Object00f0e560 **head) : Object00f0e560(head), unknown84(0) {}

    virtual ~Object016beca8();

    void FUN_00f0e0d0();
    int FUN_00f0e220(void *bank, int enabled, const Name &name);

    /* the handle of the sound runtime, negative for none */
    int handle() const /* derived name */
    {
        return sound.id;
    }

    /* marked (+0x8 set to 1, 0xebef66) and deleted */
    void discard() /* derived name */
    {
        unknown8 = 1;
        delete this;
    }

  private:
    int parameters[25]; /* +0x20: by the names of D_16becd0, -1 when not given */
    int unknown84;      /* +0x84: 0 from the constructor */
};

/* the calling thread's event queue (tlg_game_creation.h) */
extern __thread SceKernelEqueue D_16dc0a8;

class Object016bed98 : public Object00f0e560 /* derived name */
{
  public:
    virtual ~Object016bed98();

    void FUN_00f0e430();

  private:
    int unknown20; /* +0x20: not zero while the sound below is held */
    int unknown24; /* +0x24: not zero while FUN_00ebff80 has been called for it */
};

/* FUN_00f0e070; its deleting destructor FUN_00f0e1c0 (Object013cd310's
 * vtable stored last, 0xf0e0b9, as in FUN_00f0e560 above) */
Object016beca8::~Object016beca8()
{
    FUN_00f0e0d0();
}

/* FUN_00f0e3d0; its deleting destructor FUN_00f0e500 (Object013cd310's
 * vtable stored last, 0xf0e419, as in FUN_00f0e560 above) */
Object016bed98::~Object016bed98()
{
    FUN_00f0e430();
}

/* derived names: the sound runtime's calls the teardowns make, not traced */
void FUN_00ebff80(u32 slot);    /* derived name */
int FUN_00ebf860(void **block); /* derived name */
int FUN_00efc330(int handle);   /* derived name */

/* derived names: the class's own teardown, called by its destructors and by
 * FUN_00f0e220: with a handle of the sound runtime at +0xc (not negative),
 * the handle goes to FUN_00efc330 until it takes it (a result that is not
 * negative), the thread waiting 100 microseconds after each try (a 100000 ns
 * timer on its queue and one event waited for with a timeout of 100, or
 * where the timer cannot be armed a sleep of 100), then it is set to -1 */
void Object016beca8::FUN_00f0e0d0()
{
    if (sound.id < 0)
        return;
    int result;
    do {
        result = FUN_00efc330(sound.id);
        SceKernelTimespec time;
        time.tv_sec = 0;
        time.tv_nsec = 100000;
        SceKernelUseconds timeout = 100;
        SceKernelEqueue queue = D_16dc0a8;
        if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
            SceKernelEvent event;
            int count = 0;
            sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
        } else {
            sceKernelUsleep(100);
        }
    } while (result < 0);
    sound.id = -1;
}

/* derived names: the class's own teardown, called by its destructors and at
 * 0xebbcad: with a handle of the sound runtime at +0xc (not negative), what
 * it holds is given back (FUN_00ebff80 with 0 and 1 when +0x24 is set; the
 * block FUN_00ebf860 hands back released to its owner), then the handle
 * goes to FUN_00efc330 and is set to -1 */
void Object016bed98::FUN_00f0e430()
{
    if (sound.id < 0)
        return;
    if (unknown20) {
        if (unknown24) {
            FUN_00ebff80(0);
            FUN_00ebff80(1);
            unknown24 = 0;
        }
        void *block = 0;
        if (FUN_00ebf860(&block) >= 0)
            FUN_00ebf3f0(block);
        unknown20 = 0;
    }
    FUN_00efc330(sound.id);
    sound.id = -1;
}

/* derived name: the sound runtime's call FUN_00f0e220 makes, not traced: the
 * handle of the sound of a name in a bank */
int FUN_00efc210(void *bank, const char *name); /* derived name */

/* the names of the parameters Object016beca8 keeps, in its order
 * (generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
static const char *D_16becd0[25] = {
#include "gen/D_16becd0.inc"
};

/* FUN_00f0e220 */
// NONMATCHING: 43/103, 418 bytes = base, two compiles (the int return gave the tail's `shr 0x1f; xor
// 1`). Residual: the base tests the parameter count twice (`test eax; js` to the tail, `jle` to the
// loop's exit block, which reloads the stack guard's address into r15); here the two tests fold into
// one `jle`, and the registers differ from the prologue on (guard in rbx, not r15). Lead: what
// keeps the loop's exit block apart from the tail in the base (the guard's false edge).
/* derived names: the entry bound to the sound of a name in a bank: what it
 * held given back first; with a bank and `enabled`, the handle of the sound
 * kept at +0xc and every parameter it has whose name is one of D_16becd0
 * kept in its place (-1 for the rest); 1 when the entry has a sound */
int Object016beca8::FUN_00f0e220(void *bank, int enabled, const Name &name)
{
    FUN_00f0e0d0();
    if (!bank || !enabled)
        return 0;
    sound.id = FUN_00efc210(bank, name.string());
    for (u32 i = 0; i < 25; ++i)
        parameters[i] = -1;
    if (sound.id >= 0) {
        const int count = FUN_00efce70(sound.id, 0, 0, 0, 0);
        if (count >= 0) {
            for (int i = 0; i < count; ++i) {
                Parameter00f0e220 parameter;
                FUN_00efce70(sound.id, 0, i, &parameter, 1);
                for (u32 j = 0; j < 25; ++j) {
                    if (strcmp(parameter.name, D_16becd0[j]) == 0)
                        parameters[j] = parameter.value;
                }
            }
        }
    }
    return sound.id >= 0;
}

/* derived names: the record FUN_00efc9f0 fills for an index of a handle
 * (0x58 bytes, cleared first at 0xefca25): its name at +0x8 */
struct Info00efc9f0 { /* derived name */
    int unknown0;
    const char *name; /* +0x8 */
    u64 unknown10;    /* +0x10 */
    u8 unknown18[0x40];
};

/* derived name: the sound runtime's record of an index of a handle (not
 * written); negative when there is none */
int FUN_00efc9f0(int handle, int index, Info00efc9f0 *info); /* derived name */

/* derived names: the bank a sound plays from and whether it may */
struct Bank00ebeda0 { /* derived name */
    void *bank;       /* +0x0 */
    int enabled;      /* +0x8 */
};

struct BankHolder00ebeda0 { /* derived name */
    u8 unknown0[0x28];
    Bank00ebeda0 bank; /* +0x28 */
};

/* derived names: the objects of the type at 0x5949080, a sound: the holder
 * of its bank at +0x38, its name at +0x40 and its entry at +0x48, made on
 * the first use */
class Sound05949080 : public Object016b9108 /* derived name */
{
  public:
    const Bank00ebeda0 *bank() const /* derived name */
    {
        return holder38 ? &holder38->bank : 0;
    }

    /* the entry, made bound to the sound in its bank the first time; null
     * when there is no bank or it cannot be bound */
    Object016beca8 *entry(); /* derived name */

  private:
    u8 unknown24[0x38 - 0x24];
    BankHolder00ebeda0 *holder38; /* +0x38 */
    Name name40;                  /* +0x40 */
    Object016beca8 *entry48;      /* +0x48 */
};

extern const Type00503fb0 *D_5949080;

/* derived names: the sound system the game holds at +0x100, its entries'
 * list at +0x2a0 */
struct SoundSystem00ebeda0 { /* derived name */
    u8 unknown0[0x2a0];
    Object00f0e560 *entries2a0; /* +0x2a0 */
};

struct Game00ebeda0 { /* derived name */
    u8 unknown0[0x100];
    SoundSystem00ebeda0 *sound100; /* +0x100 */
};

extern Game00ebeda0 *D_5938c40;

inline Object016beca8 *Sound05949080::entry()
{
    if (!entry48) {
        const Bank00ebeda0 *source = bank();
        if (!source)
            return 0;
        SoundSystem00ebeda0 *system = D_5938c40->sound100;
        Object016beca8 *made = new Object016beca8(&system->entries2a0);
        if (made->FUN_00f0e220(source->bank, source->enabled, name40))
            entry48 = made;
        else
            made->discard();
    }
    return entry48;
}

/* derived name: slot 28 of the vtable at 0x16be9a8 (Object00eb3c90's) */
struct Object00ebeda0; /* derived name */

/* derived names: the name of the index-th entry of the sound a name names
 * (FUN_00efc9f0's record), null when there is no such sound, it has no
 * handle or no such index */
// NONMATCHING: 150/151 in a mini with func_00503fb0.cpp (kindOf inlined; single unit it stays a call), 552 bytes
// as the base: the bound entry's path jumps past the null test of the entry (`jmp` to the `js` test) where the
// base's goes to it (0xebef64 to 0xebef7b): here JumpThreading knows the new entry is not null on that edge (LVI's
// InstructionDereferencesPointer in the call's block, LazyValueInfo.cpp:610 of 3.7.1), in the base it does not
// (3 compiles, round 1105D)
// Round 1657E (the unit's and the link's IR read, no source compile): the edge is threaded by the
// UNIT's second jump threading, after GVN made the reload of entry48 a phi (made on the bound edge,
// the reload after discard(), the first load when the entry was there). The base threads the third
// (`jne 0xebef82` at 0xebeeb2: the entry that was there goes past the test) and not the first, so
// at every jump threading after that phi existed no block between the allocation and the store
// held a store through the new entry: the constructor's stores were not yet in line at the unit
// stage. Not tried: the constructor out of line at the unit stage (another unit's, inlined by the
// link); the link's own jump threading would then have to leave the edge, which the same rule
// says it does not, so the form is not predicted to work as it stands. Unfinished.
const char *FUN_00ebeda0(Object00ebeda0 *self, const char *name, int index) /* derived name */
{
    Sound05949080 *sound = findNamed<Sound05949080>(Name(Name::intern(name)), D_5949080);
    if (!sound)
        return 0;
    Object016beca8 *entry = sound->entry();
    if (!entry || entry->handle() < 0)
        return 0;
    Info00efc9f0 info;
    if (FUN_00efc9f0(entry->handle(), index, &info) < 0)
        return 0;
    return info.name;
}

/* derived name: the index of an entry of a handle by its name
 * (leaf_00efa740.cpp); negative when there is none */
int FUN_00efc7a0(u32 id, const char *name, u32 *resource); /* derived name */

/* derived name: slot 25 of the vtable at 0x16be9a8 (Object00eb3c90's) */
struct Object00ebe480; /* derived name */

/* derived names: the +0x10 of the entry of a key of the sound a name names
 * (FUN_00efc7a0's index, FUN_00efc9f0's record), 0 when there is no such
 * sound, it has no handle or no such entry */
// NONMATCHING: 158/159 in a mini with func_00503fb0.cpp and leaf_00efa740.cpp, 582 bytes as the
// base: FUN_00ebeda0's residual (the bound entry's path jumps past the entry's null test, `jmp`
// 0x1e5 where the base's goes to 0xebe65d)
u64 FUN_00ebe480(Object00ebe480 *self, const char *name, const char *key) /* derived name */
{
    Sound05949080 *sound = findNamed<Sound05949080>(Name(Name::intern(name)), D_5949080);
    if (!sound)
        return 0;
    Object016beca8 *entry = sound->entry();
    if (!entry)
        return 0;
    const int handle = entry->handle();
    if (handle < 0)
        return 0;
    const int index = FUN_00efc7a0(handle, key, 0);
    if (index < 0)
        return 0;
    Info00efc9f0 info;
    if (FUN_00efc9f0(handle, index, &info) < 0)
        return 0;
    return info.unknown10;
}
