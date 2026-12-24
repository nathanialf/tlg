/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_type.h"

/* derived names: a walk over every property of a type's table, chain by
 * chain; the walk has moved on before the property it gave is used, as
 * Type00503fb0::Iterator's (tlg_game_type.h) */
class PropertyWalk00cb89b0 /* derived name */
{
  public:
    explicit PropertyWalk00cb89b0(const Type00503fb0 *owner) : type(owner), node(0), chain(0)
    {
        while (chain < type->properties.chainCount) {
            node = type->properties.chains[chain++];
            if (node)
                break;
        }
    }

    bool done() const
    {
        return node == 0;
    }

    const Property00e78f90 *next()
    {
        const PropertyNode00cb7e20 *current = node;
        node = current->next;
        while (!node && chain < type->properties.chainCount)
            node = type->properties.chains[chain++];
        return &current->property;
    }

  private:
    const Type00503fb0 *type;
    const PropertyNode00cb7e20 *node;
    unsigned chain;
};

/* derived name: a type's properties listed by their indices: the array made
 * as long as the type's count of properties, then each property of the
 * type's table put at its index (FUN_00cb6720, FUN_00e81fb0 and
 * FUN_00e82150 call it) */
void FUN_00cb89b0(const Type00503fb0 *type,
                  Array05943280<const Property00e78f90 *> *properties) /* derived name */
{
    const unsigned count = type->properties.count;
    properties->setSize(count);
    if (!count)
        return;
    for (PropertyWalk00cb89b0 walk(type); !walk.done();) {
        const Property00e78f90 *property = walk.next();
        properties->at(property->index) = property;
    }
}
