/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object00f0e560.h"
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
    virtual ~Object016beca8();

    void FUN_00f0e0d0();
    int FUN_00f0e220(void *bank, int enabled, const Name &name);

  private:
    int parameters[25]; /* +0x20: by the names of D_16becd0, -1 when not given */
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
int FUN_00ebff80(int);          /* derived name */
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

/* derived names: one parameter of a sound as FUN_00efce70 hands it over,
 * 0x38 bytes (`imul rax, 0x38` at 0xefcea6) */
struct Parameter00f0e220 { /* derived name */
    u8 unknown0[0x8];
    const char *name; /* +0x8 */
    u8 unknown10[0xc];
    int value; /* +0x1c */
    u8 unknown20[0x18];
};

/* derived names: the sound runtime's calls FUN_00f0e220 makes, not traced:
 * the handle of the sound of a name in a bank, and the parameters of a
 * handle (their count when the records are null) */
int FUN_00efc210(void *bank, const char *name); /* derived name */
int FUN_00efce70(int handle, u32 kind, int first, Parameter00f0e220 *parameters,
                 u32 count); /* derived name */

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
