/* src/include/tlg_game_record01388120.h: the 0xf0-byte record FUN_01388120
 * destroys (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01388120_H
#define TLG_GAME_RECORD01388120_H

#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_projectiles00a14760.h"

/* derived names: a record FUN_009f8e00, FUN_009f9c50 and FUN_009fa9f0
 * destroy: five counted references, one at +0xa8 and four from +0xc0; the
 * rest not traced. 0xf0 bytes (`imul rdi, rax, 0xf0` over the array at
 * +0x10 of Object016b1aa0) and aligned to 16 (the array's reallocation
 * passes 0x10 at 0x9f8f2d): a 16-byte value is among the untraced fields,
 * its place not traced (put first here). */
struct Record01388120 /* derived name */
{
    ~Record01388120();

    Float4A unknown0; /* not traced */
    u8 unknown10[0x98];
    Ref00503fb0<Object016b9108> helda8; /* +0xa8 */
    u8 unknownb0[0x10];
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8; /* +0xc8 */
    /* +0xd0: the projectile FUN_009ff4d0 lists (`imul rdx, rax, 0xf0; mov rcx, [rcx + rdx + 0xd0]`) */
    Ref00503fb0<Projectile00a14760> heldd0;
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
    u8 unknowne0[0x10];
};

#endif
