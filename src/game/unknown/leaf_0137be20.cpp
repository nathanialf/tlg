/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc6c0.h"

/* derived names: the destructor of the class at 0x16cc6c0, run by slot 0
 * (0x137bf60) as a tail call and by the derived classes' destructors
 * (0x137c190, FUN_01380670): the counted reference at +0x20 released, then
 * the base at +0x10's (Object016cc450's vptr stored, its reference at +0x18
 * released). */
Object016cc6c0::~Object016cc6c0() {}

Object016cc6c0::Object016cc6c0(Object016b9108 *owner, const Request016cc6c0 &request)
    : Object016cc450(owner), unknown20(request.held)
{
}
