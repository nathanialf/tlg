/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_block.h"
#include "tlg_game_debugprinter059386f8.h"
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_emitters05938c40.h"
#include "tlg_game_gui00c67ff0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object00d317f0.h"
#include "tlg_game_object016b86e0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b7c28.h"
#include "tlg_game_object016b8560.h"
#include "tlg_game_object016b9a08.h"
#include "tlg_game_object016ba058.h"
#include "tlg_game_object016bae90.h"
#include "tlg_game_table00ca41c0.h"
#include "tlg_game_trophies00cb5f90.h"

/* the six names of the function's static list, the base's own strings */
extern const char D_15b6d8e[16];
extern const char D_15b6d9e[15];
extern const char D_15b6dad[15];
extern const char D_15b6dbc[14];
extern const char D_15b6dca[19];
extern const char D_15b6ddd[15];

extern Command05938c40 D_17ac7d0; /* derived name: the command "module" */
extern Command05938c40 D_17ac7f0; /* derived name: the command "particle" */

extern Object016b8560 *D_5938c30; /* derived name: the electricity effect's settings in use */

Object016b9108 *FUN_00cffee0(); /* derived name: the task manager made (leaf_00cffee0.cpp) */

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* derived name: a command added to the game's commands unless one of its
 * name is there (as func_00cbb000.cpp's; in line at nine places here, the
 * first at 0xc32ab2) */
static inline void addCommand(const char *name, Command05938c40 *command)
{
    Object013b3a80 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!game->commands->find(name, &found))
        FUN_00c521e0(game->commands, name, command);
}

/* in line at the one place that makes one (0xc329d6 to 0xc32afd) */
inline Pool00cb5ce0::Pool00cb5ce0()
{
    mutex.create("mdulemgrMutex");
    addCommand("module", &D_17ac7d0);
}

/* in line at the one place that makes one (0xc334ae to 0xc3354f) */
inline Emitters05938c40::Emitters05938c40()
{
    addCommand("particle", &D_17ac7f0);
}

/* in line at the one place that makes one (0xc33812 to 0xc3397f) */
inline Dispatcher00c644d0::Dispatcher00c644d0()
    : routes(), blocks(0), freeRoutes(0), routesPerBlock(256), routeSize(sizeof(Route00c644d0)),
      routeCount(0)
{
    D_59396d0 = this;
    mutex.create("_events");
}

/* in line at the one place that makes one (0xc33990 to 0xc339e2) */
inline TitleId05938c40::TitleId05938c40() : text()
{
    snprintf(text, 12, "%s_00", D_5938c40->unknownf70->string10);
}

/* FUN_00c32940, slot 17 of the base's vtable (0x16c8128): the game's set-up
 * (0x3f3a bytes): its parts made one after another under the third heap,
 * then each set up; 0 at the first failure. The derived class's own slot 17
 * (FUN_00cff180) calls it and tests its answer at 0xcff6dd. */
// NONMATCHING: only the first parts are written (0xc32940 to 0xc33afc)
int Object00c324b0::slot17()
{
    ThreadHeapScope05943280 scope(D_5943280[2].get());
    if (!modules)
        modules = new Pool00cb5ce0;
    unknown38 = new Member05938c40_38;
    printers[0] = new Object059386f8;
    printers[1] = new Object059386f8;
    guis[0] = new Gui00c67ff0;
    guis[1] = new Gui00c67ff0;
    pads[0] = new Object016b86e0(unknownf70->unknown2c, 0);
    pads[1] = new Object016b86e0(unknownf70->unknown2c, 1);
    world.set(World05938c40::find(D_5945a38, Name("_world")));
    unknowna8 = new Object00d317f0;
    functions = new Object016b89c8;
    emitters = new Emitters05938c40;
    objects = new Table00ca41c0;
    tasks = static_cast<Object016c8208 *>(FUN_00cffee0());
    unknownb8 = new Object016b7c28;
    snoopers = new Object016b9a08;
    snoopers->create();
    holderc0 = new Object00d1da30;
    unknownc8 = new Object05938c40_c8;
    links = new Dispatcher00c644d0;
    unknownf50 = new Save05938c40;
    unknownf60 = new TitleId05938c40;
    trophies = new Trophies00cb5f90;
    unknowne0 = new Object05938c40_e0;
    D_5938c30 = Object016b8560::find(D_5945a38, Name("_default_electricity_effect_s", false));
    addReference(D_5938c30);
    if (!tasks->slot5(0x1000))
        return 0;
    /* the resource manager's six textures by name (0xc33d91; guard
     * 0x5948a20); the list's compiler-written destructor is FUN_00d459f0
     * (registered at 0xc33eb9), which releases the names from the last to
     * the first */
    static const Name D_5948a30[] = {Name(D_15b6d8e), Name(D_15b6d9e), Name(D_15b6dad),
                                     Name(D_15b6dbc), Name(D_15b6dca), Name(D_15b6ddd)};
    return 1;
}
