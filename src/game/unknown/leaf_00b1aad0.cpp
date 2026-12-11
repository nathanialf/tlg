/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"

/* derived names: the alphas cleared at once */
static inline void clearAlphas(Entry016b4ce0 *entry) /* derived name */
{
    entry->alphaEF = 0;
    entry->piece100.alpha = 0;
    entry->piece1A0.alpha = 0;
    entry->piece1F8.alpha = 0;
    entry->piece248.alpha = 0;
    entry->piece150.alpha = 0;
}

/* derived names: the fade's handler run with the change and the length,
 * the int at +0x88 cleared first */
static inline void notifyFade(Entry016b4ce0 *entry, bool changed, float length) /* derived name */
{
    entry->unknown88 = 0;
    if (entry->onFade68)
        (entry->handler18.*entry->onFade68)(changed, length);
}

/* derived names: an entry shown (state 2 and up) faded out over the time.
 * One already fading out (state 7) fades again only when the time is
 * shorter than what is left of its fade, its alphas cleared at once for a
 * time of 0, and is marked changed when `out` is given; any other starts
 * the fade (its alphas cleared at once when the fade does not run), takes
 * state 7 and keeps `out` as its change. The handler at +0x68, when there
 * is one, is run with the change and the fade's length (the time given,
 * for a new fade). */
void FUN_00b1aad0(Entry016b4ce0 *entry, bool out, float time)
{
    if (entry->state10 < 2)
        return;
    if (entry->state10 == 7) {
        if (entry->fade90.length - entry->fade90.time > time) {
            entry->fade90.start(entry->alphaEF, 0.0f, time);
            if (time == 0.0f)
                clearAlphas(entry);
            entry->waiting16 = 0;
        }
        if (out)
            entry->changedD1 = 1;
        notifyFade(entry, entry->changedD1, entry->fade90.length);
        return;
    }
    entry->fade90.start(entry->alphaEF, 0.0f, time);
    if (!entry->fade90.active)
        clearAlphas(entry);
    entry->waiting16 = 0;
    entry->state10 = 7;
    entry->changedD1 = out;
    notifyFade(entry, entry->changedD1, time);
}
