/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_008a4490 (0x3e57 bytes) builds seventeen names from
 * strings (interned as a copy) and hands eight of the lists it makes of
 * them out as guarded function-local statics, each destroyed by the array
 * destructor the compiler writes for it (0x8ad9f0, 0x8ada40, 0x8adb40,
 * 0x8adb90, 0x8adc10, 0x8adc60, 0x8adce0, 0x8add30, registered with
 * __cxa_atexit in that order, the guard 8 bytes below each list as
 * cookbook 1194). */
extern Type00503fb0 *D_57db090; /* derived name: the type of a label */

/* derived names: the component of the type D_57db090 points to as this unit
 * reads it: the name it shows at +0x88 */
struct Label008a4490 : Object016b9108 /* derived name */
{
    u8 unknown24[0x64];
    Name text; /* +0x88 */
};

struct Item008a4490 { /* derived name */
    u8 unknown0[0x28];
    unsigned id; /* +0x28 */
};

/* an entry of the menu's list: 0x30 bytes, its item at +0x8 and the node
 * that holds its label at +0x20 */
struct Entry008a4490 { /* derived name */
    u8 unknown0[8];
    Item008a4490 *item; /* +0x8 */
    u8 unknown10[0x10];
    Object016b85e0 *node; /* +0x20 */
    u8 unknown28[8];

    void setText(Name text) /* derived name */
    {
        if (node) {
            if (Component00503fb0 *label = node->component(D_57db090))
                static_cast<Label008a4490 *>(static_cast<Object016b9108 *>(label))->text = text;
        }
    }
};

/* the member at +0x178 of the object FUN_008a4490 is given: the step at +0
 * and +4, the entries at +0x10 and their count at +0x18 */
struct Menu008a4490 { /* derived name */
    int step;         /* +0x0, derived name */
    int nextStep;     /* +0x4, derived name */
    u8 unknown8[8];
    Entry008a4490 *entries; /* +0x10 */
    unsigned entryCount;    /* +0x18 */

    int indexOf(unsigned id) const /* derived name */
    {
        for (unsigned i = 0; i < entryCount; i++)
            if (entries[i].item->id == id)
                return i;
        return -1;
    }

    Entry008a4490 *entry(int i) /* derived name */
    {
        return i < 0 ? 0 : &entries[i];
    }
};

struct Owner008a4490 { /* derived name */
    u8 unknown0[0x178];
    Menu008a4490 menu; /* +0x178 */
};

extern Name D_581e80c; /* derived name: the text an entry is cleared to */
extern Name D_581e81c; /* derived name */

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

// NONMATCHING: written as far as the eight static lists (0x8a4490 to
// 0x8a4a5a); the rest of the function (to 0x8a82e7) is not written, and its
// two parameters (rdi kept in r12, esi in r14d) are not read yet.
void FUN_008a4490(Owner008a4490 *self, int unknown) /* derived name */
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
    Menu008a4490 *menu = &self->menu;
    /* the closure at rbp-0x50: the entry whose item is named `id` shows
     * `text` */
    auto setText = [&menu](Name id, Name text) {
        menu->entry(menu->indexOf(id.index))->setText(text);
    };
    // NONMATCHING: 0x8addb0 and 0x8ae210 (484 bytes each) are the two
    // closures below, each called twice with the closure above (the
    // reference they capture handed over itself: `lea rdi, [rbp-0x50]`,
    // then two loads to the menu). The base inlines setText and the entry's
    // setter into them and keeps the two out of line; this build keeps
    // Entry008a4490::setText out of line at the unit stage (four callers,
    // its cost over the threshold with ::isKindOf a call) and inlines the
    // closures into this function, so neither has a symbol to compare. The
    // same question is FUN_008ab9e0's in func_0088b4e0.cpp (the base's find
    // loop there is component()'s: `movsxd` index, the found component read
    // once), where component() in place of Panel008ab9e0::find stops the
    // setter's inlining and costs FUN_008ac480 its match; not kept there.
    auto clear = [&setText](const Name &id) { setText(id, D_581e80c); };
    auto clear2 = [&setText](const Name &id) { setText(id, D_581e81c); };
    clear2(D_581ee30[0]);
    clear2(D_581ee40[0]);
    clear(D_581ee30[0]);
    clear(D_581ee40[0]);
}
