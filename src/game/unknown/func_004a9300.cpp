/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004a9300 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 41 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_14cb8f4[2];
extern const char D_156e5e7[22];
extern const char D_156e5fd[14];
extern const char D_156e60b[14];
extern const char D_156e619[13];
extern const char D_156e626[10];
extern const char D_156e630[18];
extern const char D_156e642[33];
extern const char D_156e663[23];
extern const char D_156e67a[9];
extern const char D_156e683[16];
extern const char D_156e693[13];
extern const char D_156e6a0[11];
extern const char D_156e6ab[16];
extern const char D_156e6bb[16];
extern const char D_156e6cb[12];
extern const char D_156e6d7[5];
extern const char D_156e6dc[15];
extern const char D_156e6eb[26];
extern const char D_156e705[26];
extern const char D_156e71f[16];
extern const char D_156e72f[24];
extern const char D_156e747[14];
extern const char D_156e755[27];
extern const char D_156e770[8];
extern const char D_156e778[20];
extern const char D_156e78c[14];
extern const char D_156e79a[20];
extern const char D_156e7ae[10];
extern const char D_156e7b8[7];
extern const char D_156e7bf[21];
extern const char D_156e7d4[24];
extern const char D_156e7ec[27];
extern const char D_156e807[16];
extern const char D_15ae084[11];
extern const char D_15b8068[8];
extern const char D_15bf4e6[2];
extern const char D_15bf4e8[2];
extern const char D_15c1082[2];
extern const char D_15c7e60[8];

Name D_57d7148;
Name D_57d71b8(D_15c7e60, false);
Name D_57d714c(D_156e5e7, false);
Name D_57d7150(D_156e5fd, false);
Name D_57d7154(D_15ae084, false);
Name D_57d7320(D_156e60b, false);
Name D_57d7324(D_156e619, false);
Name D_57d7158(D_156e626, false);
Name D_57d715c(D_156e630, false);
Name D_57d7160(D_15b8068, false);
Name D_57d7164(D_156e642, false);
Name D_57d7168(D_156e663, false);
Name D_57d716c(D_156e67a, false);
Name D_57d7170(D_156e683, false);
Name D_57d7174(D_156e693, false);
Name D_57d7178(D_156e6a0, false);
Name D_57d717c(D_156e6ab, false);
Name D_57d7180(D_156e6bb, false);
Name D_57d7184(D_156e6cb, false);
Name D_57d7190(D_156e6d7, false);
Name D_57d7194(D_156e6dc, false);
Name D_57d7198(D_156e6eb, false);
Name D_57d719c(D_156e705, false);
Name D_57d71a0(D_156e71f, false);
Name D_57d71a4(D_156e72f, false);
Name D_57d71a8(D_156e747, false);
Name D_57d71ac(D_156e755, false);
Name D_57d71d0(D_156e770, false);
Name D_57d718c(D_156e778, false);
Name D_57d71b0(D_156e78c, false);
Name D_57d7188(D_156e79a, false);
Name D_57d71b4(D_156e7ae, false);
Name D_57d71c0(D_156e7b8, false);
Name D_57d71bc(D_15bf4e6, false);
Name D_57d71c4(D_15bf4e8, false);
Name D_57d71c8(D_14cb8f4, false);
Name D_57d71cc(D_15c1082, false);
Name D_57d71d4(D_156e7bf, false);
Name D_57d71d8(D_156e7d4, false);
Name D_57d71dc(D_156e7ec, false);
Name D_57d71e0(D_156e807, false);

/* derived names: the record FUN_004a7ab0 puts back in its empty state (its
 * callers 0x4a7be0 and 0x4a8e50 are not written): two ints and five floats
 * of -1, a name released, two flags, fifteen and four bytes of flags
 * cleared, two names set to this file's empty name 0x57d7148, an int and a
 * flag cleared */
/* derived names: two ints set whole */
struct IntPair004a7ab0 { /* derived name */
    int first;
    int second;
};

struct Record004a7ab0 { /* derived name */
    u8 unknown0[0xc];
    IntPair004a7ab0 unknownc; /* +0xc */
    float unknown14;          /* +0x14 */
    float unknown18;          /* +0x18 */
    Name name1c;              /* +0x1c */
    float unknown20;          /* +0x20 */
    float unknown24;          /* +0x24 */
    float unknown28;          /* +0x28 */
    bool unknown2c;           /* +0x2c */
    bool unknown2d;           /* +0x2d */
    bool flags2e[15];         /* +0x2e */
    bool flags3d[4];          /* +0x3d */
    u8 unknown41[0x3];
    Name name44;    /* +0x44 */
    int unknown48;  /* +0x48 */
    bool unknown4c; /* +0x4c */
    u8 unknown4d[0x3];
    Name name50; /* +0x50 */
};

/* FUN_004a7ab0 */
void FUN_004a7ab0(Record004a7ab0 *self) /* derived name */
{
    const IntPair004a7ab0 none = {-1, -1};
    self->unknownc = none;
    self->unknown14 = -1.0f;
    self->unknown18 = -1.0f;
    self->name1c.release();
    self->unknown20 = -1.0f;
    self->unknown2c = false;
    self->unknown2d = false;
    self->unknown24 = -1.0f;
    self->unknown28 = -1.0f;
    for (int i = 0; i < 15; ++i)
        self->flags2e[i] = false;
    self->name44 = D_57d7148;
    self->unknown48 = 0;
    self->unknown4c = false;
    for (int i = 0; i < 4; ++i)
        self->flags3d[i] = false;
    self->name50 = D_57d7148;
}
