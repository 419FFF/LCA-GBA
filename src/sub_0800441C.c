#include "common.h"

typedef struct { u8 pad[0x38]; s32 cameraX; s32 cameraY; u8 pad2[0x17C-0x40]; s32 assets; s32 *frameOffsets; } Game;
extern Game *D_03000A18;
extern s32 D_0801F548[];    /* camera-relative point sounds are heard from */
typedef struct {
    u8 pad[0xD0]; u8 *animData;
    u8 pad1[0x102 - 0xD4]; u16 framePos;    /* 8.8 fixed point */
    u8 pad2[0x12C - 0x104]; u8 frameCount; u8 directionCount; u8 speed; u8 pad3[3]; u8 ended; u8 pad4[4]; u8 soundPlayed; u8 pad5[4]; u8 sound; u8 pad6; s8 direction;
} AnimObject;
typedef struct { s32 x, y, z; } Vec3;
extern u16 sub_0800AC20(u32 **);             /* read u16 and advance */
extern void sub_0801835C(u8, u8, s32);       /* play sound: id, volume, channel */
#define FIELD32(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define OBJ_X(o)      FIELD32(o, 0x0C)
#define OBJ_Y(o)      FIELD32(o, 0x10)
#define OBJ_FLAGS(o)  FIELD32(o, 0x64)
#define OBJ_ATTR(o)   FIELD32(o, 0x68)
#define OBJ_PALETTES(o) FIELD32(o, 0xBC)
#define OBJ_TILES(o)  FIELD32(o, 0xCC)
#define ANIM_LOOPS 1
#define FRAME_HAS_SOUND 1
#define NO_SOUND 0xFF
#define MAX_VOLUME 0x3F

/* Advances an object's animation by one tick: loads the current frame and plays its sound, louder when near. */
void sub_0800441C(void *object)
{
    AnimObject *o = (AnimObject *)object;
    u8 *data;
    u32 oldFrame, newFrame, frameFlags;
    u32 frameIndex;
    Vec3 offset;
    data = o->animData;
    oldFrame = o->framePos >> 8;
    o->ended = 0;
    o->soundPlayed = 0;
    if (o->direction >= o->directionCount) {
        o->direction = 0;
    } else if (o->direction < 0) {
        o->direction = o->directionCount - 1;
    }
    data = data + (o->frameCount * 8 + 0x28) * o->direction;
    OBJ_PALETTES(o) = (s32)(data + o->frameCount * 8);
    data = data + (o->framePos >> 8) * 8;
    frameIndex = sub_0800AC20((u32 **)&data) << 16;
    OBJ_TILES(o) = D_03000A18->assets + ((s32 *)D_03000A18->frameOffsets)[0 + (frameIndex >> 16)];
    frameFlags = sub_0800AC20((u32 **)&data);
    OBJ_ATTR(o) = OBJ_ATTR(o) & 0xCFFFFFFF;
    OBJ_ATTR(o) = OBJ_ATTR(o) | *(u32 *)data;
    o->framePos = o->framePos + o->speed;
    newFrame = (u16)o->framePos >> 8;
    if (oldFrame != newFrame) {
        if (frameFlags & FRAME_HAS_SOUND) {
            if (o->sound != NO_SOUND) {
                u8 sound = o->sound;
                s32 dx, dy, distance;
                offset.x = OBJ_X(o) - D_03000A18->cameraX;
                offset.z = OBJ_Y(o) - D_03000A18->cameraY;
                dx = offset.x - D_0801F548[0];
                if (dx < 0) dx = -dx;
                dy = offset.z - D_0801F548[2];
                if (dy < 0) dy = -dy;
                distance = (dx + dy) >> 2;
                if (distance > MAX_VOLUME) distance = MAX_VOLUME;
                sub_0801835C(sound, MAX_VOLUME - distance, 0);
            }
            o->soundPlayed = 1;
        }
        if (newFrame >= o->frameCount) {
            o->ended = 1;
            if (OBJ_FLAGS(o) & ANIM_LOOPS)
                o->framePos = 0;
            else
                o->framePos = (o->frameCount - 1) << 8;
        }
    }
}
