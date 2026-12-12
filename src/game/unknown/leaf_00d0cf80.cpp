/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"

extern "C" {
/* the C library's (NIDs verified as "strtol" and "strpbrk") */
long strtol(const char *s, char **endptr, int base);
char *strpbrk(const char *s, const char *set);
}

/* derived names: an entry of a source's table, 12 bytes, its name first:
 * the value's type (the switch of FUN_00d0d150, 0 to 13), its element
 * count, the bytes from one element to the next and its offset in the
 * object (0xd0d20a to 0xd0d215, 0xd0d7c3) */
struct Entry00d0cf80 {          /* derived name */
    Name name;                  /* +0x0 */
    u8 type; /* +0x4 */         /* derived name */
    u8 elements; /* +0x5 */     /* derived name */
    u16 stride; /* +0x6 */      /* derived name */
    unsigned offset; /* +0x8 */ /* derived name */
};

/* derived names: the object whose entries a map indexes: the table from
 * slot 9, the count at +0x10 */
class Source00d0cf80 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual const Entry00d0cf80 *entries(); /* slot 9 */

    u8 unknown8[0x4];
    unsigned size; /* +0xc: the object's bytes (0xd0d821) */ /* derived name */
    unsigned count;                                          /* +0x10 */
};

/* derived name: an entry's index, -1 for none */
struct Index00d0cf80 { /* derived name */

    Index00d0cf80() : value(-1) {}

    int value;
};

/* derived names: a map of a source's entries (called by FUN_00c6c310 and
 * FUN_00c6ee20): an index per entry, -1 until a list of "name:...;" items
 * gives the i-th the entry whose name the item's begins with */
class Map00d0cf80 /* derived name */
{
  public:
    Map00d0cf80(const char *names, Source00d0cf80 *source);
    void read(void *object, const char *values) const; /* derived name */

  private:
    Source00d0cf80 *source;               /* +0x0 */
    Array01343a80<Index00d0cf80> indices; /* +0x8 */
};

/* FUN_00d0cf80 */
Map00d0cf80::Map00d0cf80(const char *names, Source00d0cf80 *source) : source(source)
{
    const unsigned count = source->count;
    indices.resize(count);
    if (count && names && *names) {
        const Entry00d0cf80 *entries = source->entries();
        unsigned i = 0;
        do {
            if (i >= count)
                break;
            const char *next = strchr(names, ';');
            if (!next)
                break;
            const char *colon = strchr(names, ':');
            if (!colon)
                break;
            const char *name = names;
            const unsigned length = colon - name;
            names = next + 1;
            for (unsigned j = 0; j < count; ++j) {
                if (!strncmp(name, entries[j].name.string(), length)) {
                    indices.at(i).value = j;
                    break;
                }
            }
            ++i;
        } while (*names);
    }
}

/* derived names: up to `count` floats separated by single spaces, read
 * from the values onward (the cases 9 to 12 of FUN_00d0d150, the end
 * cleared before each, 0xd0d339) */
static void readFloats(float *v, int count, const char *&values) /* derived name */
{
    char *end = 0;
    for (int i = 0; i < count; ++i) {
        v[i] = strtod(values, &end);
        if (*end != ' ')
            break;
        values = end + 1;
    }
}

/* derived names: a colour's bytes in the order b, g, r, a, then a float
 * (case 13 of FUN_00d0d150: the bytes stored at +2, +1, +0, +3 from the
 * text's r, g, b, a) */
struct Colour00d0d150 {         /* derived name */
    u8 b, g, r, a;              /* derived names */
    float intensity; /* +0x4 */ /* derived name */
};

// NONMATCHING: 25/454 (1482 B of 1788): the data model and the cases
// equal the base's; the base keeps the element counter in a 64-bit slot
// (0xd0d1ad, 0xd0d7bb), `this` in rbx through the switch, and cases 11
// and 12 (identical code) unmerged, where this build merges them and the
// float cases' last space tests (round 1782C)
/* FUN_00d0d150: the object's fields from a list of values, "," between the
 * elements of one entry and ";" after each entry, the i-th entry of the
 * list read into the source entry the i-th index names (none: skipped);
 * an empty list clears the object */
void Map00d0cf80::read(void *object, const char *values) const
{
    const unsigned count = source->count;
    if (!count)
        return;
    if (!values || !*values) {
        memset(object, 0, source->size);
        return;
    }
    const Entry00d0cf80 *entries = source->entries();
    unsigned element = 0;
    unsigned i = 0;
    do {
        if (i >= count)
            break;
        const char *next = strpbrk(values, ",;");
        if (!next)
            break;
        const char separator = *next++;
        const int index = indices.at(i).value;
        if (index >= 0) {
            const Entry00d0cf80 &entry = entries[index];
            char *field = static_cast<char *>(object) + entry.offset + entry.stride * element;
            switch (entry.type) {
            case 0:
            case 1:
                *field = strtol(values, 0, 10);
                break;
            case 2:
            case 3:
                *reinterpret_cast<short *>(field) = strtol(values, 0, 10);
                break;
            case 4:
                *reinterpret_cast<unsigned *>(field) = _Stoul(values, 0, 10);
                break;
            case 5:
                *reinterpret_cast<int *>(field) = strtol(values, 0, 10);
                break;
            case 6:
                *reinterpret_cast<unsigned long *>(field) = _Stoul(values, 0, 10);
                break;
            case 7:
                *reinterpret_cast<long *>(field) = strtol(values, 0, 10);
                break;
            case 8:
                *reinterpret_cast<float *>(field) = atof(values);
                break;
            case 9:
                readFloats(reinterpret_cast<float *>(field), 2, values);
                break;
            case 10:
                readFloats(reinterpret_cast<float *>(field), 3, values);
                break;
            case 11:
                readFloats(reinterpret_cast<float *>(field), 4, values);
                break;
            case 12:
                readFloats(reinterpret_cast<float *>(field), 4, values);
                break;
            case 13: {
                Colour00d0d150 *colour = reinterpret_cast<Colour00d0d150 *>(field);
                u8 rgba[4] = {colour->r, colour->g, colour->b, colour->a};
                char *end;
                for (int j = 0; j < 4; ++j) {
                    rgba[j] = strtol(values, &end, 10);
                    if (*end != ' ')
                        break;
                    values = end + 1;
                }
                colour->r = rgba[0];
                colour->g = rgba[1];
                colour->b = rgba[2];
                colour->a = rgba[3];
                if (*end == ' ')
                    colour->intensity = atof(values);
                break;
            }
            }
            if (separator == ',') {
                if (++element < entry.elements) {
                    values = next;
                    continue;
                }
                next = strchr(values, ';');
                if (!next)
                    break;
                ++next;
            }
        } else if (separator == ',') {
            next = strchr(values, ';');
            if (!next)
                break;
            ++next;
        }
        ++i;
        element = 0;
        values = next;
    } while (*values);
}
