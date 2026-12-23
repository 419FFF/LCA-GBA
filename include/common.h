/* context.h for ANIMANIACS:: shared by every function. Agents grow it with edit_context:
 * add a prototype or struct the moment you work one out, so the next function benefits. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

extern void sub_0801783C(u32);
extern void sub_0800CB00(void *);

extern s32 D_030001C0;

extern s32 sub_0801ECB0(s32);


typedef struct {
    u32 unk0;        // Offset 0x00 (used by ldr r0, [r2, #0x00] in m2c)
    s8 unk1b;        // Offset 0x1B (Used for comparison: ldrb r0, [r2, #0x1B])
    u32 unkC;        // Offset 0x0C (Used for comparison: ldr r0, [r2, #0x0C])
    s32 unk12c;      // Used in m2c logic
    s32 unk164;      // Used for final write target offset calculation
} PtrStruct;

typedef struct {
    s32 unk4;
    s32 unk8;
    s32 unk10;
} AnimaniacData;

typedef struct {
    u8 unk138;      // Offset 0x138 (used for bitwise OR operations)
    s32 unk20;      // Offset 0x20
    s32 unk24;      // Offset 0x24
} GenericObjectStruct;

typedef struct {
    u32 unk0;        // Offset 0x00
    u32 unk1a;       // Offset 0x1A (used in comparison)
    u32 unk_other[4]; // Placeholder for other potential members if needed, assuming u32 alignment.
} ObjectPtrStruct;

const u32 D_03004080[] = {0x03004080};
const u32 D_03FF03FF[] = {0x03FF03FF};

/* Module music player (XM-style effects). */
#define MUSIC_VOLUME_MAX 64
#define MUSIC_PAN_MAX 64          // pan runs -64 (left) .. 64 (right)
#define MUSIC_CHANNEL_MIX_DIRTY 0x10  // volume/pan changed

struct MusicChannel {
    u32 flags;
    u8 unk4[0x34];
    s32 volume;    // 0x38
    s32 pan;       // 0x3C
};

struct MusicNote {
    u8 unk0[8];
    s32 volumeColumn;  // XM volume column byte, 0 = none
};

/* newlib malloc (mallocr.c). */
#define MALLOC_PAGE_SIZE 4096
#define MALLOC_MIN_CHUNK_SIZE 16
#define MALLOC_PREV_INUSE 1
#define MALLOC_SIZE_FLAGS 3

struct MallocChunk {
    s32 prevSize;
    s32 size;
};

struct MallocArena {
    s32 unk0[2];
    struct MallocChunk *top;
};

/* Software sound mixer state (gSoundMixer). */
struct SoundMixer {
    u32 running;
    s32 sampleRate;
    u32 unk8;
    u32 mixBuffer;
    u32 bufferSize;    // 0x10
    s32 stereo;        // 0x14
    u32 unk18;
    s8 *clipTable;     // 0x1C: maps a summed sample to the 8-bit output, 256 entries per channel
    u8 unk20[8];
    u32 sfxChannels;   // 0x28
    u32 numChannels;   // 0x2C: music channels, first in gMixerChannels
};

#define MIXER_CHANNEL_FREE 1

struct MixerChannel {
    u32 status;
    u8 unk4[0x78];
};

/* Module music player state (gMusicPlayer). */
struct MusicPlayer {
    u32 flags;
    u8 unk4[0x1C];
    u32 sampleCounter; // 0x20
    u8 unk24[0x14];
    u32 unk38;         // on stop, its high half moves to unk3C
    u32 unk3C;
    u8 unk40[8];
    u32 patterns;      // 0x48: allocated table of pattern addresses
};

/* A moving game object (player, enemies...). Positions are whole units on x/y/z, y is up. */
struct GameObject {
    u8 unk0[0x20];
    s32 x, y, z;           // 0x20
    s32 velX, velY, velZ;  // 0x2C
    u8 unk38[0x2C];
    u32 flags;             // 0x64
    u8 unk68[0xC];
    s32 speed;             // 0x74: 8.8 scale applied to a heading vector
    u8 unk78[0x96];
    u16 pulsePhase;        // 0x10E: gSineTable index of the scale pulse
    u16 angle;             // 0x110
    u16 scale;             // 0x112: 8.8, 0x100 = normal size
    u16 spinSpeed;         // 0x114
    s16 pulseSpeed;        // 0x116: pulsePhase step per update
    u8 unk118[0x26];
    s8 direction;          // 0x13E: one of four facing quadrants
};

#define SINE_MASK 0xFF       // gSineTable: 256 steps per turn, amplitude 0x100
#define SCALE_NORMAL 0x100
extern s16 gSineTable[];

#define ANGLE_QUARTER 0x4000  // BIOS ArcTan2 angle units, 0x10000 = full turn

/* Game object pool: gObjectPool holds MAX_OBJECTS slots of OBJECT_SIZE bytes, handed out from the gFreeObjects stack. */
#define MAX_OBJECTS 512
#define OBJECT_SIZE 0x140
