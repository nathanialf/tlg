/* src/include/tlg_game_requests0139b6b0.h: the requests to add an object to
 * a locked list or to remove one (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_REQUESTS0139B6B0_H
#define TLG_GAME_REQUESTS0139B6B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object0139b6b0.h"

/* derived name: the typed layer over the locked array of requests, as
 * RefArray0134f620 (tlg_game_array01343a80.h) is over the locked array of
 * references: the executable holds one destructor for all of them (0x139b6b0)
 * and ten copies of the append, equal byte for byte, each called by the two
 * functions that add to one list and remove from it (0xb470a0, 0xb464b0,
 * 0xb46bc0, 0xb45c10, 0xb49b60, 0xa027a0, 0xa00900, 0xa009d0, 0x8e3780,
 * 0xb49680). FUN_00a092d0 holds the emptying of each list's in line. */
template <class T> class Requests0139b6b0 : public Array01343a80<Entry0139b6b0> /* derived name */
{
  public:
    void clearOwned(); /* derived name */
};

template <class T> void Requests0139b6b0<T>::clearOwned()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Entry0139b6b0();
    count = 0;
    if (capacity != 0) {
        capacity = 0;
        data = static_cast<Entry0139b6b0 *>(
            reallocateOwnedBlock(data, 0, alignof(Entry0139b6b0), D_5943280[allocator].get()));
    }
}

#endif
