#include "common.h"

struct TextCacheEntry
{
  u16 textId;
  u16 line;
  void *text;
};
struct TextCache
{
  u8 next;
  u8 pad[3];
  struct TextCacheEntry entries[10];
  /* followed by ten 0x400-byte text buffers */
};
struct Game
{
  u8 pad[0x12C];
  s8 language;
};
extern struct Game *D_03000A18;
extern struct TextCache D_03000A34;
extern u8 D_0801F458[];   /* language -> text bank */
extern u8 D_0803D84C[];   /* Huffman-packed text table */
extern void sub_08000344(void *, u16, u16, void *);   /* decompress a text */
/* Returns one line of a text in the current language, decompressing it into a ten-slot ring cache if needed. */
void *sub_08000410(u16 textId, u16 line)
{
  u16 cachedId;
  u16 i;
  u8 *buffer;
  textId = textId + (D_0801F458[D_03000A18->language] * 0x69);
  for (i = 0; i < 10; i++)
  {
    cachedId = D_03000A34.entries[i].textId;
    if ((cachedId == textId) && (D_03000A34.entries[i].line == line))
    {
      return D_03000A34.entries[i].text;
    }
  }

  buffer = (((u8 *) (&D_03000A34)) + 0x54) + (D_03000A34.next << 10);
  sub_08000344(D_0803D84C, textId, line, buffer);
  D_03000A34.entries[D_03000A34.next].textId = textId;
  D_03000A34.entries[D_03000A34.next].line = line;
  D_03000A34.entries[D_03000A34.next].text = buffer;
  D_03000A34.next++;
  if (D_03000A34.next == 10)
  {
    D_03000A34.next = 0;
  }
  return buffer;
}
