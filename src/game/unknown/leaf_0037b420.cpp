/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134df00.h"

/* derived names: a counted list of the objects FUN_0134df00 empties, its
 * array at +0x10 */
class List0037b420 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknownc[0x4];
    Array05943280<Ref00503fb0<Object0134df00>> items; /* +0x10 */
};

/* derived names: two lists the group's objects are also in */
struct Lists0037b420 { /* derived name */
    u8 unknown0[0x10];
    List0037b420 *first;  /* +0x10 */
    List0037b420 *second; /* +0x18 */
};

/* derived names: the elements of the group's two arrays; only the fields
 * its reset clears are traced */
struct Entry0037b420a { /* derived name */
    u8 unknown0[0x28];
    void *unknown28; /* +0x28 */
};

struct Entry0037b420b { /* derived name */
    u8 unknown0[0x4c];
    u8 unknown4c; /* +0x4c */
    u8 unknown4d[0x7];
    u8 unknown54; /* +0x54 */
};

/* derived names: the group FUN_003806f0 resets (0x38078c on its stack,
 * 0x38177e at +0x38 of an object): two arrays of pointers, two lists, two
 * pairs of objects and the lists the second pair is also in */
struct Group0037b420 { /* derived name */
    void reset();      /* derived name; FUN_0037b420 */

    Array05943280<Entry0037b420a *> entries0;    /* +0x0 */
    Array05943280<Entry0037b420b *> entries18;   /* +0x18 */
    AtomicRef0045c470<List0037b420> list30;      /* +0x30 */
    AtomicRef0045c470<List0037b420> list38;      /* +0x38 */
    AtomicRef0045c470<Object0134df00> held40[2]; /* +0x40 */
    AtomicRef0045c470<Object0134df00> held50[2]; /* +0x50 */
    Lists0037b420 *lists60;                      /* +0x60 */
};

/* derived name: every object of the list let go of what it holds, then the
 * list emptied */
static inline void emptyList(const AtomicRef0045c470<List0037b420> &list) /* derived name */
{
    if (!list.get())
        return;
    const unsigned count = list.get()->items.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_0134df00(list.get()->items.at(i).get());
    list.get()->items.removeAll();
}

/* derived name: every reference to the object taken out of the list, the
 * last first: the element read at the signed 64-bit index (`[rax+rbx*8-8]`),
 * the object read again for each (0x37b7d2) */
static inline void takeOut(List0037b420 *list, const AtomicRef0045c470<Object0134df00> &object)
{
    const int count = list->items.size();
    for (s64 i = count; i > 0; --i)
        if (list->items.begin()[i - 1].get() == object.get())
            list->items.removeAt(i - 1);
}

/* derived name: the lists emptied and dropped, the second pair taken out of
 * the lists it is also in, both pairs emptied and dropped, and the entries'
 * fields cleared */
void Group0037b420::reset()
{
    emptyList(list30);
    emptyList(list38);
    list30.clear();
    list38.clear();
    if (lists60) {
        takeOut(lists60->first, held50[0]);
        takeOut(lists60->second, held50[1]);
    }
    for (int i = 0; i < 2; ++i) {
        if (held40[i].get()) {
            FUN_0134df00(held40[i].get());
            held40[i].clear();
        }
        if (held50[i].get()) {
            FUN_0134df00(held50[i].get());
            held50[i].clear();
        }
    }
    const unsigned count0 = entries0.size();
    for (unsigned i = 0; i < count0; ++i)
        entries0.at(i)->unknown28 = 0;
    const unsigned count18 = entries18.size();
    for (unsigned i = 0; i < count18; ++i) {
        entries18.at(i)->unknown4c = 0;
        entries18.at(i)->unknown54 = 0;
    }
}
