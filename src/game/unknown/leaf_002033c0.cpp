/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record002033c0.h"

/* half the count and one more, at most 4 MiB of records a step */
void RecordList002033c0::grow(unsigned size)
{
    unsigned step = size / 2 + 1;
    step = step < unsigned(0x400000 / sizeof(Record002033c0))
               ? step
               : unsigned(0x400000 / sizeof(Record002033c0));
    unsigned target = size + step;
    target = target < 0x1fffffffu ? target : 0x1fffffffu;
    capacity = target;
    const unsigned bytes = target * sizeof(Record002033c0);
    Owner05943280 *first = heapAt(allocator);
    data =
        static_cast<Record002033c0 *>(reallocateBlock(data, bytes, alignof(Record002033c0), first));
}

/* FUN_002033c0: the append (the count raised, the block grown when it is
 * full, then the record's copy) */
void RecordList002033c0::push(const Record002033c0 &record)
{
    unsigned index = count++;
    if (count > capacity)
        grow(count);
    new (&data[index]) Record002033c0(record);
}

/* a field whose value is one of a table's named values, and a field with no
 * table (tlg_game_record002033c0.h). INFERRED that they stand here, with the
 * append: FUN_001bd010's five registrations of three fields read the names'
 * indices again after the count's raise in the first two fields and not in
 * the third (0x1bfe9c, 0x1bffca; 0x1c00a0 on), as a body that arrives at the
 * link gives them */
void Record002033c0::setNamed(int kind, int flags, const void *named, const Name &field, int offset,
                              int word8)
{
    this->kind = kind;
    this->flags = flags;
    unknown8 = word8;
    index = -1;
    this->offset = offset;
    name14 = field;
    className = Name();
    enumeration = static_cast<Enumeration00e78f90 *>(const_cast<void *>(named));
}

void Record002033c0::set(int kind, int flags, const Name &field, const Name &type, int offset,
                         int word8)
{
    this->kind = kind;
    this->flags = flags;
    unknown8 = word8;
    index = -1;
    this->offset = offset;
    name14 = field;
    className = type;
    enumeration = 0;
}
