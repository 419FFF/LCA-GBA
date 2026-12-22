#include "common.h"

enum GameState {
    STATE_LINK_GAME = 5,  /* multiplayer over the link cable */
    STATE_BOOT = 7
};

struct Game {
    u8 pad0[0xC]; u32 fC; u8 f10; u8 f11; u8 f12[8]; u8 state; u8 muteBackSound; u8 pad1C[4];
    u8 f20; u8 f21; u8 f22; u8 pad23[2]; u8 f25; u8 f26;
    u8 pad27[0x105]; u8 language; u8 pad12D[0x3F]; u32 textTiles; u8 pad170[0x30]; void *f1A0; void *f1A4;
};
extern struct Game *D_03000A18;
extern u32 D_030009E0[];            /* interrupt handler table */
extern u32 D_0300438C;              /* handler for the unused interrupts (code in RAM) */
extern u32 D_03005EBC;
extern u8 D_03005F8C, D_03005F94;   /* text palette reload flags */
extern u16 D_03006554;
extern u8 D_08068540[];             /* asset archive */
extern u8 D_080311B8[];             /* text palette */
extern u8 D_08031458[], D_08031460[];
extern void sub_080008B0(void), sub_08000C78(void), sub_08000D54(void);  /* interrupt handlers */
extern void sub_0800AA60(void *);                    /* open the asset archive */
extern void sub_080004CC(u8);                        /* set language */
extern void sub_08017934(void);                      /* reset sound */
extern void sub_08019368(void);                      /* VBlankIntrWait */
extern void sub_080016E0(void);                      /* clear video memory */
extern void sub_08000DFC(u32, void *);               /* load text tiles and palette */
/* one per game state */
extern void sub_08001C84(void), sub_08001DF0(void), sub_08001804(void), sub_0800148C(void), sub_0800136C(void), sub_08015B2C(void), sub_08017318(void), sub_08002164(void), sub_080029BC(void);

#define REG16(a) (*(volatile u16 *)(a))
#define REG_DISPCNT REG16(0x04000000)
#define REG_DISPSTAT REG16(0x04000004)
#define REG_IE REG16(0x04000200)
#define REG_IME REG16(0x04000208)
#define DISPCNT_BG3_ON 0x800
#define DISPSTAT_VBLANK_IRQ 0x08
#define DISPSTAT_VCOUNT_IRQ 0x20
#define IRQ_VBLANK 0x1
#define IRQ_VCOUNT 0x4

static inline void InitInterrupts(void)
{
    REG_IME = 0;
    D_030009E0[2] = (u32)sub_080008B0;
    D_030009E0[4] = (u32)sub_08000D54;
    D_030009E0[3] = (u32)sub_08000C78;
    D_030009E0[5] = (u32)sub_08000D54;
    D_030009E0[6] = (u32)sub_08000D54;
    D_030009E0[7] = (u32)sub_08000D54;
    D_030009E0[1] = (u32)&D_0300438C;
    D_030009E0[0] = (u32)&D_0300438C;
    D_030009E0[8] = (u32)sub_08000D54;
    D_030009E0[9] = (u32)sub_08000D54;
    D_030009E0[10] = (u32)sub_08000D54;
    D_030009E0[11] = (u32)sub_08000D54;
    D_030009E0[12] = (u32)sub_08000D54;
    D_030009E0[13] = (u32)sub_08000D54;
    REG_IE = IRQ_VBLANK | IRQ_VCOUNT;
    REG_DISPSTAT = DISPSTAT_VBLANK_IRQ | DISPSTAT_VCOUNT_IRQ;
    REG_IME = 1;
}

/* Main function: boots the game, then runs the current game state's loop forever, resetting between states. */
void sub_08002B34(void) {
    REG_DISPCNT = DISPCNT_BG3_ON;
    sub_0800AA60(D_08068540);
    REG_DISPCNT = DISPCNT_BG3_ON;
    D_03000A18->f11 = 1;
    D_03000A18->state = STATE_BOOT;
    D_03000A18->f1A0 = D_08031460;
    D_03000A18->f1A0 = D_03000A18->f1A4 = D_08031458;
    D_03000A18->f25 = 1;
    D_03000A18->f26 = 1;
    D_03000A18->language = 4;
    sub_080004CC(D_03000A18->language);
    D_03006554 = 0;
    InitInterrupts();
    while (1) {
        D_03005EBC = 0x0203F000;
        sub_08017934();
        sub_08019368();
        sub_080016E0();
        D_03005F8C = D_03005F94 = D_03000A18->f20 = 1;
        D_03000A18->muteBackSound = D_03000A18->f22 = 0;
        sub_08000DFC(D_03000A18->textTiles, D_080311B8);
        REG_DISPCNT = DISPCNT_BG3_ON;
        D_03000A18->fC = 0;
        InitInterrupts();
        switch (D_03000A18->state) {
        case 0: sub_08001C84(); break;
        case 1: sub_08001DF0(); break;
        case 2: sub_08001804(); break;
        case 3: sub_0800148C(); break;
        case 4: sub_0800136C(); break;
        case STATE_LINK_GAME: sub_08015B2C(); sub_08017318(); break;
        case 6: sub_08002164(); break;
        case STATE_BOOT: sub_080029BC(); break;
        }
    }
}
