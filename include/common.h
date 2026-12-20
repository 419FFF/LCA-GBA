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
