#include "common.h"

#define MAX_PLAYERS 4

typedef struct
{
  u8 pad0[0xE2];
  u8 roundWins[MAX_PLAYERS];
  s8 roundWinner;                 /* player index, -1 if none */
  u8 padE7[5];
  u16 roundScores[MAX_PLAYERS];
} RoundResults;
extern RoundResults *D_03000A18;
extern s16 D_03004334;            /* number of players */

/* Ends a round: gives a win to the player with the highest non-zero score (the first one on a tie). */
void sub_0800B718(void)
{
  u8 zeroScores = 0;
  int bestScore = 0;
  u16 i, player;

  for (i = 0; i < D_03004334; i++)
  {
    if (D_03000A18->roundScores[i] == 0)
      zeroScores++;
  }
  D_03000A18->roundWinner = -1;
  if (zeroScores != D_03004334)
  {
    for (player = 0; player < D_03004334; player++)
    {
      for (i = 0; i < D_03004334; i++)
      {
        if (player != i)
        {
          if (D_03000A18->roundScores[player] > D_03000A18->roundScores[i] && D_03000A18->roundScores[player] > bestScore)
          {
            bestScore = D_03000A18->roundScores[player];
            D_03000A18->roundWinner = player;
          }
        }
      }
    }
  }
  if (D_03000A18->roundWinner != -1)
    D_03000A18->roundWins[D_03000A18->roundWinner]++;
}
