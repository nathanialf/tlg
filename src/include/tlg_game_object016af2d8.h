/* src/include/tlg_game_object016af2d8.h: the class whose vtable is at 0x16af2d8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AF2D8_H
#define TLG_GAME_OBJECT016AF2D8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object01372e50.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016cc340.h"
#include "tlg_game_record01372af0.h"
#include "tlg_lua_bindings.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016d16a0.h"

/* derived names: the groups at +0xa0 and +0xc0 of the class below, 0x20 bytes
 * each: two ints cleared and the entries emptied by the constructor
 * (`mov qword [r12+0xa0], 0` then FUN_01372960 on +0xa8, the same for
 * +0xc0 and +0xc8), the first the state the group is in (0, 100 or 200:
 * FUN_00885840, FUN_00886300); the destructor empties the second group's entries,
 * then the first's, each in line (0x8808f2, 0x880a4f) */
struct Group00880310 /* derived name */
{
    /* made empty, then reset (0x87fee2, 0x87feee) */
    Group00880310()
    {
        reset();
    }

    /* the two ints cleared, then the entries emptied to no capacity (slot 11,
     * FUN_00882c10, in its cases 0 and 1: `mov qword [r14+0xa0], 0; ...
     * call 0x1372960`, the call kept) */
    void reset() /* derived name */
    {
        state = 0;
        unknown4 = 0;
        entries.clear(0);
    }

    int state;                            /* +0x0 (derived name) */
    int unknown4;                         /* +0x4 */
    Array01343a80<Entry01372960> entries; /* +0x8 */
};

/* derived names: the two words at +0x178 of the class below and the array of
 * polymorphic 48-byte elements after them, made empty, then reset: the words
 * cleared (one 16-byte store, 0x88008d), then the elements emptied and the
 * block given back in line (0x880091 to 0x88014d) */
struct Elements0087fe50 /* derived name */
{
    Elements0087fe50()
    {
        reset();
    }

    /* the words cleared, then the elements emptied (slot 11, FUN_00882c10,
     * in its case 4, the same in line) */
    void reset() /* derived name */
    {
        state = 0;
        nextState = 0;
        unknown8 = 0;
        selected = 0;
        elements.clear();
    }

    /* the index of the entry whose item is named `id`, -1 for none (read by
     * slot 23's closures, FUN_008addb0 among them) */
    int indexOf(unsigned id) const /* derived name */
    {
        for (unsigned i = 0; i < elements.size(); i++)
            if (elements.begin()[i].item.get()->keyName.index == id)
                return i;
        return -1;
    }

    /* the entry at an index, null for a negative one */
    Object016cc378 *entry(int i) /* derived name */
    {
        return i < 0 ? 0 : &elements.begin()[i];
    }

    /* the list the state's hundred takes of three (slot 23, worked out anew at
     * 0x8a6550, 0x8a6ac0 and 0x8a6b06): 300 the second, 400 the third */
    int choice() const /* derived name */
    {
        const int group = state / 100 * 100;
        return group == 400 ? 2 : group == 300 ? 1 : 0;
    }

    /* four ints: slot 23 reads and writes each alone (0x8a6550, 0x8a6544,
     * 0x8a6ad2); derived names */
    int state;                              /* +0x0 */
    int nextState;                          /* +0x4: moved to state and cleared at 0x8a80e0 */
    int unknown8;                           /* +0x8 */
    int selected;                           /* +0xc: the choice the pad moves, of four (0x8a4d7f) */
    Array01343a80<Object016cc378> elements; /* +0x10 */
};

/* derived name: the entry's text set: its panel's CharacterAnimationExt
 * takes it as its userdata (the menu's entries are Object016cc378s,
 * tlg_game_object01372e50.h) */
inline void setText(Object016cc378 *entry, Name text)
{
    if (Object016b85e0 *panel = entry->panel.get()) {
        if (Object01343880 *label = panel->component(D_57db090))
            static_cast<CharacterAnimationExt *>(label)->userdata = text;
    }
}

extern Name D_581e80c; /* derived name: the text an entry is cleared to */
extern Name D_581e81c; /* derived name */
extern Name D_581e820; /* derived name: the text of the choice moved to */
extern Name D_581e824; /* derived name: the text of the choice left */

void FUN_0087acf0(Vec2 *position, const Object016cc378 *entry); /* derived name */
void FUN_0087a660(Object016cc378 *entry, const Vec2 *position); /* derived name */

extern const char D_159b7f6[22];
extern const char D_159b80c[23];
extern const char D_159b823[23];
extern const char D_159b83a[16];
extern const char D_159b84a[29];
extern const char D_159b867[23];
extern const char D_159b87e[17];
extern const char D_159b88f[17];
extern const char D_159b8a0[23];
extern const char D_159b8b7[27];
extern const char D_159b8d2[26];
extern const char D_159b8ec[31];
extern const char D_159b90b[31];
extern const char D_159b92a[31];
extern const char D_159b949[25];
extern const char D_159b962[25];
extern const char D_159b97b[25];

/* derived names: the class whose vtable is at 0x16af2d8
 * (config/vtables.derived.base.txt, stored by FUN_0087fe50 FUN_00880310), 0x250 bytes
 * (`mov edi, 0x250` before operator new in its creator FUN_00879880),
 * derived from Object016c81c0 (its constructor 0x87fe50 first calls 0xd68470, that
 * class's constructor, then its own members in order and last the slot 7
 * call, `jmp [rax+0x38]`). The fields named are the type registration's
 * (kind 0 at +0x98, +0x240 and +0x244, kind 9 at +0x228, kind 0x0c at
 * +0x238); the others are traced where the destructor tears them down (FUN_00880310: the members,
 * last first, then the base's complete destructor, the tail jump to
 * 0xd687e0). The destructor is the class's key function
 * (leaf_00880310.cpp), so that unit emits the vtable and the destructors. */
class Object016af2d8 : public Object016c81c0 /* derived name */
{
  public:
    Object016af2d8(const Name &name); /* 0x87fe50, its row named after it (D15) */
    virtual ~Object016af2d8();
    virtual void slot5(); /* derived name; FUN_00881ef0 */
    virtual void slot7(); /* derived name; the empty FUN_008817c0 */
    /* derived name; FUN_008817d0 (leaf_008817d0.cpp): the game menu's script
     * functions registered, its two resources fetched by name and its links
     * made */
    virtual void slot8();

    /* derived names: slots 9 to 22, declared for their places in the vtable;
     * the ones written stand as functions of the addresses given, and what 16
     * and 21 (not written) take and return is not read */
    virtual void slot9();                      /* FUN_00881c80 */
    virtual void slot10();                     /* FUN_00881ee0 */
    virtual void slot11(int mode, bool reset); /* FUN_00882c10 */
    virtual void slot12();                     /* FUN_00882dd0 */
    virtual bool slot13() const;               /* FUN_00882f00 */
    virtual int slot14() const;                /* FUN_00882f20 */
    virtual void slot15(const Name &value);    /* FUN_008831f0 */
    virtual void slot16();                     /* FUN_00883330 */
    virtual void slot17();                     /* FUN_00883240 */
    virtual void slot18();                     /* FUN_00882f30 */
    virtual bool slot19();                     /* FUN_00885840 */
    virtual bool slot20();                     /* FUN_00886300 */
    virtual void slot21();                     /* FUN_00886dc0 */
    virtual void slot22();                     /* FUN_0088b4e0 */

    /* derived name: slot 23, FUN_008a4490 (0x3e57 bytes): builds seventeen names from
     * strings (interned as a copy) and hands eight of the lists it makes of
     * them out as guarded function-local statics, each destroyed by the array
     * destructor the compiler writes for it (0x8ad9f0, 0x8ada40, 0x8adb40,
     * 0x8adb90, 0x8adc10, 0x8adc60, 0x8adce0, 0x8add30, registered with
     * __cxa_atexit in that order, the guard 8 bytes below each list as
     * cookbook 1194). That it stands in the class is inferred: its closures
     * 0x8addb0, 0x8ae210 and 0x8ae400 are out of line with setText in line in
     * them, which this build gives them only when they are link-once. */
    // NONMATCHING: written as far as the eight static lists (0x8a4490 to
    // 0x8a4a5a); the rest of the function (to 0x8a82e7) is not written, and its
    // two parameters (rdi kept in r12, esi in r14d) are not read yet.
    virtual void slot23(int unknown)
    {
        Name name1(D_159b7f6, false);
        Name name2(D_159b80c, false);
        Name name3(D_159b823, false);
        Name name4(D_159b83a, false);
        Name name5(D_159b84a, false);
        Name name6(D_159b867, false);
        Name name7(D_159b87e, false);
        Name name8(D_159b88f, false);
        Name name9(D_159b8a0, false);
        Name name10(D_159b8b7, false);
        Name name11(D_159b8d2, false);
        Name name12(D_159b8ec, false);
        Name name13(D_159b90b, false);
        Name name14(D_159b92a, false);
        Name name15(D_159b949, false);
        Name name16(D_159b962, false);
        Name name17(D_159b97b, false);
        static Name D_581ee30[] = {name4};
        static Name D_581ee40[] = {name5, name6, name7, name8};
        static Name D_581ee58[] = {name9};
        static Name D_581ee68[] = {name10, name11};
        static Name D_581ee78[] = {name12};
        static Name D_581ee88[] = {name13, name14};
        static Name D_581ee98[] = {name15};
        static Name D_581eea8[] = {name16, name17};
        Elements0087fe50 *menu = &elements178;
        /* the closure at rbp-0x50: the entry whose item is named `id` shows
         * `text` */
        auto setText = [&menu](Name id, Name text) {
            ::setText(menu->entry(menu->indexOf(id.index)), text);
        };
        /* the texts of some languages stand 3 lower beside their choice: false for
         * the languages 0, 9, 10 and 11 (0x8a4ab9 to 0x8a4ae8) */
        bool raised = false; /* derived name */
        switch (D_5938c40->unknownf70->language) {
        case 0:
        case 9:
        case 10:
        case 11:
            break;
        default:
            raised = true;
        }
        /* clear is 0x8addb0 and clear2 0x8ae210, 484 bytes each, called twice
         * each with the closure above (the reference they capture handed over
         * itself: `lea rdi, [rbp-0x50]`, then two loads to the menu); setText is
         * in line in them and they are kept out of line: the linkage of a closure
         * whose function stands in its class (Inliner.cpp:356, LLVM 3.7.1) */
        auto clear = [&setText](const Name &id) { setText(id, D_581e80c); };
        auto clear2 = [&setText](const Name &id) { setText(id, D_581e81c); };
        /* the closure at rbp-0x60 (FUN_008ae400, called at 0x8a59eb and
         * 0x8a5e30): each entry of a list cleared to D_581e81c */
        auto clearList = [&setText](const Name *ids, unsigned count) {
            for (unsigned i = 0; i < count; i++)
                setText(ids[i], D_581e81c);
        };
        /* the closure at rbp-0x58 (FUN_008adfa0, called at 0x8a6b58 and
         * 0x8a812f): each entry of a list given the text of the choice moved
         * to, D_581e820, when it is the selected one or all are asked for, else
         * that of the choice left, D_581e824. The test is worked out ahead of the
         * call and the text chosen in it: D_581e820's address stands in rsi
         * (0x8adfe8), which it takes only when the id's second read (0x8ae003)
         * comes behind the test in the allocator's order */
        auto markList = [&setText](const Name *ids, unsigned count, unsigned selected, bool all) {
            for (unsigned i = 0; i < count; i++) {
                const bool marked = i == selected || all; /* derived name */
                setText(ids[i], marked ? D_581e820 : D_581e824);
            }
        };
        /* the closure at rbp-0x78 (FUN_008ae640, called at 0x8a65d0, 0x8a7975 and
         * 0x8a79dc, the last two one call threaded on the second name's test at
         * 0x8a7904): the texts of two entries cleared, then the two placed either side of
         * the selected choice by its panel's width times 500 and 12 more, as slot 22's
         * FUN_008acb00 places its own */
        // NONMATCHING: 1459 of 1459 bytes, 398 instructions, 380 alike (round 2536C): the
        // machine scheduler puts the copies of ids, second and selected behind the second
        // lock inc (0x8ae69a) where the base has them ahead of it (0x8ae67c), so the first
        // text's index takes edx for ecx; the second text's two indices stand in r13d and
        // r12d for r12d and r13d (0x8ae868 to 0x8aea02).
        auto placeBeside = [&setText, &menu, &raised](const Name *ids, Name first, Name second,
                                                      int selected) {
            setText(first, D_581e80c);
            setText(second, D_581e80c);
            Object016cc378 *at = menu->entry(menu->indexOf(ids[selected].index));
            Object016cc378 *left = menu->entry(menu->indexOf(first.index));
            Object016cc378 *right = menu->entry(menu->indexOf(second.index));
            Vec2 position;
            FUN_0087acf0(&position, at);
            float gap = 12.0f;
            if (at->panel.get()) {
                if (const Object016b85e0 *mesh = FUN_00c57870(at->panel.get(), D_59453d0, 0))
                    gap = (mesh->localMax.x - mesh->localMin.x) * 500.0f + 12.0f;
            }
            if (raised)
                position.y += 3.0f;
            FUN_0087a660(left, &position);
            FUN_0087a660(right, &position);
            Vec2 leftPlace = {position.x + gap, position.y};
            FUN_0087a660(left, &leftPlace);
            Vec2 rightPlace = {position.x - gap, position.y};
            FUN_0087a660(right, &rightPlace);
        };
        /* the title and the two choices of each of the three states' menus */
        static const Name *const D_16aff50[] = {D_581ee58, D_581ee78, D_581ee98};
        static const Name *const D_16aff70[] = {D_581ee68, D_581ee88, D_581eea8};
        clearList(D_581ee68, 2);
        clearList(D_581ee40, 4);
        clear2(D_581ee30[0]);
        clear2(D_581ee40[0]);
        menu->selected = 1;
        clear(*D_16aff50[menu->choice()]);
        markList(D_16aff70[menu->choice()], 2, menu->selected, false);
        clear(D_581ee30[0]);
        /* both calls hand on the choices' names of the state (0x8a65b0, 0x8a78f2) and the
         * second and the third name (their counts at rbp-0x160 and rbp-0x120) */
        placeBeside(D_16aff70[menu->choice()], name2, name3, menu->selected);
        placeBeside(D_16aff70[menu->choice()], name2, name3, menu->selected);
        markList(D_581ee40, 4, menu->selected, true);
    }

    /* derived name: the links slot 8 made taken out and dropped
     * (leaf_00881d80.cpp) */
    friend void FUN_00881d80(Object016af2d8 *menu);

    /* derived name: slot 9 (leaf_00881c80.cpp): the links dropped, the
     * volume viewer's script functions cleared, the menu handed to
     * FUN_00d6caf0 and the references at +0x1a0 and +0x1a8 emptied */
    friend void FUN_00881c80(Object016af2d8 *self);

    /* derived name: slot 11 (func_0087fe50.cpp): the mode set from the
     * case and, when asked, the case's member reset */
    friend void FUN_00882c10(Object016af2d8 *self, int mode, bool reset);

    /* derived names: slots 19 and 20 (func_0087fe50.cpp): the opening
     * credits of the first and the second group stepped through their
     * states */
    friend bool FUN_00885840(Object016af2d8 *self);
    friend bool FUN_00886300(Object016af2d8 *self);

    /* derived name: slot 18 (leaf_00882f30.cpp): the entries of the state's
     * case placed again */
    friend void FUN_00882f30(Object016af2d8 *self);
    /* the spells' end takes the reason they held the menu back for off
     * +0x9c again (0xb61e70, leaf_00b61cc0.cpp) */
    friend class Object016b6b30;

    /* derived name: the menu's setting object (+0x238, registered
     * "MenuManagerSetting") */
    Object016cc340 *setting() const
    {
        return MenuManagerSetting.get();
    }

    /* the menu held back for a reason (a bit of +0x9c: 1 while the spells
     * run, `or byte [rax+0x9c], 1` at 0xa5e43a; its converse at 0xb61e70) */
    void holdBack(int reason) /* derived name */
    {
        unknown9c |= reason;
    }

  private:
    int forceDisableTriDock;  /* +0x98 */
    int unknown9c;            /* +0x9c */
    Group00880310 groupa0;    /* +0xa0 */
    Group00880310 groupc0;    /* +0xc0 */
    Record01372af0 recorde0;  /* +0xe0: reset by FUN_01372af0 in the constructor */
    Record01372c50 record110; /* +0x110: reset by FUN_01372c50 in the constructor */
    /* +0x178: the elements at +0x188 emptied in line by the constructor
     * (0x880091) */
    Elements0087fe50 elements178;
    Ref00503fb0<Object016b9108> held1a0;                /* +0x1a0 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs1a8; /* +0x1a8 */
    Ref00503fb0<Object016b9108> held1c0;                /* +0x1c0 */
    Record01372d20 record1c8;                           /* +0x1c8: reset by FUN_01372d20 */
    /* +0x1e8: the links slot 8 makes, linked by reference (FUN_00c633b0) */
    AtomicRef0045c470<Object016bdb18> held1e8;
    Array01343a80<Name> names1f0; /* +0x1f0 */
    int unknown208;               /* +0x208 */
    int unknown20c;               /* +0x20c */
    int unknown210;               /* +0x210: -1 from the constructor */
    bool unknown214;              /* +0x214 */
    int unknown218;               /* +0x218 */
    int unknown21c;               /* +0x21c */
    bool unknown220;              /* +0x220: true from the constructor */
    bool unknown221;              /* +0x221 */
    bool unknown222;              /* +0x222 */
    int unknown224;               /* +0x224 */
    /* +0x228: kind 9, a colour and its intensity (the bytes 0, 0, 0, 255
     * and 1 from the constructor) */
    Color00c8abb0 colorSprayDebugColor;
    bool unknown230;                                /* +0x230 */
    Ref00503fb0<Object016cc340> MenuManagerSetting; /* +0x238 */
    int firstPowerOnGame;                           /* +0x240: 1 from the constructor */
    int guideProgressNumber;                        /* +0x244 */
    int unknown248;                                 /* +0x248 */
};

#endif
