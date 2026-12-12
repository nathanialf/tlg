/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_57db090; /* derived name: the component's type */
extern Type00503fb0 *D_581cb60; /* derived name: the parts' type */
extern const char D_156ed79[];  /* derived name: the part holder's name contains it */
extern const char D_156ed8e[];  /* derived name: the first part's name contains it */
extern const char D_156eda3[];  /* derived name: the second part's name contains it */

/* derived names: under the world's reader lock, among the node's children
 * (it usable, bit 0 at +0x24): the component of the type D_57db090 points
 * to of the last child that has one; of the others, those whose name holds
 * the string at 0x156ed79 are searched for two children of the type
 * D_581cb60 points to, one whose name holds the string at 0x156ed8e and one
 * whose name holds the one at 0x156eda3 (the search stops when both are
 * found). True and the three stored when all three are found; the three
 * cleared first. */
// NONMATCHING: mini with func_00503fb0.cpp 655 bytes against 690, 25/178 (round 1117E): every
// block and call the base's; left the allocation of the loop-carried values: the base keeps the
// node in r15 and the component in r12, the first part a phi stored to its slot after the two
// tests (`mov rax, rbx` on the first, the slot read back on the second) and the second part in a
// slot (cmovne then a store); here the node is rbx, the component r15, the second part r13 (the
// conditions' order in the source changes nothing: one IR)
bool FUN_004b02b0(Object016b85e0 *node, Object016b9108 **second, Object016b9108 **first,
                  Component00503fb0 **component) /* derived name */
{
    *second = 0;
    *first = 0;
    *component = 0;
    if (!node || !(node->unknown24 & 1))
        return false;
    D_5938c40->world->lockRead();
    Component00503fb0 *found = 0;
    Object016b9108 *a = 0;
    Object016b9108 *b = 0;
    const int count = node->children.size();
    for (int i = 0; i < count; ++i) {
        Object016b85e0 *child = node->children.at(i).get();
        if (Component00503fb0 *c = child->component(D_57db090)) {
            found = c;
        } else if (strstr(child->name.string(), D_156ed79)) {
            const int parts = child->children.size();
            Ref00503fb0<Object016b85e0> *children = child->children.begin();
            for (long j = 0; j < parts; ++j) {
                Object016b9108 *part = children[j].get();
                if (!part || !part->isKindOf(D_581cb60))
                    continue;
                const char *name = part->name.string();
                if (strstr(name, D_156ed8e))
                    a = part;
                else if (strstr(name, D_156eda3))
                    b = part;
                if (a && b)
                    break;
            }
        }
    }
    D_5938c40->world->unlockRead();
    if (!found || !a || !b)
        return false;
    *second = b;
    *first = a;
    *component = found;
    return true;
}
