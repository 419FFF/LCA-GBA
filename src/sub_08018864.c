#include "common.h"

struct SongCell { u32 field[5]; };  /* one channel's data in a row; 0 = nothing */
struct SongPlayer { u32 f0; u32 numChannels; u8 p1[0x28]; u32 row; s32 delay; u8 p2[8]; u8 *data; u8 p3[8]; u32 *rows; u32 valuesOffset; struct SongCell cells[1]; };
struct Mixer { u8 p[0x2C]; u32 numVoices; };
struct Voice { u8 x[0x7C]; };
extern struct SongPlayer D_03005BC4;
extern struct Mixer D_030047DC;
extern struct Voice D_0300530C[];
void sub_08018C7C(s32);                                 /* jump to a position in the song */
void sub_08018CAC(struct Voice *, struct SongCell *);
void sub_08018D58(struct Voice *, struct SongCell *);
void sub_08018DBC(struct Voice *, struct SongCell *);
void sub_08018E70(struct Voice *, struct SongCell *);
void sub_08019178(struct Voice *);                      /* per-tick voice update */
void sub_08019350(const void *, void *, u32);           /* CpuSet */
static inline u32 Test(u32 m, u32 s) { return m & s; }
/* FAKEMATCH: zero is always 0; it keeps the copy of mask ahead of the load */
#define READ_FIELD(k) \
    { \
        u32 bit; \
        u32 zero = mask << 16; \
        zero = (u16)zero; \
        bit = mask; \
        mask += zero; \
        flags = *flagPtr; \
        cell->field[k] = Test(bit, flags) ? *value++ : 0; \
    } \
    if (mask > 1) mask >>= 1; else { mask = 0x80; flagPtr++; }
/* Song playback tick: unpacks the next row (a bit per present field, then the values) and updates the voices. */
void sub_08018864(void)
{
    u32 mask;
    u8 *value, *flagPtr;
    u32 i;
    u8 flags;
    struct Voice *voice;
    struct SongCell *cell;
    if (D_03005BC4.delay != 0) { D_03005BC4.delay--; return; }
    if (D_03005BC4.row >= D_03005BC4.rows[0]) sub_08018C7C(0);
    mask = D_03005BC4.rows[D_03005BC4.row++ + 1];  /* offset of the row, 0 if empty */
    if (mask != 0) {
        value = D_03005BC4.data + (mask + D_03005BC4.valuesOffset);
        flagPtr = D_03005BC4.data + mask;
        mask = 0x80;
        for (i = 0, voice = D_0300530C, cell = D_03005BC4.cells; i < D_03005BC4.numChannels; i++, cell++, voice++) {
            READ_FIELD(0) READ_FIELD(1) READ_FIELD(2) READ_FIELD(3) READ_FIELD(4)
            if (i < D_030047DC.numVoices) {
                sub_08018CAC(voice, cell);
                sub_08018D58(voice, cell);
                sub_08018DBC(voice, cell);
                sub_08018E70(voice, cell);
                sub_08019178(voice);
            }
        }
    } else {
        vu32 zeroFill = 0;
        sub_08019350((void *)&zeroFill, D_03005BC4.cells, ((D_03005BC4.numChannels * 5) & 0x1FFFFF) | 0x01000000);
        for (voice = D_0300530C; voice < &D_0300530C[D_030047DC.numVoices]; voice++)
            sub_08019178(voice);
    }
}
