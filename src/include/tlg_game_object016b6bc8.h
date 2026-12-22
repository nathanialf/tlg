/* src/include/tlg_game_object016b6bc8.h: the subtitles' class, whose
 * vtable is at 0x16b6bc8 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016B6BC8_H
#define TLG_GAME_OBJECT016B6BC8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0139d500.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_subtitlesystem00b753d0.h"

class Object016b6bc8;
extern Object016b6bc8 *D_58354b8; /* derived name: the subtitles, once they exist */

/* derived names: the subtitles' class, whose vtable is at 0x16b6bc8
 * (config/vtables.derived.base.txt: its destructor 0xb724e0 stores it, and
 * the constructor 0xa64050 of the class at 0x16b22e0, leaf_00a64370.cpp,
 * builds it in place at +0x98 of that class, `mov [r12+0x98], rcx`, then
 * keeps its address at 0x5828450), with no base whose destructor does
 * anything. Its functions are 0xb728c0 to 0xb74cf0. Its fields are traced
 * where the destructor tears them down: the subtitle system's state at +0x10
 * (its references are +0x30 and +0x40; FUN_00b73e10 and FUN_00b73640 hand
 * `lea rdi, [this+0x10]` to FUN_00b753d0), counted references at +0x78 and
 * +0xa0, an array of counted references at +0x88 and an array of names at
 * +0xb0. */
class Object016b6bc8 /* derived name */
{
  public:
    /* built in place by Object016b22e0's creator (0xa6417e to 0xa6429c), its
     * address kept for the requests' answers */
    Object016b6bc8()
        : loaded8(false), changed9(false), stateC(0), system10(), held78(), heldA0(), unknowna8(0),
          emptiedC8(false)
    {
        D_58354b8 = this;
    }

    virtual ~Object016b6bc8(); /* 0xb724e0, its row named after it (D15) */

    void FUN_00b728c0();

    /* room made for the subtitles, the object emptied, then the subtitle at
     * +0xa0 made (func_00b74520.cpp) */
    void FUN_00b72c10(); /* derived name */

    /* the subtitles made dropped (the block kept), the index at +0x80
     * cleared and the current subtitle's reference emptied
     * (leaf_00b72dd0.cpp) */
    void FUN_00b72dd0(); /* derived name */

    /* the script function "Subtitle_End" (FUN_00a645a0): the system ended,
     * the subtitles and the waiting names emptied (func_00b74520.cpp) */
    void FUN_00b73640(); /* derived name */

    /* the script function "Subtitle_Start" (FUN_00a644b0): the subtitle a
     * name names made the current one and started; false when it is the
     * current one already (func_00b74520.cpp) */
    bool FUN_00b73e10(const Name &name); /* derived name */

    /* the subtitle at +0xa0 emptied and +0xc8 set: the subtitles are read
     * once for both (0xb75723, 0xb75730; 0xb73e10's 0xb74340) */
    void emptyA0() /* derived name */
    {
        heldA0.get()->FUN_0139d240();
        emptiedC8 = true;
    }

    /* the subtitle a name names loaded once: nothing when an object of the
     * array at +0x88 already has the name (+0xc), else FUN_00b73b40 under
     * the lock at 0x58354b4 and the flag at +0x8 set (func_00b74520.cpp) */
    void FUN_00b739c0(const Name &name); /* derived name */

    /* the subtitle for a name made (0x28 bytes from operator new, value
     * initialized: the vptr's slot is cleared with the fields, 0xb73b7d),
     * appended to the array at 0x58354c0 and to the one at +0x88, then its
     * +0x10 set from FUN_00e96620 (func_00b74520.cpp) */
    Object016d0130 *FUN_00b73b40(const Name &name); /* derived name */

    /* the subtitle at +0xa0 given a name and requested once: nothing when
     * it was already (its +0x1e) or for the empty name; appended
     * to the array at 0x58354c0, named, marked and its +0x10 set from FUN_00e96620
     * (func_00b74520.cpp) */
    void FUN_00b73700(const Name &name); /* derived name */

    /* the function FUN_00b73700's request calls with the answer, the
     * subtitle and the name asked for: under the lock at 0x58354b4, when
     * the subtitles exist (0x58354b8), the subtitle marked when the name is
     * its own and taken out of the waiting array at 0x58354c0; then the
     * subtitle at +0xa0, when it is marked (+0x1d), emptied (FUN_0139d240)
     * and +0xc8 set, else given the answer when it is a node
     * (func_00b74520.cpp) */
    static void FUN_00b74790(void *answer, void *argument, const Name &name); /* derived name */

    /* the function FUN_00b73b40's request calls with the answer, the
     * subtitle and the name: under the lock at 0x58354b4, when the
     * subtitles exist (0x58354b8), the subtitle marked and taken out of the
     * waiting array at 0x58354c0, given the answer when it is a subtitle,
     * and the names of its lines appended at +0xb0, +0xc8 set
     * (func_00b74520.cpp) */
    static void FUN_00b74cf0(void *answer, void *argument, const Name &name); /* derived name */

    /* the texture at +0x40 drawn into the current GUI in states 4 to 6
     * (leaf_00b738b0.cpp) */
    void FUN_00b738b0(); /* derived name */

    /* starts a subtitle through FUN_00b75130 (leaf_00b75130.cpp); run
     * before the draw when the int at +0x1bc of the object at 0x5938c40 is clear
     * (leaf_00a646f0.cpp) */
    void FUN_00b72f70(); /* derived name */

    /* the subtitle at +0xa0 (FUN_00b75570) */
    Object016d0108 *subtitleA0() const /* derived name */
    {
        return heldA0.get();
    }

    /* +0x8: set once FUN_00b73b40 has made a subtitle; the owner's update
     * (leaf_00a646f0.cpp) runs only then */
    bool loaded() const
    {
        return loaded8;
    } /* derived name */

  private:
    /* the index of the subtitle a name names, -1 for none (0xb74007) */
    int indexOf(const Name &name) const /* derived name */
    {
        for (unsigned i = 0; i < array88.size(); ++i)
            if (array88.at(i).get()->name == name)
                return i;
        return -1;
    }

    /* the names at +0x24 of a subtitle's lines appended at +0xb0, +0xc8 set
     * for each (0xb74402 to 0xb744a3, 0xb7500b on in FUN_00b74cf0) */
    void addNames(Object016d0130 *subtitle) /* derived name */
    {
        unsigned count = static_cast<Subtitle00b75130 *>(subtitle->unknown20.get())->lines.size();
        for (unsigned i = 0; i < count; ++i) {
            Object016b9108 *object =
                static_cast<Subtitle00b75130 *>(subtitle->unknown20.get())->lines.at(i).get();
            Line00b75130 *line =
                object->isKindOf(D_5828438) ? static_cast<Line00b75130 *>(object) : 0;
            if (line->name24.index) {
                namesB0.add(line->name24);
                emptiedC8 = true;
            }
        }
    }

    bool
        loaded8; /* +0x8: set after FUN_00b73b40 (`mov byte [rbx+8], 1` at 0xb73b05). derived name */
    /* +0x9: set when a subtitle is started or ended (0xb744de, 0xb736e5);
     * its reader is not traced */
    bool changed9;
    u8 unknowna[0x2];
    /* +0xc: 0 while nothing is started, 1 when the subtitle waits for its
     * names, 2 once the system has it (FUN_00b73e10). derived name */
    int stateC;
    /* +0x10: the subtitle system's state; drawn in states 4 to 6
     * (FUN_00b738b0) */
    SubtitleSystem00b753d0 system10;
    Ref00503fb0<Object016d0130> held78; /* +0x78: the current subtitle */
    int current80;                      /* +0x80: its index in the array */
    /* +0x88: the subtitles made (FUN_00b73b40). The array's destructor over
     * them is leaf_00b724e0.cpp's alone and has one caller, so the link
     * inlines it in the class's destructor, as the base shows (no call to
     * 0x134f620) */
    Array01343a80<Ref00503fb0<Object016d0130>> array88;
    AtomicRef0045c470<Object016d0108> heldA0; /* +0xa0: the subtitle FUN_00b72c10 makes */
    int unknowna8;                            /* +0xa8: cleared when a subtitle is started */
    Array01343a80<Name> namesB0;              /* +0xb0 */
    /* +0xc8: set when the subtitle at +0xa0 is emptied by its request's
     * answer (FUN_00b74790, `mov byte [rbx+0xc8], 1` at 0xb74b0d), and for
     * each line's name a subtitle's answer appends at +0xb0 (FUN_00b74cf0,
     * 0xb750de) */
    bool emptiedC8;
};

#endif
