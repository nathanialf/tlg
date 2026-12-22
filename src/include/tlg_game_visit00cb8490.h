#ifndef TLG_GAME_VISIT00CB8490_H
#define TLG_GAME_VISIT00CB8490_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_type.h"

/* derived names: what FUN_00cb8490 calls with each object of a type and its
 * caller's argument: 0 ends the walk (`test eax, eax; je` at 0xcb85f6). One
 * type for every visitor (the base passes visitors of components, nodes and
 * tasks, with a float's, an int's or a context's address or a null, to the one
 * function): each takes the object and the argument for what its caller
 * handed. */
typedef int (*Visitor00cb8490)(Object016b9108 *object, void *argument);

/* each object of the type this thread may use handed to the visitor
 * (leaf_00cb8490.cpp) */
void FUN_00cb8490(Type00503fb0 *type, Visitor00cb8490 visit, void *argument); /* derived name */

/* derived names: the argument a caller of FUN_00cb8490 hands its visitor by
 * address when it is one number: an 8-byte object on the caller's frame
 * whose first four bytes hold a float (FUN_0133f330 at [rbp-0x28], FUN_0133fac0
 * at [rbp-0x18]: a 4-byte hole between it and the stack guard at the next
 * 8 bytes, where a float of its own sits 4 bytes higher) or an int
 * (FUN_01331f60, FUN_01340240, FUN_01340310, FUN_01342d50: the same slot).
 * The members are what those callers store; the pointer is the width. A
 * guess at the source form that the bytes accept. */
union VisitArgument00cb8490 { /* derived name */
    int whole;                /* derived name */
    float number;             /* derived name */
    void *pointer;
};

#endif
