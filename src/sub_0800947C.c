#include "common.h"

typedef struct { s32 x; s32 y; s32 z; } Vec3;
typedef struct { Vec3 min; Vec3 max; } Box;
typedef struct { u8 pad[0x10]; Box box; } Hitbox;
typedef struct Obj Obj;
struct Obj
{
  u8 pad0[0x14];
  Vec3 vel;
  Vec3 pos;
  s32 unk2C;
  s32 unk30;
  s32 unk34;
  u8 pad38[0x0C];
  s32 unk44;
  s32 unk48;
  s32 unk4C;
  u8 pad50[4];
  u32 unk54;
  u8 pad58[8];
  s32 floorY;
  u32 flags;
  u8 pad68[0x20];
  s32 unk88;
  u8 pad8C[4];
  Obj *unk90;
  u8 pad94[0x0C];
  Obj *unkA0;
  Obj *unkA4;
  Obj *unkA8;
  Obj *next;
  u8 padB0[8];
  Obj *unkB8;
  Hitbox *hitbox;
  u8 padC0[0x58];
  u16 unk118;
  u16 unk11A;
  u8 pad11C[7];
  u8 unk123;
  u8 unk124;
  u8 unk125;
  s8 unk126;
  u8 pad127[8];
  u8 unk12F;
  u8 pad130;
  u8 unk131;
  u8 pad132[7];
  u8 unk139;
  u8 pad13A;
  u8 unk13B;
};
typedef struct
{
  u8 pad0[4];
  u32 flags;
  u8 pad8[0x12];
  u8 unk1A;
  u8 pad1B[0x116];
  u8 unk131;
} GameState;
typedef struct { s32 unk0; s32 width; } MapInfo;
extern GameState *D_03000A18;
extern u32 D_030009D8;
extern Obj *D_030032BC;
extern MapInfo *D_03003D3C;
extern u8 *D_03003D40;
extern int abs(int);
extern void sub_080048BC(Obj *, Vec3 *);
extern void sub_0801835C(s32, s32, s32);
extern f64 sub_0801A2A8(s32);
extern f64 sub_08019B1C(f64, f64);
extern s32 sub_0801A1C4(f64, f64);
extern f64 sub_08019B84(f64, f64);
extern s32 sub_0801A324(f64);

static inline f64 U32ToF64(u32 v)
{
  f64 d = sub_0801A2A8(v);
  if ((s32)v < 0)
    d = sub_08019B1C(d, 4294967296.0);
  return d;
}

static inline s32 GetGround(s32 x, s32 z)
{
  s32 idx;
  x = ((x >> 8) + 4) >> 3;
  z = ((z >> 8) + 4) >> 3;
  idx = ((x + z) >> 1) + (x - z) * D_03003D3C->width;
  return -(D_03003D40[idx] & 0x7F) << 11;
}

static inline void Vec3_Copy(Vec3 *dst, Vec3 *src)
{
  dst->x = src->x;
  dst->y = src->y;
  dst->z = src->z;
}

static inline void ClampVel(Obj *o)
{
  if (o->vel.y > 0)
    o->vel.y = 0;
}

static inline s32 VecX(Vec3 *v) { return v->x; }
static inline s32 VecY(Vec3 *v) { return v->y; }
static inline s32 VecZ(Vec3 *v) { return v->z; }
static inline void SetShadowY(Obj *o, Vec3 *v) { o->unk88 = v->y; }

#define amin (&b[0].min)
#define amax (&b[0].max)
#define omin (&b[1].min)
#define omax (&b[1].max)

u8 sub_0800947C(Obj *obj, Vec3 *pos, Vec3 *np, Box *box)
{
  Box b[2];
  s32 result = 0;
  s32 ok;
  s32 hit = 0;
  s32 landed = 0;
  s32 h0 = 0, h1 = 0, h2 = 0, h3 = 0, h4 = 0, h5 = 0, h6 = 0, h7 = 0;
  Obj *self = obj;
  s32 extra = 0;
  Vec3 *m;

  ClampVel(self);
  Vec3_Copy(&b[0].min, &box->min);
  m = &b[0].max;
  m->x = box->max.x;
  m->y = box->max.y;
  m->z = box->max.z;
  obj->unk131 = 0;
  ok = 1;
  h0 = GetGround(amin->x + pos->x, amin->z + pos->z);
  h1 = GetGround(m->x + pos->x, m->z + pos->z);
  h2 = GetGround(m->x + pos->x, amin->z + pos->z);
  h3 = GetGround(amin->x + pos->x, m->z + pos->z);
  h4 = GetGround(amin->x + np->x, amin->z + np->z);
  h5 = GetGround(m->x + np->x, m->z + np->z);
  h6 = GetGround(m->x + np->x, amin->z + np->z);
  h7 = GetGround(amin->x + np->x, m->z + np->z);
  if (obj->flags & 0x20000000)
    extra = 0x800;
  if (!(obj->flags & 0x08000000))
  {
    if ((D_03000A18->flags & 0x20) && (obj->flags & 0x02000000))
    {
      obj->floorY = GetGround(obj->pos.x, obj->pos.z);
    }
    else
    {
      if (obj->flags & 0x20000000)
      {
        if (h4 + 0x800 < pos->y)
          result = 1;
        else if (h5 + 0x800 < pos->y)
          result = 1;
        else if (h6 + 0x800 < pos->y)
          result = 1;
        else if (h7 + 0x800 < pos->y)
          result = 1;
      }
      else if (h4 < pos->y)
        result = 1;
      else if (h5 < pos->y)
        result = 1;
      else if (h6 < pos->y)
        result = 1;
      else if (h7 < pos->y)
        result = 1;
      if (obj->flags & 0x40000000)
      {
        if (h4 > h0)
          result = 2;
        else if (h5 > h1)
          result = 2;
        else if (h6 > h2)
          result = 2;
        else if (h7 > h3)
          result = 2;
      }
      if (np->y >= h0)
        obj->floorY = h0;
      else if (np->y >= h1)
        obj->floorY = h1;
      else if (np->y >= h2)
        obj->floorY = h2;
      else if (np->y >= h3)
        obj->floorY = h3;
      else
      {
        obj->floorY = GetGround(obj->pos.x, obj->pos.z);
        ok = 0;
      }
    }
  }
  else
  {
    obj->floorY = GetGround(obj->pos.x, obj->pos.z);
    ok = 0;
  }
  obj->unk13B = 0;
  obj->unk88 = obj->floorY;
  b[0].min.x += self->vel.x;
  b[0].min.y += self->vel.y;
  b[0].min.z += self->vel.z;
  b[0].max.x += self->vel.x;
  b[0].max.y += self->vel.y;
  b[0].max.z += self->vel.z;
  if (self->unk125)
  {
    Obj *other = D_030032BC;
    if (self->unkA0)
    {
      self->unkA0->unkA4 = NULL;
      self->unkA0 = NULL;
    }
    if (self->unkA4 && (self->flags & 0x02000000))
    {
      self->unkA4->unkA0 = NULL;
      self->unkA4 = NULL;
    }
    self->unk90 = NULL;
    self->unkB8 = NULL;
    for (; other != NULL; other = other->next)
    {
      do {
      s32 pushed = 0;
      s32 d;
      Box *ob;
      Vec3 *bmin;
      Vec3 *bmax;
      if (!other->unk125)
        continue;
      if (self == other)
        continue;
      ob = &other->hitbox->box;
      bmin = &b[1].min;
      bmin->x = ob->min.x + other->pos.x;
      bmin->y = ob->min.y + other->pos.y;
      bmin->z = ob->min.z + other->pos.z;
      bmax = &b[1].max;
      bmax->x = ob->max.x + other->pos.x;
      bmax->y = ob->max.y + other->pos.y;
      bmax->z = ob->max.z + other->pos.z;
      if (b[0].min.x >= b[1].max.x)
        continue;
      if (b[1].min.x >= b[0].max.x)
        continue;
      if (b[0].min.z >= VecZ(omax))
        continue;
      if (b[1].min.z >= b[0].max.z)
        continue;
      if (b[0].min.y - 0x100 <= VecY(omax))
      {
        other->unkB8 = NULL;
        other->unk13B = 0;
        if (self->unkB8 != NULL)
        {
          if (self->unkB8->pos.y >= other->pos.y)
          {
            self->unkB8 = other;
            self->unk13B = 1;
            if (!(other->flags & 0x02000000) && !landed && !ok)
              SetShadowY(self, omax);
          }
        }
        else
        {
          self->unkB8 = other;
          self->unk13B = 1;
          if (!(other->flags & 0x02000000) && !landed && !ok)
            SetShadowY(self, omax);
        }
      }
      if (D_03000A18->unk1A == 5 && (self->flags & 0x02000000) && (other->flags & 0x02000000))
      {
        s32 dz;
        if (b[0].min.x > b[1].min.x)
          d = b[0].min.x - VecX(omax);
        else
          d = VecX(amax) - b[1].min.x;
        if (b[0].min.z > b[1].min.z)
          dz = b[0].min.z - VecZ(omax);
        else
          dz = VecZ(amax) - b[1].min.z;
        if (abs(d) < abs(dz))
          self->vel.x -= d;
        else
          self->vel.z -= dz;
        pushed = 1;
      }
      if (b[0].min.y < VecY(omax))
        continue;
      if (b[1].min.y < b[0].max.y)
        continue;
      hit = 1;
      self->unk90 = other;
      other->unk90 = self;
      if (!self->unk139 && self != other->unkA8)
      {
        self->unk124 |= other->unk125;
        if (other->unk123 & self->unk125)
          self->unk118 -= other->unk11A;
      }
      if (!other->unk139 && other != self->unkA8)
      {
        other->unk124 |= self->unk125;
        if (self->unk123 & other->unk125)
          other->unk118 -= self->unk11A;
      }
      if (self->unk139 || other->unk139)
        continue;
      if ((self->flags & 0x08000000) || (other->flags & 0x08000000))
        continue;
      d = VecY(omax);
      if (b[0].min.y <= d + self->unk30 + extra && !pushed)
      {
        if (landed)
          continue;
        if (self->vel.y > self->floorY)
          continue;
        self->vel.y -= b[0].min.y - d;
        self->floorY = self->vel.y;
        landed = 1;
        ok = 1;
        if (!(other->flags & 0x02000000))
          self->unk88 = d;
        self->unkA0 = other;
        other->unkA4 = self;
      }
      else if (b[0].max.y >= VecY(omin) + self->unk30 && !pushed)
      {
        if (self->flags & 0x02000000)
        {
          self->vel.y += abs(self->unk30) * 4;
          other->unkB8 = self;
          other->unk13B = 1;
        }
        other->unk12F = 1;
        self->unkA4 = other;
        other->unkA0 = self;
      }
      else
      {
        s32 dx, dz;
        if (VecX(amin) > VecX(omin))
          dx = VecX(amin) - VecX(omax);
        else
          dx = VecX(amax) - VecX(omin);
        if (VecZ(amin) > VecZ(omin))
          dz = VecZ(amin) - VecZ(omax);
        else
          dz = VecZ(amax) - VecZ(omin);
        if ((other->flags & 0x01000000) && (obj->flags & 0x02000000) && D_03000A18->unk131 != 2
            && sub_0801A1C4(U32ToF64(self->unk54), 7.5) >= 0 && !result)
        {
          if (abs(dx) < abs(dz))
          {
            np->z = pos->z;
            self->unk2C /= 2;
            self->unk34 = 0;
            other->vel.x += dx;
          }
          else
          {
            np->x = pos->x;
            self->unk2C = 0;
            self->unk34 /= 2;
            other->vel.z += dz;
          }
          result = sub_0800947C(other, &other->pos, &other->vel, &other->hitbox->box);
          self->unk131 = 1;
        }
        else
        {
          result = 1;
        }
        if (result)
        {
          if (abs(dx) >= abs(dz))
            self->vel.z -= dz;
          else
            self->vel.x -= dx;
        }
      }
      } while (0);
    }
  }
  if (!hit)
    obj->unk139 = 0;
  if (ok)
  {
    np->y = obj->floorY;
    if (obj->unk126)
    {
      if (--obj->unk126)
        obj->unk48 = sub_0801A324(sub_08019B84(sub_08019B84(sub_0801A2A8(-obj->unk48 - obj->unk30), 204.8), 0.00390625));
    }
    else
    {
      obj->unk48 = 0;
    }
    obj->unk30 = 0;
    if ((obj->flags & 0x02000000) && !obj->unk12F)
    {
      if (!(D_030009D8 & 1))
        sub_0801835C(0x12, 0x3F, 0);
      else
        sub_0801835C(0x13, 0x3F, 0);
    }
    obj->unk12F = 1;
  }
  else
  {
    obj->unk12F = 0;
  }
  if (result)
  {
    np->x = pos->x;
    np->z = pos->z;
    if (result != 2)
    {
      if (obj->flags & 0x02000000)
      {
        if (sub_0801A1C4(U32ToF64(++obj->unk54), 7.5) >= 0)
          obj->unk131 = 1;
      }
      else
      {
        obj->unk131 = 1;
      }
    }
    if (obj->unk126)
    {
      obj->unk44 = -(obj->unk44 >> 1);
      obj->unk4C = -(obj->unk4C >> 1);
    }
    obj->unk34 = 0;
    obj->unk2C = 0;
  }
  else if ((obj->flags & 0x02000000) && !obj->unk131)
  {
    obj->unk54 = 0;
  }
  *pos = *np;
  sub_080048BC(obj, &obj->pos);
  if (result)
    return 1;
  return 0;
}
