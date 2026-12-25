/* src/include/tlg_game_record00204260.h: the record of a debug geometry's
 * trace (game region; docs/TARGETS.md), moved out of leaf_00204260.cpp.
 * Every name here is derived. */
#ifndef TLG_GAME_RECORD00204260_H
#define TLG_GAME_RECORD00204260_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the 0x38-byte history record of the command callback
 * FUN_002049f0: flags in its first byte, the rings' entry count at +0x4, the
 * object it records held counted at +0x8, a ring of points at +0x20 and one
 * of rotations at +0x28 (allocated with new[]), the filled count at +0x30
 * and the next index at +0x34. Command 0 adds the held object's place,
 * command 1 draws the trace, command 2 frees both rings, runs this
 * destructor and deletes the record. */
struct Record00204260 /* derived name */
{
    /* made in line at two sites (0x2052db to 0x205361 and 0x63732a to
     * 0x637384): the object held, the rings empty, the colours and their
     * scales behind them (0x205318 ahead of 0x20532b, 0x63735d ahead of
     * 0x63736a), then the ring of points and, when one of the three low flags
     * asks for it, the ring of rotations (0x205355) */
    Record00204260(u32 flags, u32 capacity, Object016b9108 *object, u32 colour, u32 secondColour)
        : flags(flags), capacity(capacity), held8(object), points(0), rotations(0), filled(0),
          next(0)
    {
        this->colour = colour;
        scale = 1.0f;
        this->secondColour = secondColour;
        secondScale = 1.0f;
        points = new Float4A[capacity];
        if (flags & 7)
            rotations = new Float4A[capacity];
    }

    ~Record00204260();

    /* both rings freed and forgotten (0x204a51, inlined in command 2) */
    void clear() /* derived name */
    {
        if (points) {
            delete[] points;
            points = 0;
        }
        if (rotations) {
            delete[] rotations;
            rotations = 0;
        }
    }

    /* a place put after the last one, over the oldest when the rings are
     * full; the rotation is kept only when one of the three low flags asks
     * for it (in line in command 0, 0x204ab3 to 0x204b00, and in
     * FUN_0063a7c0, 0x63a98f to 0x63aa03) */
    void add(const Float4A &point, const Float4A &rotation) /* derived name */
    {
        points[next] = point;
        if (flags & 7)
            rotations[next] = rotation;
        if (filled < capacity)
            ++filled;
        next = (next + 1) % capacity;
    }

    /* the same with no rotation. In the debug geometry's file
     * (func_00205d80.cpp: its VECTOR_W, 0x57c9c70, read at 0x63a99d); the
     * link inlines it */
    void add(const Float4A &point); /* derived name */

    u32 flags;                         /* +0x0 */
    u32 capacity;                      /* +0x4 */
    Ref00503fb0<Object016b9108> held8; /* +0x8 */
    /* two colours, which the script function "DbgGeom_Command" takes in
     * hexadecimal and hands back (0x20502b, 0x205052), each with a float of
     * its own, 1 at both sites that make a record; that the float is a scale
     * is INFERRED */
    u32 colour;         /* +0x10 */
    float scale;        /* +0x14 */
    u32 secondColour;   /* +0x18 */
    float secondScale;  /* +0x1c */
    Float4A *points;    /* +0x20 */
    Float4A *rotations; /* +0x28 */
    u32 filled;         /* +0x30 */
    u32 next;           /* +0x34 */
};

#endif
