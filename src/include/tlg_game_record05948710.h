/* src/include/tlg_game_record05948710.h: the constants of what a frame draws,
 * kept from frame to frame (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_RECORD05948710_H
#define TLG_GAME_RECORD05948710_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_constantbuffer.h"
#include "tlg_game_jsdesc.h"

/* derived name: the renderer (the object at 0x5835fb0), its device at +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *device; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: 0x130 bytes of constants, cleared, and the device's buffer
 * made for them (its description's 16 bytes at 0x1543af0: 0x130, default
 * usage, a constant buffer): 0x140 bytes from operator new. The constructor
 * is in line at every place that makes one: 0xc3606c, 0xd2e950 and 0xd2f570 */
class alignas(16) Record05948710 : public ConstantBuffer00901550<0x130> /* derived name */
{
  public:
    Record05948710()
    {
        JsDevice *device = D_5835fb0->device;
        JsBufferDesc desc;
        desc.ByteWidth = sizeof(data);
        desc.Usage = JS_USAGE_DEFAULT;
        desc.BindFlags = 4; /* D3D11_BIND_CONSTANT_BUFFER's value */
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        FUN_012ff2f0(device, &desc, 0, &buffer);
    }
};

static_assert(sizeof(Record05948710) == 0x140, "Record05948710"); /* 0xc3606c */

/* derived names: the records of one frame, which makes room for a count
 * before that many are made and appended: the block reallocated to the count
 * exactly when its capacity is smaller, through the owner its header names
 * (0xc35ff0: `cmp dword [r15+0xc], 0x2000; jae`, then `movzx eax, byte
 * [rsi-0x10]; mov edi, 0; cmp eax, 0xa`; the same before 0x100 more at
 * 0xd2e8c5 and 0xd2f487), as tlg_game_owner002d9ae0.h's array has it */
class Records05948710 : public Array01343a80<Record05948710 *> /* derived name */
{
  public:
    void makeRoom(unsigned size) /* derived name */
    {
        if (capacity < size) {
            capacity = size;
            const unsigned bytes = size * sizeof(Record05948710 *);
            Owner05943280 *first = D_5943280[allocator].get();
            data = static_cast<Record05948710 **>(
                reallocateOwnedBlock(data, bytes, alignof(Record05948710 *), first));
        }
    }
};

/* the records of three frames, used in turn: FUN_00c32940 makes 0x2000 for
 * each, FUN_00d2d0e0 and FUN_00d2f2f0 take the next of the frame's (its count
 * at +0x31ea4 of the frame object) and make 0x100 more when there is none,
 * FUN_00c36a80 deletes them */
extern Records05948710 D_5948710[3];

/* which of the three the frame uses: raised by one modulo 3 once a frame
 * (0xc5167c) */
extern int D_5948758;

#endif
