/* src/game/demo_state.cpp: what the first entry of a holder's list plays. The
 * two have no address of their own in the base: the link inlines them at each
 * caller (FUN_00402f30 at 0x402f55 to 0x402fb1 and FUN_00a8fd10 at 0xa8fd35 to
 * 0xa8fd91). There the answers are bytes widened after the join (`setb dl;
 * movzx edx, dl`), and the flag just stored is read again only where it was set
 * before (`test edx, edx; sete cl; test eax, eax; jne`): calls stood between
 * when the callers' own unit was compiled. */
#include "tlg_game_object016b2930.h"

bool Holder00a8fd10::isDemoPlaying() const /* derived name */
{
    const Entry00a8fd10 *entry = first();
    return entry ? entry->kind >= 36 && entry->kind <= 38 : false;
}

bool Holder00a8fd10::isKind1() const /* derived name */
{
    const Entry00a8fd10 *entry = first();
    return entry ? entry->kind == 1 : false;
}
