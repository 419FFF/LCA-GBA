#include "common.h"

extern u32 D_03005EBC;  /* heap: next free address */
extern u32 D_03000A30;  /* heap: bytes allocated */
extern u32 D_03000A18, D_030001C8, D_030001C4, D_030032C0, D_03003D44, D_03003D48, D_03003D4C, D_03003D50;
extern u32 D_030032C4, D_030032C8, D_030032CC, D_03003D54, D_03003D58, D_03003D40;
typedef struct { u8 pad[4]; u16 a; u16 b; } Ent;
extern Ent D_03000A34[];
extern void sub_08000954(void);
extern void sub_08002B34(void);
extern void sub_08017E20();
extern void sub_08017EFC();
extern void sub_08018098();
extern void sub_08018274();
extern void sub_0801AE94(void *, s32, u32);
extern void sub_08000E30(void);
extern void sub_08000E70(void);
extern u8 D_02040000[];  /* end of EWRAM: the heap limit */
#define REG_WAITCNT (*(vu16 *)0x04000204)
typedef struct { u32 w[13]; } A;
typedef struct { u8 p[0x17]; u8 idx; u8 q[0x6C]; A a[4]; } O;
static inline u32 CheckHeapLimit(u32 block, u32 end, u32 limit)
{
  if (end >= limit)
    return 0;
  return block;
}
static inline void HeapReserve(u32 *dest, u32 block, u32 end, u32 usedBase, u32 total, u32 *heapPtr, u32 *heapUsed, u32 limit)
{
  *heapPtr = end;
  *heapUsed = usedBase + total;
  *dest = CheckHeapLimit(block, end, limit);
}
static inline void Clear(void *p, u32 size) { sub_0801AE94(p, 0, size); }
/* FAKEMATCH: z is always 0; keeps the copies of the three addresses apart */
#define KEEP(v, s, n) z = (s) >> (n); z >>= 32 - (n); v += z
#define ALLOC(dst, block, end, total, c, u, l) \
  end = base + (total); \
  HeapReserve(&dst, block, end, usedBase, total, (u32 *)c, (u32 *)u, l)
/* Game boot setup: allocates the EWRAM buffers, starts up the subsystems and clears the entry table. */
void sub_080009DC(void)
{
  O *o;
  u16 i;
  u32 base, usedBase, z;
  u32 ptr0, used0, limit0;
  u32 ptr1, used1, limit1;
  u32 ptr2, used2, limit2;
  u32 end1, end2, end3, end4, end5, end6, end7, end8, end9, end10, end11, end12, end13, end14;
  REG_WAITCNT = 0x4014;
  {
    u32 *dest = &D_03000A18;
    u32 size = 0x1C4;
    u32 block;
    ptr0 = (u32)&D_03005EBC;
    base = *(u32 *)ptr0;
    end1 = base + size;
    *(u32 *)ptr0 = end1;
    used0 = (u32)&D_03000A30;
    usedBase = *(u32 *)used0;
    *(u32 *)used0 = usedBase + size;
    limit0 = (u32)D_02040000;
    block = base;
    ptr1 = ptr0;
    used1 = used0;
    limit1 = limit0;
    KEEP(ptr0, end1, 16);
    KEEP(used0, end1, 17);
    KEEP(limit0, end1, 18);
    if (end1 >= limit1)
      block = 0;
    *dest = block;
  }
  ALLOC(D_030001C8, end1, end2, 0x3C4, ptr1, used1, limit1);
  ALLOC(D_030001C4, end2, end3, 0x5C4, ptr1, used1, limit1);
  ALLOC(D_030032C0, end3, end4, 0x285C4, ptr1, used1, limit1);
  ALLOC(D_03003D44, end4, end5, 0x28DC4, ptr1, used1, limit1);
  ALLOC(D_03003D48, end5, end6, 0x295C4, ptr1, used1, limit1);
  ALLOC(D_03003D4C, end6, end7, 0x297C4, ptr1, used1, limit1);
  ALLOC(D_03003D50, end7, end8, 0x299C4, ptr1, used1, limit1);
  {
    u32 *dest = &D_030032C4;
    end9 = base + 0x29DC4;
    HeapReserve(dest, end8, end9, usedBase, 0x29DC4, (u32 *)ptr1, (u32 *)used1, limit1);
  }
  {
    u32 *dest = &D_030032C8;
    ptr2 = ptr0;
    end10 = base + 0x29FC4;
    KEEP(ptr0, end10, 16);
    *(u32 *)ptr2 = end10;
    used2 = used0; KEEP(used0, end10, 17);
    *(u32 *)used2 = usedBase + 0x29FC4;
    limit2 = limit0; KEEP(limit0, end10, 18);
    *dest = CheckHeapLimit(end9, end10, limit2);
  }
  ALLOC(D_030032CC, end10, end11, 0x2A1C4, ptr2, used2, limit2);
  ALLOC(D_03003D54, end11, end12, 0x2C1C4, ptr2, used2, limit2);
  ALLOC(D_03003D58, end12, end13, 0x2E1C4, ptr2, used2, limit2);
  {
    u32 *dest = &D_03003D40;
    end14 = base + 0x3E5C4;
    HeapReserve(dest, end13, end14, usedBase, 0x3E5C4, (u32 *)ptr0, (u32 *)used0, limit0);
  }
  sub_08017E20(sub_08000E30, sub_08000E70);
  sub_08017EFC(0, 0x3442, 0x20);
  sub_08018098(0x083874E8);
  sub_08018274(3, 0x083CDD88);
  sub_08000954();
  Clear(D_03000A34, 0x2854);
  for (i = 0; i <= 9; i++)
  {
    D_03000A34[i].b |= 0xFFFF;
    D_03000A34[i].a |= 0xFFFF;
  }
  o = (O *)D_03000A18;
  *(u32 *)((u8 *)o + 0x164) = o->a[o->idx].w[0];
  sub_08002B34();
}
