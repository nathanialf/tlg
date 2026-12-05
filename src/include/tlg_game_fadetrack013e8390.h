/* src/include/tlg_game_fadetrack013e8390.h: the base of the fading tracks
 * whose first three slots are FUN_013e8390, FUN_013e84b0 and FUN_001af750
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FADETRACK013E8390_H
#define TLG_GAME_FADETRACK013E8390_H

/* derived names: the base of the tracks that add slot 3, one step of a fade:
 * the three slots only. Its vtable's store in the constructors of the tracks
 * is dead before the track's own (FUN_0124bff0 at +0x220). The slots are not
 * written. */
class FadeTrack013e8390 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0; not traced */
    virtual void FUN_013e84b0(); /* slot 1; not traced */
    virtual void FUN_001af750(); /* slot 2; not traced */
};

#endif
