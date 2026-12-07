/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_game_environment00b9ccb0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aeff0.h"

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

/* derived name: made from a source of the type, for the object a name
 * names, with the made-objects counter (leaf_002186c0.cpp) */
void FUN_00cb8d50(const Type00503fb0 *type, int unknown1, Object016b9108 *object,
                  Object016b9108 *source, int serial, int unknown5,
                  int unknown6); /* derived name */

/* derived names: the script C function "EnvMgr_Startup" (FUN_001db8b0
 * registers it through FUN_00c87e30, lea at 0x1e12a7): the default
 * environment ("_default_env", of the environments' type) made again from
 * "_init_env"; true pushed; then of the environments' manager
 * ("EnvironmentMgr", Object016aeff0) the object at +0xc8 given 30 and -1 and
 * part of the settings of the environment at +0xb0, that environment made
 * again from the one at +0xc0, whose settings all go to the object at
 * +0xd0. One result. The C function's own name is unknown. */
// NONMATCHING: 259/264, 1214 bytes as the base, in a mini with func_00cbb000.cpp (threadMayUse in line)
// and func_00503fb0.cpp (kindOf in line) (p9160.sh, round 1445C, 4 compiles); the TLS reads aside (the
// gate relaxes them), one scheduling: the counter's `lock xadd` before the first call's argument copies
// (0x8492c8 has it after `mov rdx, rbx; mov rcx, r15`). A named Name and locals for the arguments
// (compiled once) break the frame.
int FUN_00849160(lua_State *state) /* derived name */
{
    Environment00b9ccb0 *environment = /* derived name */
        findNamed<Environment00b9ccb0>(Name("_default_env", false), D_59391e8);
    FUN_00cb8d50(environment->type, 1, environment, usableNamed(Name("_init_env")),
                 __sync_add_and_fetch(&D_5945a14, 1), 0, 0);
    pushBoolean(state, true);
    Object016aeff0 *manager = static_cast<Object016aeff0 *>(usableNamed(Name("EnvironmentMgr")));
    manager->heldc8.get()->unknown44 = -1;
    manager->heldc8.get()->unknown40 = 30.0f;
    const Settings00b9ccb0 *settings = manager->heldb0.get()->settings;
    manager->heldc8.get()->parameters->unknown70 = settings->unknown150;
    manager->heldc8.get()->parameters->unknowna0 = settings->unknown180;
    manager->heldc8.get()->parameters->unknownb0 = settings->unknown190;
    manager->heldc8.get()->parameters->unknownac = settings->unknown18c;
    manager->heldc8.get()->parameters->unknown50 = settings->unknown1a0;
    manager->heldc8.get()->parameters->unknown60 = settings->unknown1e0;
    FUN_00cb8d50(manager->heldb0.get()->type, 1, manager->heldb0.get(), manager->heldc0.get(),
                 __sync_add_and_fetch(&D_5945a14, 1), 0, 0);
    manager->copySettings(manager->heldc0.get());
    return 1;
}
