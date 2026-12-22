/* src/include/tlg_game_tree01373fe0.h: the library's red-black tree behind
 * its maps and sets, as far as the insertions read it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TREE01373FE0_H
#define TLG_GAME_TREE01373FE0_H

#include <functional>
#include <new>

#include "tlg_types.h"

namespace std
{
[[noreturn]] void _Xlength_error(const char *message); /* the import _ZSt14_Xlength_errorPKc */
}

/* derived names: a node: its three links, its color (0 red, 1 black) and
 * whether it is the head, then the element at its own alignment (+0x1a for a
 * u16, +0x20 for a map's pair) */
template <class T> struct TreeNode01373fe0 { /* derived name */
    TreeNode01373fe0 *left;                  /* +0x0 */
    TreeNode01373fe0 *parent;                /* +0x8 */
    TreeNode01373fe0 *right;                 /* +0x10 */
    char color;                              /* +0x18 */
    bool isNil;                              /* +0x19 */
    T value;
};

/* derived names: a position in a tree: the node at +0x10 behind two words
 * the insertions leave as they are */
template <class T> struct TreeIterator01373fe0 { /* derived name */
    void *unknown0;
    void *unknown8;
    TreeNode01373fe0<T> *node; /* +0x10 */
};

/* derived names: the tree: the head at +0x8 (its parent the root, its left
 * and right the first and the last node), the number of nodes at +0x10 */
template <class T> struct Tree01373fe0 { /* derived name */
    typedef TreeNode01373fe0<T> Node;

    enum { RED, BLACK };

    /* the most nodes the tree may hold: as many as fit in the address
     * space, less one */
    static u64 maximum() /* derived name */
    {
        return ~u64(0) / sizeof(Node) - 1;
    }

    /* a red node of its own holding a copy of `value`, linked to the head */
    Node *makeNode(const T &value) /* derived name */
    {
        Node *node = static_cast<Node *>(operator new(sizeof(Node)));
        if (!node)
            std::_Xbad_alloc();
        node->left = head;
        node->parent = head;
        node->right = head;
        node->color = RED;
        node->isNil = false;
        new (&node->value) T(value);
        return node;
    }

    /* the node's right child put in its place, the node its left child */
    void rotateLeft(Node *node) /* derived name */
    {
        Node *child = node->right;
        node->right = child->left;
        if (!child->left->isNil)
            child->left->parent = node;
        child->parent = node->parent;
        if (node == head->parent)
            head->parent = child;
        else if (node == node->parent->left)
            node->parent->left = child;
        else
            node->parent->right = child;
        child->left = node;
        node->parent = child;
    }

    /* the node's left child put in its place, the node its right child */
    void rotateRight(Node *node) /* derived name */
    {
        Node *child = node->left;
        node->left = child->right;
        if (!child->right->isNil)
            child->right->parent = node;
        child->parent = node->parent;
        if (node == head->parent)
            head->parent = child;
        else if (node == node->parent->right)
            node->parent->right = child;
        else
            node->parent->left = child;
        child->right = node;
        node->parent = child;
    }

    u64 unknown0;
    Node *head; /* +0x8 */
    u64 size;   /* +0x10 */
};

/* derived names: a copy of `value` put into the tree under `where`, to its
 * left or right, its place written to `inserted`; the library's length error
 * for a full tree (`lea rdi, "map/set<T> too long"; call; ud2`). The
 * colors are put right from the new node up; in each arm the rotations stand
 * before the recoloring (the block laid out before the loop's next turn is
 * the recoloring's: the two arms' last stores stay apart, 0x13741f6 and
 * 0x137426e). The place
 * is an object handed in, not a value returned: nothing puts its address in
 * rax before the return. */
template <class T>
void insertAt(TreeIterator01373fe0<T> &inserted, Tree01373fe0<T> &tree, bool addLeft,
              TreeNode01373fe0<T> *where, const T &value) /* derived name */
{
    if (Tree01373fe0<T>::maximum() <= tree.size)
        std::_Xlength_error("map/set<T> too long");
    TreeNode01373fe0<T> *node = tree.makeNode(value);
    ++tree.size;
    node->parent = where;
    if (where == tree.head) {
        tree.head->parent = node;
        tree.head->left = node;
        tree.head->right = node;
    } else if (addLeft) {
        where->left = node;
        if (where == tree.head->left)
            tree.head->left = node;
    } else {
        where->right = node;
        if (where == tree.head->right)
            tree.head->right = node;
    }
    for (TreeNode01373fe0<T> *current = node; current->parent->color == Tree01373fe0<T>::RED;) {
        if (current->parent == current->parent->parent->left) {
            TreeNode01373fe0<T> *uncle = current->parent->parent->right;
            if (uncle->color != Tree01373fe0<T>::RED) {
                if (current == current->parent->right) {
                    current = current->parent;
                    tree.rotateLeft(current);
                }
                current->parent->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                tree.rotateRight(current->parent->parent);
            } else {
                current->parent->color = Tree01373fe0<T>::BLACK;
                uncle->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                current = current->parent->parent;
            }
        } else {
            TreeNode01373fe0<T> *uncle = current->parent->parent->left;
            if (uncle->color != Tree01373fe0<T>::RED) {
                if (current == current->parent->left) {
                    current = current->parent;
                    tree.rotateRight(current);
                }
                current->parent->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                tree.rotateLeft(current->parent->parent);
            } else {
                current->parent->color = Tree01373fe0<T>::BLACK;
                uncle->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                current = current->parent->parent;
            }
        }
    }
    tree.head->parent->color = Tree01373fe0<T>::BLACK;
    inserted.node = node;
}

/* derived names: the same with the node made by the caller; a full tree
 * destroys it first */
template <class T>
void insertNodeAt(TreeIterator01373fe0<T> &inserted, Tree01373fe0<T> &tree, bool addLeft,
                  TreeNode01373fe0<T> *where, TreeNode01373fe0<T> *node) /* derived name */
{
    if (Tree01373fe0<T>::maximum() <= tree.size) {
        node->value.~T();
        operator delete(node);
        std::_Xlength_error("map/set<T> too long");
    }
    ++tree.size;
    node->parent = where;
    if (where == tree.head) {
        tree.head->parent = node;
        tree.head->left = node;
        tree.head->right = node;
    } else if (addLeft) {
        where->left = node;
        if (where == tree.head->left)
            tree.head->left = node;
    } else {
        where->right = node;
        if (where == tree.head->right)
            tree.head->right = node;
    }
    for (TreeNode01373fe0<T> *current = node; current->parent->color == Tree01373fe0<T>::RED;) {
        if (current->parent == current->parent->parent->left) {
            TreeNode01373fe0<T> *uncle = current->parent->parent->right;
            if (uncle->color != Tree01373fe0<T>::RED) {
                if (current == current->parent->right) {
                    current = current->parent;
                    tree.rotateLeft(current);
                }
                current->parent->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                tree.rotateRight(current->parent->parent);
            } else {
                current->parent->color = Tree01373fe0<T>::BLACK;
                uncle->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                current = current->parent->parent;
            }
        } else {
            TreeNode01373fe0<T> *uncle = current->parent->parent->left;
            if (uncle->color != Tree01373fe0<T>::RED) {
                if (current == current->parent->left) {
                    current = current->parent;
                    tree.rotateRight(current);
                }
                current->parent->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                tree.rotateLeft(current->parent->parent);
            } else {
                current->parent->color = Tree01373fe0<T>::BLACK;
                uncle->color = Tree01373fe0<T>::BLACK;
                current->parent->parent->color = Tree01373fe0<T>::RED;
                current = current->parent->parent;
            }
        }
    }
    tree.head->parent->color = Tree01373fe0<T>::BLACK;
    inserted.node = node;
}

#endif
