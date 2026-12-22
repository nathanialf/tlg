/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"

/* derived names: the scene's root of leaf_001b25e0.cpp: a named object of the
 * type D_5948b00 points to; the class is not traced */
struct Object001b25e0 : Object016b9108 /* derived name */
{};

extern const Type00503fb0 *D_5948b00; /* derived name: the object's type */

void FUN_0081e8d0(Object001b25e0 *object); /* derived name */

/* derived name: the object, when it is of the type, handed to FUN_0081e8d0,
 * as the script function "CombineSceneRoot" does (FUN_001b25e0). kindOf is
 * inlined by the link: the object it hands back is tested again on the way
 * through the parents (0x1bbc1f), not where its own type matched.
 * FUN_001bd010 takes its address (lea at 0x1bd032). */
void FUN_001bbc00(Object016b9108 *object) /* derived name */
{
    if (Object016b9108 *root = kindOf(object, D_5948b00))
        FUN_0081e8d0(static_cast<Object001b25e0 *>(root));
}
