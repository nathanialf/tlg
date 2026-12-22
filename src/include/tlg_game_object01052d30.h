/* src/include/tlg_game_object01052d30.h: the object at +0x2a0 of
 * Object016c0f78 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT01052D30_H
#define TLG_GAME_OBJECT01052D30_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_fademodel01052d30.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013f7070.h"
#include "tlg_game_object013f9a30.h"

/* derived names: the record Object01052d30 owns at +0x400, deleted first by
 * its destructor: the block at +0x60, then the arrays at +0x20 (FUN_0134f620)
 * and +0x8 (FUN_01347230) out of line, then the storage. The other members
 * are not traced. */
struct Record01052d30 /* derived name */
{
    u8 unknown0[0x8];
    Object01347230 entries8;     /* +0x8 */
    Object0134f620 references20; /* +0x20 */
    u8 unknown38[0x28];
    OwnedBlock05943280 block60; /* +0x60 */
};

/* derived names: the object at +0x2a0 of the class whose destructor is
 * 0x1048190 (tlg_game_object016c0f78.h), deleted while that object is
 * active (`call 0x1052d30; mov rdi, rbx; call 0x14b0248`: the complete
 * destructor, then the storage). Not polymorphic, 0x4f0 bytes
 * (`mov edi, 0x4f0` before operator new at 0x104c753). Its
 * destructor, FUN_01052d30, deletes the record at +0x400, then its members
 * go last first (the two at +0x10 one array: the first's address formed
 * before the second's destructor, COOKBOOK 6681). The other members are not traced. */
class Object01052d30 /* derived name */
{
  public:
    ~Object01052d30();

    /* put back where the model stands: its frame found again, both members
     * reset (func_01061fe0.cpp) */
    void FUN_01053020(); /* derived name */

  private:
    FadeModel01052d30 *model; /* +0x0 */
    u8 unknown8[0x8];
    Object013f7070 members10[2]; /* +0x10, +0x200 */
    u8 unknown3f0[0x10];
    Record01052d30 *record400; /* +0x400 */
    u8 unknown408[0x4];
    int unknown40c;                          /* +0x40c: tested by FUN_010532f0 (0x1053601) */
    Ref00503fb0<Counted00c14bc0> unknown410; /* +0x410 */
    float unknown418;                        /* +0x418 */
    u8 unknown41c[0xc];
    OwnedBlock05943280 block428; /* +0x428 */
    u8 unknown430[0x10];
    OwnedBlock05943280 block440; /* +0x440 */
    u8 unknown448[0x10];
    OwnedBlock05943280 block458; /* +0x458 */
    u8 unknown460[0x10];
    Object013f9a30 member470;                /* +0x470 */
    Name name4b8;                            /* +0x4b8 */
    Ref00503fb0<Counted00c14bc0> unknown4c0; /* +0x4c0 */
    float unknown4c8;                        /* +0x4c8 */
    float unknown4cc;                        /* +0x4cc */
    Frame016c1128 frame4d0;                  /* +0x4d0: the model's, from FUN_01053020 */
};

#endif
