/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ca768.h"

/* derived names: six makers of fading states, one per word of the model at
 * +0x1f4, +0x1f8, +0x200, +0x204, +0x21c and +0x220 (FUN_00fbaaf0 to
 * FUN_00fbb270, 381 bytes each; no direct caller). Each makes a state of its
 * own class (0x270 bytes over Object016ca568 for the first four, 0x250 over
 * Object016ca768 for the last two), named by a string of its own and keeping
 * its word's address, stores the int handed in after the base's fields and
 * appends the state to the owner's array at +0x28. Two vtables are stored at
 * each state (config/vtables.derived.base.txt): the first is of a class that
 * defines slot 8 and leaves slot 4 pure, the second of the class over it that
 * defines slot 4 and holds the int. The slots themselves are the units
 * leaf_013e3430.cpp to leaf_013e3920.cpp. The makers are equal in a module
 * that holds the constructors (func_00fba4b0.cpp: the name's index is kept in
 * ebx across the constructor call, which reads it only); alone, the name is
 * read again after the call. */
extern const char D_15c9948[19];
extern const char D_15c9935[19];
extern const char D_15c9925[16];
extern const char D_15c9915[16];
extern const char D_15c9904[17];
extern const char D_15c98f3[17];

class Object016d4840 : public Object016ca568 /* derived name */
{
  public:
    Object016d4840(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016ca568(model, owner, name, unknown50)
    {
    }

    virtual void slot8(void *target, int second); /* derived name */
};

class Object016d4898 : public Object016d4840 /* derived name */
{
  public:
    Object016d4898(int value, FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d4840(model, owner, Name(D_15c9948), &model->unknown1f4[0]), value(value)
    {
    }

    virtual void slot4(); /* derived name */

    int value; /* the int the maker was handed */
};

void FUN_00fbaaf0(FadeOwner013d2490 *owner, const int &value) /* derived name */
{
    owner->made28.push(new Object016d4898(value, owner->model, owner));
}

class Object016d4790 : public Object016ca568 /* derived name */
{
  public:
    Object016d4790(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016ca568(model, owner, name, unknown50)
    {
    }

    virtual void slot8(void *target, int second); /* derived name */
};

class Object016d47e8 : public Object016d4790 /* derived name */
{
  public:
    Object016d47e8(int value, FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d4790(model, owner, Name(D_15c9935), &model->unknown1f4[1]), value(value)
    {
    }

    virtual void slot4(); /* derived name */

    int value; /* the int the maker was handed */
};

void FUN_00fbac70(FadeOwner013d2490 *owner, const int &value) /* derived name */
{
    owner->made28.push(new Object016d47e8(value, owner->model, owner));
}

class Object016d46e0 : public Object016ca568 /* derived name */
{
  public:
    Object016d46e0(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016ca568(model, owner, name, unknown50)
    {
    }

    virtual void slot8(void *target, int second); /* derived name */
};

class Object016d4738 : public Object016d46e0 /* derived name */
{
  public:
    Object016d4738(int value, FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d46e0(model, owner, Name(D_15c9925), &model->unknown200[0]), value(value)
    {
    }

    virtual void slot4(); /* derived name */

    int value; /* the int the maker was handed */
};

void FUN_00fbadf0(FadeOwner013d2490 *owner, const int &value) /* derived name */
{
    owner->made28.push(new Object016d4738(value, owner->model, owner));
}

class Object016d4630 : public Object016ca568 /* derived name */
{
  public:
    Object016d4630(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016ca568(model, owner, name, unknown50)
    {
    }

    virtual void slot8(void *target, int second); /* derived name */
};

class Object016d4688 : public Object016d4630 /* derived name */
{
  public:
    Object016d4688(int value, FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d4630(model, owner, Name(D_15c9915), &model->unknown200[1]), value(value)
    {
    }

    virtual void slot4(); /* derived name */

    int value; /* the int the maker was handed */
};

void FUN_00fbaf70(FadeOwner013d2490 *owner, const int &value) /* derived name */
{
    owner->made28.push(new Object016d4688(value, owner->model, owner));
}

class Object016d4580 : public Object016ca768 /* derived name */
{
  public:
    Object016d4580(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016ca768(model, owner, name, unknown50)
    {
    }

    virtual void slot8(void *target, int second); /* derived name */
};

class Object016d45d8 : public Object016d4580 /* derived name */
{
  public:
    Object016d45d8(int value, FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d4580(model, owner, Name(D_15c9904), &model->unknown21c[0]), value(value)
    {
    }

    virtual void slot4(); /* derived name */

    int value; /* the int the maker was handed */
};

void FUN_00fbb0f0(FadeOwner013d2490 *owner, const int &value) /* derived name */
{
    owner->made28.push(new Object016d45d8(value, owner->model, owner));
}

class Object016d44d0 : public Object016ca768 /* derived name */
{
  public:
    Object016d44d0(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016ca768(model, owner, name, unknown50)
    {
    }

    virtual void slot8(void *target, int second); /* derived name */
};

class Object016d4528 : public Object016d44d0 /* derived name */
{
  public:
    Object016d4528(int value, FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d44d0(model, owner, Name(D_15c98f3), &model->unknown21c[1]), value(value)
    {
    }

    virtual void slot4(); /* derived name */

    int value; /* the int the maker was handed */
};

void FUN_00fbb270(FadeOwner013d2490 *owner, const int &value) /* derived name */
{
    owner->made28.push(new Object016d4528(value, owner->model, owner));
}
