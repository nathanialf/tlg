/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"

/* FUN_00c63e20: the hash is the name's index; the entry is looked for by it
 * alone, then taken out by a second walk of the bucket */
Handler004acae0 Dispatcher00c644d0::setHandler(const Name &name, Handler004acae0 handler)
{
    unsigned hash = name.index;
    HandlerEntry004acf60 *entry = handlers.findByHash(hash);
    if (!entry) {
        if (handler)
            handlers.setByHash(name, hash, handler);
        return 0;
    }
    Handler004acae0 old = entry->value;
    if (handler)
        entry->value = handler;
    else
        handlers.removeByHash(hash);
    return old;
}
