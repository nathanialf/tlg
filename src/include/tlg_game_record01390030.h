/* src/include/tlg_game_record01390030.h: the objects the guides' conditions
 * read (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01390030_H
#define TLG_GAME_RECORD01390030_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record of nine counted references, four from +0x0 and
 * five from +0x28 (the boy, the camera and the others the guides'
 * conditions read), and an int between: the one at 0x5832598, made by
 * FUN_00b10ec0 */
struct Record01390030 /* derived name */
{
    Record01390030() : unknown20(0) {}

    ~Record01390030();

    Ref00503fb0<Object016b9108> held0;  /* +0x0 */
    Ref00503fb0<Object016b9108> held8;  /* +0x8 */
    Ref00503fb0<Object016b9108> held10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18; /* +0x18 */
    int unknown20;                      /* +0x20 */
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    Ref00503fb0<Object016b9108> held38; /* +0x38 */
    Ref00503fb0<Object016b9108> held40; /* +0x40 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
};

#endif
