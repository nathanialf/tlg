/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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
