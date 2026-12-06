/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: FUN_0134d0e0, called by slots 11, 13 to 16 of the vtables
 * at 0x16a8830 and 0x16c7608 (FUN_0134d0a0, FUN_0134d700 and on) and by
 * FUN_006749c0: the links between the objects of the array at +0x258 made
 * again from the array at +0x270. Each object of the first array has a
 * list of ints at +0x248 (the indices of its links), emptied first with its
 * block kept (only the count stored, `mov dword [rcx+0x250], 0`); each
 * entry of the second joins the two objects at +0x238 and +0x240, gets its
 * own index at +0x258, and its index is added to both objects' lists where
 * it is not there yet (the search through at(int), `movsxd`, a bool, then the
 * append with the growth in line). The classes are not traced; the second
 * array is the one tlg_game_object00823c90.h names. */
struct Links0134d0e0 : Array05943280<int> { /* derived name */

    /* the count cleared, the block and its capacity kept */
    void forget() /* derived name */
    {
        count = 0;
    }
};

struct Node0134d0e0 { /* derived name */

    /* whether the list holds the link's index (the elements read through
     * at(int): `movsxd rdx, ecx; cmp [rax+rdx*4], ebx; je`) */
    bool hasLink(int index) const /* derived name */
    {
        for (unsigned i = 0; i < links.size(); ++i)
            if (links.at(i) == index)
                return true;
        return false;
    }

    u8 unknown0[0x248];
    Links0134d0e0 links; /* +0x248 */
};

struct Link0134d0e0 { /* derived name */
    u8 unknown0[0x238];
    Node0134d0e0 *from; /* +0x238 */
    Node0134d0e0 *to;   /* +0x240 */
    u8 unknown248[0x10];
    int index; /* +0x258 */
};

struct Graph0134d0e0 { /* derived name */
    u8 unknown0[0x258];
    Array05943280<Node0134d0e0 *> nodes; /* +0x258 */
    Array05943280<Link0134d0e0 *> links; /* +0x270 */
};

void FUN_0134d0e0(Graph0134d0e0 *self) /* derived name */
{
    for (unsigned i = 0; i < self->nodes.size(); ++i)
        self->nodes.at(i)->links.forget();
    for (unsigned i = 0; i < self->links.size(); ++i) {
        Link0134d0e0 *link = self->links.at(i);
        link->index = i;
        if (!link->from->hasLink(i))
            link->from->links.push(i);
        if (!link->to->hasLink(i))
            link->to->links.push(i);
    }
}
