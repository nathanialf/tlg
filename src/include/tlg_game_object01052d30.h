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
#include "tlg_game_joint01403320.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013f7070.h"
#include "tlg_game_object013f9a30.h"
#include "tlg_game_object016d5570.h"
#include "tlg_game_result013685a0.h"

struct Reach010532f0; /* func_01061fe0.cpp */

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

/* derived names: the fading state whose slot 4 (0x16c1070, FUN_01061fc0)
 * hands itself to FUN_010532f0; its first 8 bytes are its vptr, the fields
 * those of Object016d5570 (tlg_game_object016d5570.h: the two share the slots
 * 0 to 3, 5 and 6 of their vtables) over this unit's own model */
struct FadeState016c1040 { /* derived name */
    u8 unknown0[0x8];
    FadeModel01052d30 *model;              /* +0x8 */
    FadeOwnerOf<FadeModel01052d30> *owner; /* +0x10 */

    /* derived name: an entry of the target given its pose's frame, unless
     * it has it already (FUN_010532f0, two sites: the entry 2 at 0x10534eb,
     * the entry 6 at 0x1053583); the model is read once and kept over both
     * calls (0x1053508, 0x1053591), as in FUN_013f8fc0 */
    void placeEntry(int i) const
    {
        FadeTarget013d2490 *target = owner->target;
        FadeTargetEntry013d2490 &entry = target->entries[i];
        if (!entry.unknown90) {
            FadeModel01052d30 *model = this->model;
            const int index = target->unknown28[i];
            model->FUN_013ce2d0(&entry.unknown50.unknown0, index, model->poses);
            model->FUN_013ce660(&entry.unknown50.unknown10, index, model->poses);
            entry.unknown90 = 1;
        }
    }

    /* derived name: the target's own rotation of an entry, handed back by value: copied whole, one
     * 16-byte move, ahead of each product (0x105bb86 and 0x105bb8e to 0x105bd4b and 0x105bd53) */
    Quaternion targetRotation(int i) const
    {
        Quaternion own;
        own = owner->target->entries[i].unknown70.unknown10;
        return own;
    }

    /* derived name: an entry's rotation, the entry's flag 4 and the state's word after it
     * (FUN_010532f0, one site in a loop over six parts: 0x105bbaf to 0x105bbc2 and five more, the
     * last 0x105bd7e to 0x105bd91), as setRotation() below; that it is a function is inferred */
    void setTurn(int i, const Quaternion &rotation)
    {
        entries.at(i).unknown20.unknown10 = rotation;
        entries.at(i).unknown40 |= 4;
        unknown6c = 1;
    }

    /* derived name: an entry's rotation, handed over by value, the entry's flag 1 and the
     * state's word after it (FUN_01062fb0, three sites: 0x10639b2 to 0x10639ed, 0x10639f4 to
     * 0x1063a0f, 0x1063a35 to 0x1063a63). By value: the target's rotation is stored whole in a
     * slot nothing else uses and read from it again (0x1063a3c, 0x1063a4c); the other two come
     * from locals and are not copied. That the three are one function's is inferred */
    void setRotation(int i, Position01403320 rotation)
    {
        entries.at(i).unknown0.unknown10.xyzw = rotation;
        entries.at(i).unknown40 |= 1;
        unknown6c = 1;
    }

    Array01343a80<FadeEntry01061fe0> entries; /* +0x18 */
    u8 unknown30[0x3c];
    int unknown6c; /* +0x6c: set with an entry's flags (0x105bbc2) */
};

/* derived names: the two members Object01052d30 places, taken by number.
 * Two members and no array: FUN_010532f0 forms the first one's address once
 * (`lea r9, [r14 + 0x10]`, 0x10553dc, kept at rsp+0x1d8) and adds i * 0x1f0 to
 * it at each site (0x1055d3c, 0x1057e04), where an array member's elements are
 * reached from the object itself. */
struct Pair013f7070 /* derived name */
{
    Object013f7070 &operator[](int i)
    {
        return (&first)[i];
    }

    Object013f7070 first;  /* +0x0: the entry 11's */
    Object013f7070 second; /* +0x1f0: the entry 20's */
};

/* derived names: the object at +0x2a0 of the class whose destructor is
 * 0x1048190 (tlg_game_object016c0f78.h), deleted while that object is
 * active (`call 0x1052d30; mov rdi, rbx; call 0x14b0248`: the complete
 * destructor, then the storage). Not polymorphic, 0x4f0 bytes
 * (`mov edi, 0x4f0` before operator new at 0x104c753). Its
 * destructor, FUN_01052d30, deletes the record at +0x400, then its members
 * go last first (the two at +0x10 one object: the first's address formed
 * before the second's destructor). The other members are not traced. */
class Object01052d30 /* derived name */
{
  public:
    ~Object01052d30();

    /* put back where the model stands: its frame found again, both members
     * reset (func_01061fe0.cpp) */
    void FUN_01053020(); /* derived name */

    /* the step of the model's fade, from the state's update
     * (func_01061fe0.cpp) */
    void FUN_010532f0(FadeState016c1040 *state); /* derived name */

    /* derived names: called by FUN_010532f0 alone, not written. A place for the member
     * looked for, the frame and the cut's index given back, 0 when there is none
     * (0x1056004, 0x1056211) */
    int FUN_0105f430(Frame016c1128 *found, int *cut, const FadeState016c1040 *state,
                     const Object013f7070 &member, const Reach010532f0 &reach, int unknown6,
                     int index);
    /* derived name: the member in state 1, and what becomes of it: 0 taken hold, 2 not near
     * enough yet, 3 let go (func_01061fe0.cpp: in line in FUN_010532f0, one site; the answer is
     * a value there, made at 0x10557a4, 0x10581ed and 0x1058200 and asked for at 0x10557b6 and
     * 0x10557f6; that it is a function's is inferred: no second site holds its body, the other
     * calls of FUN_0105f430 and FUN_0021d210 (0x1056004, 0x1056157) being state 0's) */
    inline int takeHold(const FadeState016c1040 *state, Object013f7070 &member,
                        Reach010532f0 &reach, int index);
    /* derived name: the member in state 0, and whether a place was found (func_01061fe0.cpp: in line
     * in FUN_010532f0, one site; that it is a function's is inferred from the frame: the hit's place,
     * 0x560, is taken again by aim() behind it, 0x105808d, and the zero argument's, 0x3e0, by
     * takeHold()'s frame, 0x10561c2, so both end ahead of the member's change of state) */
    inline bool findHold(const FadeState016c1040 *state, Object013f7070 &member,
                         Reach010532f0 &reach, int index);
    /* derived name: the member in state 2, and what becomes of it: 0 let go, 1 begun again, 2 kept
     * (func_01061fe0.cpp: in line in FUN_010532f0, one site; the answer is a value there, made at
     * 0x1055aaf and 0x1055af3 and asked for at 0x1055b11 and 0x1055b30, as takeHold()'s is; that
     * it is a function's is inferred) */
    inline int keepHold(const FadeState016c1040 *state, Object013f7070 &member,
                        Reach010532f0 &reach, int index);
    /* derived name: the target of a member's hand, made the first time it is asked for
     * (func_01061fe0.cpp: in line in FUN_010532f0, one site, 0x1057df3 to 0x1058bb2; that it is a
     * function's is shown by the reference handed back: raised at 0x1058b27 and dropped at once) */
    inline Ref00503fb0<HomingHandTarget> touchTarget(int kind);
    /* derived name: the body's lean and the root's slide after a member (func_01061fe0.cpp: in line in
     * FUN_010532f0, one site, 0x1059e90 to 0x105ba97; that it is a function's is inferred from its
     * index, an int there and the loop's whole counter outside) */
    inline void leanAfter(const Object013f7070 &member, Reach010532f0 &reach, int index);
    /* 0, 1 or another answer for a position (0x1056624), handed over as one whole vector at
     * every site (0x10565ef, 0x1057da9, 0x10615b9), as FUN_0105db20's is (0x1055867) */
    int FUN_0105c000(const Vector4 &position, int unknown2, int index, int unknown4);
    /* the rotation for a frame of the target's at a position, by an up (0x10558a7); both callers
     * store it whole as a frame's rotation (0x10558bd, 0x10615b4) */
    Quaternion FUN_0105db20(const Frame016c1128 &frame, const Vector4 &position,
                            const Vector013685a0 &up, int index);

  private:
    FadeModel01052d30 *model; /* +0x0 */
    u8 unknown8[0x8];
    Pair013f7070 members10; /* +0x10 */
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
