/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_sce_kernel.h"

#include <functional>

/* derived names: a node of the red-black tree below (leaf_00e96ef0.cpp) */
struct Node00e96ef0 {     /* derived name */
    Node00e96ef0 *left;   /* derived name */
    Node00e96ef0 *parent; /* derived name; not read here */
    Node00e96ef0 *right;  /* derived name */
    u8 color;             /* derived name; not read here */
    bool isNil;           /* derived name */
};

void FUN_00e96ef0(Node00e96ef0 *node); /* derived name: a subtree's nodes freed */

/* derived names: a map's tree, its head node allocated on its own: the
 * destructor frees every node from the root (the head's parent), points the
 * head at itself, clears the size and frees the head */
struct Tree00e96c10 { /* derived name */

    /* the head and the size cleared, then the head made: a node of its own
     * linked to itself, black and nil (operator new, _Xbad_alloc on null) */
    Tree00e96c10() : head(0), size(0)
    {
        head = makeHead();
    }

    static Node00e96ef0 *makeHead() /* derived name */
    {
        Node00e96ef0 *node = static_cast<Node00e96ef0 *>(operator new(sizeof(Node00e96ef0)));
        if (!node)
            std::_Xbad_alloc();
        node->left = node;
        node->parent = node;
        node->right = node;
        node->color = 1;
        node->isNil = true;
        return node;
    }

    ~Tree00e96c10()
    {
        FUN_00e96ef0(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        operator delete(head);
    }

    Node00e96ef0 *head; /* +0x0 */
    size_t size;        /* +0x8 */
};

/* derived names: an event flag deleted with its holder, the handle cleared */
struct EventFlag00e96c10 { /* derived name */

    EventFlag00e96c10() : handle(0) {}

    ~EventFlag00e96c10()
    {
        if (handle) {
            sceKernelDeleteEventFlag(handle);
            handle = 0;
        }
    }

    SceKernelEventFlag handle;
};

/* derived names: the class whose vtable is at 0x16be290
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e96a80):
 * a scene node (tlg_game_object016b85e0.h). Its complete destructor
 * FUN_00e96c10 is its members' destructors, last first (the body is empty):
 * the block at +0x2f8, the event flags at +0x2e8 and +0x2d8, the tree at
 * +0x288, the block at +0x268, the references at +0x260 and +0x258, the
 * array at +0x240 and the reference at +0x238, then the scene node's
 * destructor as a tail call. FUN_00e96ed0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable.
 * The members' types beyond their teardown are not traced. */
class Object016be290 : public Object016b85e0 /* derived name */
{
  public:
    Object016be290(const Name &name);
    virtual ~Object016be290();

  private:
    Ref00503fb0<Object016b9108> reference238;                 /* +0x238 */
    Array01343a80<Ref00503fb0<Object016b9108>> references240; /* +0x240 */
    Ref00503fb0<Object016b9108> reference258;                 /* +0x258 */
    Ref00503fb0<Object016b9108> reference260;                 /* +0x260 */
    Array01343a80<int> array268;                              /* +0x268: its elements not traced */
    u8 unknown280[0x8];
    Tree00e96c10 tree288; /* +0x288 */
    /* +0x298 to +0x2d7: the constructor's values (zeros, 4.0f, -1); not
     * read here */
    void *unknown298;
    void *unknown2a0;
    void *unknown2a8;
    float unknown2b0;
    int unknown2b4;
    int unknown2b8;
    int unknown2bc;
    void *unknown2c0;
    void *unknown2c8;
    void *unknown2d0;
    EventFlag00e96c10 flag2d8;   /* +0x2d8 */
    int unknown2e0;              /* +0x2e0: 1 from the constructor */
    EventFlag00e96c10 flag2e8;   /* +0x2e8 */
    int unknown2f0;              /* +0x2f0: 1 from the constructor */
    Array01343a80<int> array2f8; /* +0x2f8: its elements not traced */
};

static_assert(sizeof(Object016be290) == 0x310, "Object016be290"); /* FUN_00e96920 allocates 0x310 */

/* derived name: the constructor (FUN_00e96a80): the scene node built with
 * the name, the members in their order, then +0x2c0 and +0x2c8 cleared */
Object016be290::Object016be290(const Name &name)
    : Object016b85e0(name), unknown298(0), unknown2a0(0), unknown2a8(0), unknown2b0(4.0f),
      unknown2b4(0), unknown2b8(0), unknown2bc(-1), unknown2d0(0), unknown2e0(1), unknown2f0(1)
{
    unknown2c0 = 0;
    unknown2c8 = 0;
}

Object016be290::~Object016be290() {}
