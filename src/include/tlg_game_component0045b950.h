/* src/include/tlg_game_component0045b950.h: the component FUN_0045b950
 * looks a joint's child up for (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_COMPONENT0045B950_H
#define TLG_GAME_COMPONENT0045B950_H

#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the component of the type D_57d4a68 points to, as
 * FUN_0045b950 reads it (FUN_00469960 and FUN_0046a9e0 hand it the first
 * such component of a node): the skeleton of a model at +0xc0 (the model
 * read at +0xc0 as by leaf_0045e2c0.cpp's object) */
struct Component0045b950 : Component00503fb0 { /* derived name */
    u8 unknown8c[0xc0 - sizeof(Component00503fb0)];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

/* the child of the joint the name at 0x57d548c names whose record under the
 * key at 0x57d52a0 carries the name at 0x57d5490, or null
 * (leaf_0045b950.cpp) */
Object016b85e0 *FUN_0045b950(const Component0045b950 *component); /* derived name */

#endif
