#ifndef TLG_GAME_VISIT00CB8490_H
#define TLG_GAME_VISIT00CB8490_H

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
