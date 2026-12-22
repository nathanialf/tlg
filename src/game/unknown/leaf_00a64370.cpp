/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b6bc8.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class whose vtable is at 0x16b22e0
 * (config/vtables.derived.base.txt; its constructor 0xa64050 registers the
 * Subtitle_ script C functions through FUN_00c87e30), over Object016c81c0,
 * with the subtitles' object at +0x98 (the one the pointer at 0x5828450 holds
 * for the C functions: leaf_00a645a0.cpp, leaf_00a64680.cpp; its functions
 * 0xb728c0 to 0xb738b0, its destructor 0xb724e0, the class at 0x16b6bc8,
 * tlg_game_object016b6bc8.h).
 * The destructor (0xa64370;
 * its deleting one 0xa64410) stops the member (0xb728c0), takes the four C
 * functions' names back from the script registry at +0x40 of the object the
 * pointer at 0x5938c40 holds (FUN_00c89a10, as leaf_00a07bd0.cpp, the
 * registry read once and not tested), and clears the pointer to the member. */
extern Object016b6bc8 *D_5828450;
extern Type059458a8 *D_5828448; /* derived name: the class's type */

/* the script C functions registered (leaf_00a644b0.cpp, leaf_00a645a0.cpp,
 * leaf_00a645c0.cpp, leaf_00a64680.cpp) */
int FUN_00a644b0(lua_State *state); /* derived name */
int FUN_00a645a0(lua_State *state); /* derived name */
int FUN_00a645c0(lua_State *state); /* derived name */
int FUN_00a64680(lua_State *state); /* derived name */

class Object016b22e0 : public Object016c81c0 /* derived name */
{
  public:
    Object016b22e0(const Name &name) : Object016c81c0(name, 0xffffffff, 0, 0), subtitles()
    {
        Object016b89c8 *functions = D_5938c40->functions;
        FUN_00c87e30(functions, "Subtitle_Start", FUN_00a644b0, "Subtitle_Start(name)");
        FUN_00c87e30(functions, "Subtitle_End", FUN_00a645a0, "Subtitle_End()");
        FUN_00c87e30(functions, "Subtitle_PreLoad", FUN_00a645c0, "Subtitle_PreLoad(name)");
        FUN_00c87e30(functions, "Subtitle_SetParam", FUN_00a64680, "Subtitle_SetParam()");
        D_5828450 = &subtitles;
    }

    virtual ~Object016b22e0();

  private:
    Object016b6bc8 subtitles; /* +0x98 */
};

Object016b22e0::~Object016b22e0()
{
    subtitles.FUN_00b728c0();
    Object016b89c8 *registry = D_5938c40->functions;
    FUN_00c89a10(registry, "Subtitle_Start");
    FUN_00c89a10(registry, "Subtitle_End");
    FUN_00c89a10(registry, "Subtitle_PreLoad");
    FUN_00c89a10(registry, "Subtitle_SetParam");
    D_5828450 = 0;
}

/* derived name: the creator of Object016b22e0, of FUN_00509e20's shape and
 * signature: the object's 0x168 bytes are allocated, the creation lock
 * taken, the type's record left for Object016b9108's constructor, and the
 * object constructed in place, its constructor in line.
 * The two reads of the thread's heap (0xa641fa, 0xa6425b) are
 * currentHeapIndex() (leaf_0139e0d0.cpp) inlined at the link. */
Object016b9108 *FUN_00a64050(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b22e0));
    D_59458a4.lock();
    D_59458a8 = D_5828448;
    return new (memory) Object016b22e0(name);
}
