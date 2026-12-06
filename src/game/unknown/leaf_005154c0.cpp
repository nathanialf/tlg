/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a link of the list below (next at +0x0, previous at +0x8) */
struct Link005154c0 {       /* derived name */
    Link005154c0 *next;     /* +0x0 */
    Link005154c0 *previous; /* +0x8 */
};

/* derived names: an object with a list of links (head +0x280, tail +0x288)
 * that are either one block (mode 1) or each their own (mode 0) */
struct Object005154c0 { /* derived name */
    u8 unknown0[0x268];
    int mode; /* +0x268 */
    u8 unknown26c[0x14];
    Link005154c0 *head; /* +0x280 */
    Link005154c0 *tail; /* +0x288 */

    void remove(Link005154c0 *link) /* derived name */
    {
        if (link->previous)
            link->previous->next = link->next;
        else
            head = link->next;
        if (link->next)
            link->next->previous = link->previous;
        else
            tail = link->previous;
    }

    /* a link put at the end of the list (derived name) */
    void append(Link005154c0 *link)
    {
        if (head) {
            tail->next = link;
            link->previous = tail;
            link->next = 0;
            tail = link;
        } else {
            head = link;
            tail = link;
            link->next = 0;
            link->previous = 0;
        }
    }
};

/* derived names: what the list's links are (FUN_00516460 makes them; the
 * float at +0x10 and the two points FUN_005155c0 copies from another
 * object's) */
struct Node00516460 : Link005154c0 { /* derived name */

    Node00516460()
    {
        next = 0;
        previous = 0;
    }

    float unknown10;   /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
};

/* derived names: empties the list: in mode 1 every link taken out and the
 * block they share (the first) freed with delete[], then mode 0; in mode 0
 * each link taken out and deleted. Callers not traced. */
void FUN_005154c0(Object005154c0 *self) /* derived name */
{
    if (self->mode == 1) {
        if (Link005154c0 *block = self->head) {
            while (Link005154c0 *link = self->head)
                self->remove(link);
            delete[] block;
        }
        self->mode = 0;
    } else if (self->mode == 0) {
        while (Link005154c0 *link = self->head) {
            self->remove(link);
            delete link;
        }
    }
}

/* derived names: `count` links made from the table's first heap and put on
 * the list: in mode 1 as one block, the object's mode becoming 1; in mode 0
 * each its own (FUN_005155c0, FUN_00516950) */
void FUN_00516460(Object005154c0 *self, unsigned count, const int &mode) /* derived name */
{
    ThreadHeapScope05943280 scope(D_5943280[0]);
    if (mode == 1) {
        Node00516460 *nodes = new Node00516460[count];
        for (unsigned i = 0; i < count; ++i)
            self->append(&nodes[i]);
        self->mode = 1;
    } else if (mode == 0) {
        for (unsigned i = 0; i < count; ++i)
            self->append(new Node00516460);
    }
}
