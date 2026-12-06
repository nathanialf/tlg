/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_event00858740.h"
#include "tlg_game_string01342e50.h"

/* derived names: a callback of the handler table the function at 0x851260
 * fills, FUN_00858740's sibling: it joins the part of the event's path after
 * its last slash (all of it when there is none) and the event's name as
 * "<a>/<b>", makes a Name of that and hands a copy of it to FUN_00cb8790 with
 * the object the pointer at 0x57ca270 holds and the visitor FUN_00217db0;
 * returns 1. Its first parameter is unused and not traced. */
struct Registry057ca270; /* derived name */

extern Registry057ca270 *D_57ca270;

struct Object00217db0;                                      /* derived name */
int FUN_00217db0(Object00217db0 *object, const Name &name); /* derived name */
void FUN_00cb8790(Registry057ca270 *registry, int (*visit)(Object00217db0 *, const Name &),
                  const Name &name); /* derived name */

int FUN_008585f0(void *, const Event00858740 *event) /* derived name */
{
    const char *path = event->path.string();
    const char *slash = strrchr(path, '/');
    String01342e50 text;
    text.format("%s/%s", slash ? slash + 1 : path, event->name.string());
    Name name(text);
    Name copy(name);
    FUN_00cb8790(D_57ca270, FUN_00217db0, copy);
    return 1;
}
