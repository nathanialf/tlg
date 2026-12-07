/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_readlock.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_libc.h"
#include <functional>

/* derived names: FUN_0088b4e0 (102307 bytes) builds a menu of named entries
 * (the strings "cansel" and "decide" are the sounds FUN_0088b2b0 plays) and
 * hands its items std::function callbacks: 34 implementations, their vtables
 * in the order of their `lea`s (0x8906b8 on). They are written below in
 * that order: 0x16af4b0, 0x16af500, 0x16af550, 0x16af5a0, 0x16af910,
 * 0x16af960, 0x16af9b0, 0x16afaf0, 0x16afb40, 0x16afb90, 0x16afdc0,
 * 0x16afe10, 0x16afe60, 0x16afeb0, 0x16af6e0, 0x16af730, 0x16af780,
 * 0x16aff00, 0x16afa00, 0x16afa50, 0x16afaa0, 0x16af690; then the choices
 * and two sliders from the `lea` at 0x8a0513, each choice's getter written
 * before its step (the step's `lea` comes first where the getter is stored
 * in place): 0x16af5f0, 0x16af640, 0x16afbe0, 0x16af7d0, 0x16af820,
 * 0x16afc30, 0x16af870, 0x16af8c0, 0x16afc80, 0x16afcd0, 0x16afd20,
 * 0x16afd70. setText and clearTitle are the creating function's closures
 * at rbp-0x9c0 and rbp-0x9d8, which the callbacks call through (inlined
 * there); clearList is the one the callbacks clear a list of entries
 * through (the list and its count read once, `test; je` then `dec; jne` on
 * a 32-bit register and the array pointer stepped by 4: a count-down loop). The object the
 * callbacks change (r12 in the base, kept at rbp-0x998) has an int state at
 * +0x110 and the list FUN_008ab9e0 searches at +0x148 (count +0x150). The
 * other members are not traced. */
void FUN_0088b2b0(const char *name); /* derived name: plays the named sound */

struct Class008ab9e0 { /* derived name: a class record, its parent at +0 */
    const Class008ab9e0 *parent;
};

extern const Class008ab9e0 *D_57db090; /* derived name: the class of a text widget */

struct Widget008ab9e0 { /* derived name */
    u8 unknown0[0x18];
    const Class008ab9e0 *type; /* +0x18 */
    u8 unknown20[0x68];
    Name text; /* +0x88 */

    bool isKindOf(const Class008ab9e0 *of) const
    {
        const Class008ab9e0 *c = type;
        while (c != of) {
            c = c->parent;
            if (!c)
                return false;
        }
        return true;
    }
};

/* the item's widgets, read under the lock at +0x30 */
struct Panel008ab9e0 { /* derived name */
    u8 unknown0[0x30];
    ReadLock01331c10 readers; /* +0x30, derived name */
    u8 unknown34[0x24];
    Widget008ab9e0 **widgets; /* +0x58, derived name */
    unsigned widgetCount;     /* +0x60, derived name */

    Widget008ab9e0 *find(const Class008ab9e0 *kind)
    {
        FUN_01331c10(&readers);
        Widget008ab9e0 *found = 0;
        for (int i = 0; i < widgetCount; i++) {
            if (widgets[i]->isKindOf(kind)) {
                found = widgets[i];
                break;
            }
        }
        __sync_fetch_and_sub(&readers.count, 1);
        return found;
    }
};

struct Item008ab9e0 { /* derived name */
    u8 unknown0[0x28];
    unsigned id; /* +0x28 */
};

/* an entry of the list at +0x148: 0x30 bytes */
struct Entry008ab9e0 { /* derived name */
    u8 unknown0[8];
    Item008ab9e0 *item; /* +0x8 */
    u8 unknown10[0x10];
    Panel008ab9e0 *panel; /* +0x20 */
    u8 unknown28[8];

    void setText(Name text)
    {
        if (panel) {
            if (Widget008ab9e0 *widget = panel->find(D_57db090))
                widget->text = text;
        }
    }
};

struct Owner0088b4e0 { /* derived name */
    u8 unknown0[0x110];
    int unknown110; /* +0x110 */
    u8 unknown114[0x10];
    int unknown124; /* +0x124 */
    u8 unknown128[8];
    Name *unknown130; /* +0x130, the label FUN_008ac030 is given */
    u8 unknown138[8];
    int unknown140; /* +0x140, a choice of two */
    u8 unknown144[4];
    Entry008ab9e0 *entries; /* +0x148, derived name */
    unsigned entryCount;    /* +0x150, derived name */

    int indexOf(unsigned id) const
    {
        for (unsigned i = 0; i < entryCount; i++)
            if (entries[i].item->id == id)
                return i;
        return -1;
    }

    Entry008ab9e0 *entry(int i)
    {
        return i < 0 ? 0 : &entries[i];
    }
};

/* the record at +0x100 of D_57c9390 the sliders read and write: values
 * from 0 to 1 (or 0 to 2), shown as percentages */
struct Settings057c9390 { /* derived name */
    u8 unknown0[0x40];
    float unknown40;    /* +0x40 */
    float unknown44;    /* +0x44 */
    float unknown48;    /* +0x48 */
    unsigned unknown4c; /* +0x4c */
    float unknown50;    /* +0x50 */
    float unknown54;    /* +0x54 */
    float unknown58;    /* +0x58 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x100];
    Settings057c9390 *unknown100; /* +0x100 */
};

extern Object057c9390 *D_57c9390;

/* the entry of `self`'s list whose id is `id` (+0x28 of the item at +0x8 of
 * each 0x30-byte element) is given `text` (the entry's setter copies it,
 * 0x8aba47; the caller's copy is setText's parameter) */
// NONMATCHING: 38/112 single-unit, 381 bytes for 395 (round 1227C): the widget search. The base indexes
// the widgets signed under an unsigned counter (`movsxd rsi, ecx`, componentAt's form) and walks the type
// in the link's rotation (the type compared before the loop, isKindOf inlined by the link from
// func_00503fb0.cpp); with that form (::isKindOf a call in the unit) setText is no longer inlined here
// and this function is inlined into the SetText closure, which the base calls out of line. Lead: the
// widget is a component of the type D_57db090 holds (Name at +0x88, where tlg_game_node.h has `kind`).
void FUN_008ab9e0(Owner0088b4e0 *self, unsigned id, const Name &text) /* derived name */
{
    self->entry(self->indexOf(id))->setText(text);
}

/* the list builder the first callbacks go to: the base calls it through a
 * closure of the creating function (rbp-0xa18); its arguments here are the
 * ones the call sets (0x890903), the rest not traced */
void FUN_008abb70(void *closure, Name *names, unsigned count, void *unknown, /* derived name */
                  std::function<void(Name)> onDecide, std::function<void()> onCancel, int first,
                  int second);

/* a slider entry (0x8951e7 on): its label and help, the setter given a
 * step and returning the new percentage, the sound it plays, the step's
 * bounds; the closure as FUN_008abb70's */
void FUN_008ac880(void *closure, Name label, Name help, /* derived name */
                  std::function<float(float)> change, Name sound, float step, float scale);

/* a value shown beside a slider (0x899f0f on): the getter returns the
 * percentage; the closure as FUN_008abb70's */
void FUN_008ac610(void *closure, Name label, Name help,
                  std::function<float()> value, /* derived name */
                  float step, float scale);

/* a choice entry (0x8a058f on): its label, the getter of the current
 * choice and the step that moves it and returns the new one; the closure
 * as FUN_008abb70's */
void FUN_008ac270(void *closure, const Name *label, std::function<int()> current, /* derived name */
                  std::function<int(int)> step);

extern Name D_581e80c; /* derived name: the text an entry is cleared to */

/* the creating function's setText as the refresh closure sees it: the
 * reference to the owner it captures (three loads to the owner, 0x8ac063);
 * both names taken by value, so the text is copied before the owner is read
 * (0x8ac07e, then 0x8ac09b) */
struct SetText008ac030 { /* derived name */
    Owner0088b4e0 **owner;

    void operator()(Name id, Name text) const
    {
        FUN_008ab9e0(*owner, id.index, text);
    }
};

struct Vec2 { /* derived name: an entry's position */
    float x, y;
};

void FUN_0087acf0(Vec2 *position, const Entry008ab9e0 *entry); /* derived name */
void FUN_0087a660(Entry008ab9e0 *entry, const Vec2 *position); /* derived name */

/* the child FUN_00c57870 finds in the panel, as this unit reads it: its
 * bounds at +0x150 and +0x160 */
struct Record008acb00 { /* derived name */
    u8 unknown0[0x150];
    float unknown150; /* +0x150 */
    u8 unknown154[0xc];
    float unknown160; /* +0x160 */
};

extern const Type00503fb0 *D_59453d0; /* derived name: the type looked up */

/* the creating function's closure FUN_008ac030 hands on to (0x8ac1a6): the
 * setText closure, the owner and a flag, each captured by reference */
struct Show008acb00 { /* derived name */
    SetText008ac030 *setText;
    Owner0088b4e0 **owner;
    bool *raised; /* derived name */
};

/* both entries' texts cleared; the two entries placed at the position of
 * the label of the choice, then either side of it by the label's width */
// NONMATCHING: the base keeps the position's y in a register across the four
// calls to FUN_0087a660 and its x across the third (the callee only reads its
// position, [r14] and [r14+4]: the attribute the compiler infers when
// FUN_0087a660 is defined in the module; not written); the first text's
// copy: the base spills the labels and the choice after its `lock inc`
// (0x8acb53), this build before it (the same at 0x8ac083).
void FUN_008acb00(Show008acb00 *closure, const Name *labels, Name a, Name b, /* derived name */
                  int choice)
{
    (*closure->setText)(a, D_581e80c);
    (*closure->setText)(b, D_581e80c);
    Owner0088b4e0 *owner = *closure->owner;
    Entry008ab9e0 *selected = owner->entry(owner->indexOf(labels[choice].index));
    Entry008ab9e0 *first = owner->entry(owner->indexOf(a.index));
    Entry008ab9e0 *second = owner->entry(owner->indexOf(b.index));
    Vec2 position;
    FUN_0087acf0(&position, selected);
    float gap = 12.0f;
    if (selected->panel) {
        /* the panel is a scene node (tlg_game_object016b85e0.h) and the record
         * one of its children; this unit keeps its own view of both */
        if (Record008acb00 *record = reinterpret_cast<Record008acb00 *>(
                FUN_00c57870(reinterpret_cast<Object016b85e0 *>(selected->panel), D_59453d0, 0)))
            gap = (record->unknown160 - record->unknown150) * 500.0f + 12.0f;
    }
    if (*closure->raised)
        position.y += 3.0f;
    FUN_0087a660(first, &position);
    FUN_0087a660(second, &position);
    Vec2 left = {position.x + gap, position.y};
    FUN_0087a660(first, &left);
    Vec2 right = {position.x - gap, position.y};
    FUN_0087a660(second, &right);
}

/* the creating function's closure at rbp-0xaa0 the first choice's step
 * calls (0x8af9c1): both entries' texts cleared, then the label at +0x130,
 * the two names and the new choice handed on */
struct Refresh008ac030 { /* derived name */
    SetText008ac030 *setText;
    Show008acb00 *show;
};

// NONMATCHING: the base keeps the closure in r12 for the whole function and
// makes the name table's address again before each release (`lea rdx` at
// 0x8ac0b3); this build keeps the table in r13 and spills the closure
// (frame 0x48 against 0x38): greedy's choice between the two, not traced.
void FUN_008ac030(Refresh008ac030 *closure, const Name *label, Name a, Name b, /* derived name */
                  int choice)
{
    (*closure->setText)(a, D_581e80c);
    (*closure->setText)(b, D_581e80c);
    FUN_008acb00(closure->show, label, a, b, choice);
}

extern Name D_581e81c;

/* the creating function's closure that clears two entries' texts to
 * D_581e81c, the setText closure captured by reference (0x8ac49b: the owner
 * read through it again for the second, 0x8ac53c) */
struct Clear008ac480 { /* derived name */
    SetText008ac030 *setText;
};

void FUN_008ac480(Clear008ac480 *closure, Name a, Name b) /* derived name */
{
    (*closure->setText)(a, D_581e81c);
    (*closure->setText)(b, D_581e81c);
}

/* derived names: the component of the type at 0x581b040 (Object016ae478,
 * tlg_game_object016ae478.h) as FUN_008ace60 reads it, as leaf_003672f0.cpp
 * does: the counted reference at +0x58; and the object that holds, as far
 * as it is read: a counted reference at +0x50 */
struct Held008ace60 : public Object016b9108 { /* derived name */
    u8 unknown24[0x2c];
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 */
};

struct Source008ace60 { /* derived name */
    u8 unknown0[0x58];
    AtomicRef0045c470<Held008ace60> held58; /* +0x58 */
};

extern const Type00503fb0 *D_581b040; /* derived name: the component's type */

/* derived name: the entry whose id is `id` (looked for without a bound: the
 * caller knows it is there) has its panel's component of the type at
 * 0x581b040 hold `value` in the reference at +0x50 of what the component
 * holds at +0x58; the panel and that object each held by a reference of
 * their own meanwhile. The reference is the caller's copy (0x89a9d4) */
/* the component's holder is taken whether or not the component was found
 * (null when it was not), so both misses reach the panel's release through
 * one null test (0x8ad056); equal in a module with func_00503fb0.cpp, which
 * defines the isKindOf the search inlines */
void FUN_008ace60(Entry008ab9e0 *entries, unsigned id, /* derived name */
                  AtomicRef0045c470<Object016b9108> value)
{
    unsigned i = 0;
    while (entries[i].item->id != id)
        ++i;
    const int index = i;
    AtomicRef0045c470<Object016b85e0> panel(
        reinterpret_cast<Object016b85e0 *>(entries[index].panel));
    Source008ace60 *source = reinterpret_cast<Source008ace60 *>(panel.get()->component(D_581b040));
    AtomicRef0045c470<Held008ace60> holder(source ? source->held58.get() : 0);
    if (holder.get())
        holder.get()->held50.set(value.get());
}

extern Name D_581ee20; /* derived name: the text those entries are cleared to */

/* an element of two of the lists (0x581eb28, 0x581ecf8): 8 bytes, the name
 * first; the base's list builder stores the name only, and its destructor
 * (0x8ab600, 0x8ab8f0) releases the name only, so the second word is left
 * as it was (not traced) */
struct Entry008ab600 { /* derived name */

    Entry008ab600(const Name &name) : name(name) {}

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

// NONMATCHING: not written beyond the lambdas. Slots 2 not matched: 0x8af240
// (the selected copy's index: edi in the base, spilled on the changed path
// only at 0x8af368; r14d in this build, every later register following),
// 0x8b0700 and 0x8b0eb0 (the base keeps each arm's step and state stores,
// where this build sinks them into one block: the sinkcond question, D54).
// Slots 0 and 1 not matched where the closure is copied tail first
// (0x16af550, 0x16af910, 0x16af960, 0x16afaf0, 0x16afe10, 0x16afeb0,
// 0x16af6e0, 0x16af730; round 153A's residual). Slot 2 of 0x16af6e0
// (0x8afc90): the sinkcond question as 0x8b0700. Slots 2 that clear a list
// (0x8b1d60, 0x8b2020, 0x8b2280, 0x8b2540, 0x8b1090): each loop's first five
// instructions, the base reloading clearList's closure from its spill before
// reading the entry's index (0x8b2090), this build after it: the post-RA
// scheduler's first pick, the instructions before it the base's. Slot 2 of 0x16af780 (0x8affc0):
// the sign compare scheduled before the add, registers renumbered. Slots 2 of 0x16afcd0 and 0x16afd70 (0x8b19a0, 0x8b1c10): the base
// has an LEA where this build adds or copies (`lea esi, [rsi + rdx]`, `lea
// esi, [rdx - 1]`): the two-address pass, not identified.
void FUN_0088b4e0(Owner0088b4e0 *self) /* derived name */
{
    Owner0088b4e0 *owner = self;
    bool changed = false;
    Name *names;
    unsigned count;
    Name title("");
    Name a1(""), b1(""), a2(""), b2(""), a3(""), b3(""), a4(""), b4(""), a5(""), a6(""), b6(""),
        a7("");
    void *closure = 0;
    void *unknown = 0;
    bool busy = false, done = false;
    Name yes(""), no("");
    int unknown970 = 0, unknown968 = 0, unknown980 = 0;
    Name yes2(""), no2("");
    unsigned countA = 0, countB = 0, countC = 0;
    Name label(""), help("");
    Name yes3(""), yes4(""), yes5(""), no3("");
    unsigned count3 = 0, count4 = 0;
    int unknown988 = 0, unknown990 = 0, unknown928 = 0, unknown930 = 0, unknown938 = 0,
        unknown940 = 0, unknown948 = 0, unknown950 = 0, unknown958 = 0, unknown960 = 0;
    // NONMATCHING: the base builds every list it hands out as a guarded static
    // copied from its locals before the first list (0x88cd1e to 0x88f912),
    // each destroyed by its own array destructor (0x8aa280 to 0x8ab970, in
    // this order); which local each element copies is not traced (the base
    // copies from rbp-0xf84, -0xf80, -0x1018 and on), so the elements here are
    // the draft's locals in turn and only each list's length is the base's
    static Name D_581e840[] = {title, a1, b1, a2, b2};
    static Name D_581e860[] = {a3, b3, a4, b4, a5};
    static Name D_581e880[] = {a6, b6, a7, yes, no, yes2};
    static Name D_581e8a0[] = {no2, label};
    static Name D_581e8b0[] = {help, yes3, yes4, yes5, no3};
    static Name D_581e8d0[] = {title, a1}; /* derived name: the choices' labels */
    static Name D_581e8e0[] = {b1, a2};
    static Name D_581e8f0[] = {b2, a3};
    static Name D_581e900[] = {b3, a4, b4}; /* derived name: the three entries of the second list */
    static Name D_581e920[] = {a5, a6, b6, a7};
    static Name D_581e940[] = {
        yes, no, yes2, no2, label, help, yes3}; /* derived name: the entries of three more lists */
    static Name D_581e968[] = {yes4, yes5, no3};
    static Name D_581e980[] = {title, a1}; /* derived name: the text an entry is cleared to */
    static Name D_581e990[] = {b1, a2, b2, a3, b3, a4, b4, a5, a6};
    static Name D_581e9c0[] = {b6, a7, yes, no, yes2, no2, label, help, yes3, yes4, yes5};
    static Name D_581ea00[] = {no3, title, a1, b1, a2, b2, a3, b3, a4, b4, a5, a6, b6, a7};
    static Name D_581ea40[] = {yes,  no,   yes2, no2,   label, help, yes3,
                               yes4, yes5, no3,  title, a1,    b1,   a2};
    static Name D_581ea80[] = {yes3}; /* derived name: the entries two later lists clear */
    static Name D_581ea90[] = {yes4};
    static Name D_581eaa0[] = {yes5};
    static Name D_581eab0[] = {b2, a3, b3, a4};
    static Name D_581eac8[] = {no3};
    static Name D_581ead8[] = {label};
    static Name D_581eae8[] = {help};
    static Name D_581eaf8[] = {b4, a5};
    static Name D_581eb08[] = {a6, b6};
    static Name D_581eb18[] = {a7, yes};
    static Entry008ab600 D_581eb28[] = {no, yes2, no2};
    static Name D_581eb50[] = {label, help, yes3, yes4, yes5, no3, title,
                               a1,    b1,   a2,   b2,   a3,   b3,  a4};
    static Name D_581eb90[] = {b4,   a5,   a6,   b6,   a7,  yes,   no, yes2, no2, label,
                               help, yes3, yes4, yes5, no3, title, a1, b1,   a2,  b2};
    static Name D_581ebf0[] = {a3, b3, a4, b4, a5, a6, b6, a7, yes, no};
    static Name D_581ec20[] = {yes2, no2, label, help, yes3, yes4, yes5, no3,   title,
                               a1,   b1,  a2,    b2,   a3,   b3,   a4,   b4,    a5,
                               a6,   b6,  a7,    yes,  no,   yes2, no2,  label, help};
    static Name D_581eca0[] = {yes3, yes4, yes5, no3, title, a1, b1, a2,  b2, a3,
                               b3,   a4,   b4,   a5,  a6,    b6, a7, yes, no};
    static Entry008ab600 D_581ecf8[] = {yes2, no2};
    static Name D_581ed10[] = {label, help, yes3,  yes4,  yes5, no3,  title, a1,   b1,   a2,
                               b2,    a3,   b3,    a4,    b4,   a5,   a6,    b6,   a7,   yes,
                               no,    yes2, no2,   label, help, yes3, yes4,  yes5, no3,  title,
                               a1,    b1,   a2,    b2,    a3,   b3,   a4,    b4,   a5,   a6,
                               b6,    a7,   yes,   no,    yes2, no2,  label, help, yes3, yes4,
                               yes5,  no3,  title, a1,    b1,   a2,   b2,    a3,   b3};
    auto setText = [&owner](Name id, Name text) { FUN_008ab9e0(owner, id.index, text); };
    auto clearTitle = [&setText, &title]() { setText(title, D_581e81c); };
    /* the list and its count taken by value: each read once (0x8af42a,
     * 0x8b10d5), the count stepped down after each entry (0x8b2126) */
    auto clearList = [&setText](const Name *ids, unsigned count, const Name &text) {
        for (; count; --count)
            setText(*ids++, text);
    };

    // NONMATCHING: the base builds these two (rbp-0x170, rbp-0x1a0) before
    // the call and destroys them after it; where they go is not traced
    std::function<void(Name)> ignore = [](Name) {};
    std::function<void()> none = []() {};
    FUN_008abb70(
        closure, names, count, unknown,
        [&a1, &b1, owner, &changed, &a2, &b2, &a3, &b3, &a4, &b4, &a5, &a6, &b6, &a7, &setText,
         &title, &clearList, &names, &count, &clearTitle](Name selected) {
            Owner0088b4e0 *menu = owner;
            if (a1 == selected || b1 == selected) {
                menu->unknown110 = 300;
                changed = true;
            }
            if (a2 == selected || b2 == selected) {
                menu->unknown110 = 400;
                changed = true;
            }
            if (a3 == selected || b3 == selected) {
                menu->unknown110 = 500;
                changed = true;
            }
            if (a4 == selected || b4 == selected) {
                menu->unknown110 = 600;
                changed = true;
            }
            if (a5 == selected) {
                menu->unknown110 = 700;
                changed = true;
            }
            if (a6 == selected || b6 == selected) {
                menu->unknown110 = 800;
                changed = true;
            }
            if (a7 == selected) {
                menu->unknown110 = 900;
                changed = true;
            }
            if (changed) {
                if (menu->unknown110 != 300)
                    FUN_0088b2b0("decide");
                setText(title, D_581e81c);
                clearList(names, count, D_581e81c);
                clearTitle();
            }
        },
        [owner, &changed]() {
            owner->unknown110 = 300;
            changed = true;
        },
        0, 1);

    FUN_008abb70(
        closure, D_581e900, 3, unknown,
        [&busy, &yes, self, &done, &no](Name selected) {
            Owner0088b4e0 *menu = self;
            busy = true;
            if (yes == selected) {
                FUN_0088b2b0("decide");
                busy = true;
                menu->unknown110++;
                menu->unknown124 = 1100;
                done = true;
            } else if (no == selected) {
                FUN_0088b2b0("cansel");
                busy = true;
                menu->unknown110++;
                menu->unknown124 = -1;
                done = true;
            }
        },
        [self, &busy, &done]() {
            /* the object is read before the sound is played (0x8b08f1) */
            Owner0088b4e0 *menu = self;
            FUN_0088b2b0("cansel");
            busy = true;
            menu->unknown110++;
            menu->unknown124 = -1;
            done = true;
        },
        1, 1);
    FUN_008ac880(
        closure, label, help,
        [&unknown970, &unknown968](float delta) -> float {
            Settings057c9390 *settings = D_57c9390->unknown100;
            float percent = settings->unknown48 * 50.0f + delta;
            percent = percent < 0.0f ? 0.0f : percent;
            percent = percent < 100.0f ? percent : 100.0f;
            settings->unknown48 = percent * 0.02f;
            return percent;
        },
        Name("slider_sfx"), 2.0f, 0.995f);

    FUN_008abb70(
        closure, D_581e940, countA, unknown,
        [&busy, &yes2, self, &changed, &no2](Name selected) {
            Owner0088b4e0 *menu = self;
            busy = true;
            if (yes2 == selected) {
                FUN_0088b2b0("decide");
                busy = true;
                menu->unknown110++;
                menu->unknown124 = 1200;
                changed = true;
            } else if (no2 == selected) {
                FUN_0088b2b0("cansel");
                busy = true;
                menu->unknown110++;
                menu->unknown124 = -1;
                changed = true;
            }
        },
        [self, &busy, &clearList, &countA, &countB, &countC, &changed]() {
            Owner0088b4e0 *menu = self;
            FUN_0088b2b0("cansel");
            busy = true;
            clearList(D_581e940, countA, D_581ee20);
            clearList(D_581e968, countB, D_581ee20);
            clearList(D_581e980, countC, D_581ee20);
            menu->unknown110++;
            menu->unknown124 = -1;
            changed = true;
        },
        1, 1);
    FUN_008ac880(
        closure, label, help,
        [&unknown980, &unknown968](float delta) -> float {
            Settings057c9390 *settings = D_57c9390->unknown100;
            float percent = settings->unknown58 * 100.0f + delta;
            if (percent < 0.0f) {
                percent = 0.0f;
            }
            if (percent > 100.0f) {
                percent = 100.0f;
            }
            settings->unknown58 = percent * 0.01f;
            return percent;
        },
        Name("slider_sfx"), 2.0f, 0.995f);

    FUN_008abb70(
        closure, &yes3, 1, unknown,
        [&busy, &yes3, self, &clearList, &count3, &done](Name selected) {
            Owner0088b4e0 *menu = self;
            busy = true;
            if (yes3 == selected) {
                FUN_0088b2b0("decide");
                busy = true;
                clearList(D_581ea80, count3, D_581ee20);
                menu->unknown110++;
                done = true;
            }
        },
        [self, &busy, &clearList, &count3, &done]() {
            Owner0088b4e0 *menu = self;
            FUN_0088b2b0("cansel");
            busy = true;
            clearList(D_581ea80, count3, D_581ee20);
            menu->unknown110++;
            done = true;
        },
        1, 1);

    FUN_008abb70(
        closure, &yes4, 1, unknown,
        [&busy, &yes4, self, &clearList, &count4, &done](Name selected) {
            Owner0088b4e0 *menu = self;
            busy = true;
            if (yes4 == selected) {
                FUN_0088b2b0("decide");
                busy = true;
                clearList(D_581eaa0, count4, D_581ee20);
                menu->unknown110++;
                done = true;
            }
        },
        [self, &busy, &clearList, &count4, &done]() {
            Owner0088b4e0 *menu = self;
            FUN_0088b2b0("cansel");
            busy = true;
            clearList(D_581eaa0, count4, D_581ee20);
            menu->unknown110++;
            done = true;
        },
        1, 1);

    FUN_008abb70(
        closure, D_581e900, 2, unknown,
        [&busy, &no3, self, &done, &yes5](Name selected) {
            Owner0088b4e0 *menu = self;
            busy = true;
            if (no3 == selected) {
                FUN_0088b2b0("cansel");
                busy = true;
                menu->unknown110++;
                menu->unknown124 = -1;
                done = true;
            } else if (yes5 == selected) {
                FUN_0088b2b0("decide");
                busy = true;
                menu->unknown110++;
                menu->unknown124 = 1000;
                done = true;
            }
        },
        [self, &busy, &done]() {
            Owner0088b4e0 *menu = self;
            FUN_0088b2b0("cansel");
            busy = true;
            menu->unknown110++;
            menu->unknown124 = -1;
            done = true;
        },
        1, 1);

    /* the camera speeds (+0x40, +0x44): the slider sets their size and
     * keeps each one's sign */
    FUN_008ac880(
        closure, label, help,
        [&unknown970, &unknown968](float delta) -> float {
            Settings057c9390 *settings = D_57c9390->unknown100;
            float percent = (fabsf(settings->unknown40) - 0.5f) * 100.0f + delta;
            percent = percent < 0.0f ? 0.0f : percent;
            percent = percent > 100.0f ? 100.0f : percent;
            float speed = percent * 0.01f + 0.5f;
            settings->unknown40 = settings->unknown40 > 0.0f ? speed : -speed;
            settings = D_57c9390->unknown100;
            settings->unknown44 = settings->unknown44 <= 0.0f ? -speed : speed;
            return percent;
        },
        Name("slider_sfx"), 2.0f, 0.995f);

    /* the values the sliders show */
    FUN_008ac610(
        closure, label, help, []() -> float { return D_57c9390->unknown100->unknown48 * 50.0f; },
        2.0f, 0.995f);
    FUN_008ac610(
        closure, label, help, []() -> float { return D_57c9390->unknown100->unknown58 * 100.0f; },
        2.0f, 0.995f);
    FUN_008ac610(
        closure, label, help, []() -> float { return D_57c9390->unknown100->unknown50 * 100.0f; },
        2.0f, 0.995f);
    FUN_008ac610(
        closure, label, help, []() -> float { return D_57c9390->unknown100->unknown54 * 100.0f; },
        2.0f, 0.995f);
    FUN_008ac610(
        closure, label, help,
        []() -> float { return (fabsf(D_57c9390->unknown100->unknown40) - 0.5f) * 100.0f; }, 2.0f,
        0.995f);

    /* the choices (0x8a0513 on): the first a member of the object, the
     * camera axes inverted or not, and two settings packed in +0x4c as
     * (a * 2 + b) + 1, a of three and b of two */
    Refresh008ac030 refresh = {0, 0};
    Name choiceA(""), choiceB("");
    FUN_008ac270(
        closure, self->unknown130, [self]() { return self->unknown140; },
        // 0x8af940 (slot 2 of 0x16af640): the base keeps both copied names' indices in
        // registers across their `lock xadd`s by the memory dependence rule
        // (tools/patches/llvm-3.7.1-atomic-01-ordered-rmw-uncaptured-local.patch).
        [self, &refresh, &choiceA, &choiceB](int step) {
            Owner0088b4e0 *menu = self;
            menu->unknown140 = (step + menu->unknown140 + 2) % 2;
            FUN_008ac030(&refresh, menu->unknown130, choiceA, choiceB, menu->unknown140);
            return menu->unknown140;
        });
    FUN_008ac880(
        closure, label, help,
        [&unknown988, &unknown968](float delta) -> float {
            Settings057c9390 *settings = D_57c9390->unknown100;
            float percent = settings->unknown50 * 100.0f + delta;
            percent = percent < 0.0f ? 0.0f : percent;
            percent = percent > 100.0f ? 100.0f : percent;
            settings->unknown50 = percent * 0.01f;
            return percent;
        },
        Name("slider_music"), 2.0f, 0.995f);
    FUN_008ac270(
        closure, D_581e8d0,
        [&unknown928]() -> int { return D_57c9390->unknown100->unknown44 <= 0.0f; },
        [&unknown928, &unknown930](int) -> int {
            Settings057c9390 *settings = D_57c9390->unknown100;
            /* the new choice is the other one: computed before the flip */
            float speed = settings->unknown44;
            int choice = speed <= 0.0f ? 0 : 1;
            settings->unknown44 = -speed;
            return choice;
        });
    FUN_008ac880(
        closure, label, help,
        [&unknown990, &unknown968](float delta) -> float {
            Settings057c9390 *settings = D_57c9390->unknown100;
            float percent = settings->unknown54 * 100.0f + delta;
            percent = percent < 0.0f ? 0.0f : percent;
            percent = percent > 100.0f ? 100.0f : percent;
            settings->unknown54 = percent * 0.01f;
            return percent;
        },
        Name("slider_sfx"), 2.0f, 0.995f);
    FUN_008ac270(
        closure, D_581e8e0,
        [&unknown938]() -> int { return D_57c9390->unknown100->unknown40 <= 0.0f; },
        [&unknown938, &unknown940](int) -> int {
            Settings057c9390 *settings = D_57c9390->unknown100;
            /* the new choice is the other one: computed before the flip */
            float speed = settings->unknown40;
            int choice = speed <= 0.0f ? 0 : 1;
            settings->unknown40 = -speed;
            return choice;
        });
    FUN_008ac270(
        closure, D_581e968,
        [&unknown948]() -> int { return (D_57c9390->unknown100->unknown4c - 1) / 2; },
        [&unknown948, &unknown950](int step) -> int {
            Settings057c9390 *settings = D_57c9390->unknown100;
            unsigned a = (settings->unknown4c - 1) / 2;
            unsigned next = (step + a + 3) % 3;
            if (a != next)
                settings->unknown4c = (int)(settings->unknown4c - 1) % 2 + next * 2 + 1;
            return next;
        });
    FUN_008ac270(
        closure, D_581e980, [&unknown958]() -> int { return D_57c9390->unknown100->unknown4c % 2; },
        [&unknown958, &unknown960](int step) -> int {
            Settings057c9390 *settings = D_57c9390->unknown100;
            unsigned current = settings->unknown4c % 2;
            unsigned b = (step + settings->unknown4c) % 2;
            if (current != b)
                settings->unknown4c = ((int)(settings->unknown4c - 1) / 2 * 2 + (b ^ 1)) + 1;
            return b;
        });
}
