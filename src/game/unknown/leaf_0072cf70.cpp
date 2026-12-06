/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: a map of 32 buckets of nodes chained at +0x10, each node a
 * name and an object; walked by an iterator that keeps a copy of the
 * current node's name and the node after it */
struct Map0072cf70 { /* derived name */

    struct Node {
        u32 unknown0;          /* +0x0 */
        Name key;              /* +0x4 */
        Object016b9108 *value; /* +0x8 */
        Node *next;            /* +0x10 */
    };

    class Iterator
    {
      public:
        explicit Iterator(const Map0072cf70 *map) : map(map), bucket(0), value(0)
        {
            Node *node = 0;
            while (bucket < 32) {
                node = map->buckets[bucket++];
                if (node)
                    break;
            }
            if (node) {
                next = following(node);
                key = node->key;
                value = &node->value;
            }
        }

        Object016b9108 *const *current() const
        {
            return value;
        }

        void advance()
        {
            if (next) {
                Node *node = next;
                next = following(node);
                key = node->key;
                value = &node->value;
            } else {
                value = 0;
            }
        }

      private:
        Node *nextBucket()
        {
            while (bucket < 32) {
                Node *node = map->buckets[bucket++];
                if (node)
                    return node;
            }
            return 0;
        }

        Node *following(Node *node)
        {
            return node->next ? node->next : nextBucket();
        }

        const Map0072cf70 *map;
        unsigned bucket;
        Node *next;
        Name key;
        Object016b9108 *const *value;
    };

    Node *buckets[32];
};

struct Owner0072cf70 { /* derived name */
    u8 unknown0[0x1190];
    Map0072cf70 map; /* +0x1190 */
};

/* derived names: whether an object of the owner's map has the name given
 * (FUN_007204d0, FUN_00742080) */
// NONMATCHING: 10/129, 384 bytes against 448 (2 compiles). The base walks with the name's reference in
// rsi, read again after each step (`mov ecx, [rsi]`, 0x72d0c0), and keeps a second short loop for the
// last node (0x72d0d5: the value tested, compared, then cleared); this build moves the reference to r14
// and folds the last node into the main loop. The first bucket's scan is the base's form (a node read
// into one variable from 0, 0x72cf84); the following node's scan answers 0 when the buckets end
// (0x72cfe2, 0x72d077), as here
int FUN_0072cf70(const Owner0072cf70 *self, const Name &name) /* derived name */
{
    for (Map0072cf70::Iterator it(&self->map); it.current(); it.advance())
        if ((*it.current())->name == name)
            return 1;
    return 0;
}
