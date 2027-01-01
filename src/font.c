#include "font.h"
#include "font8x8_basic.h"

// draw an individual character from the bitmap font
void draw_character(uint8_t buffer[][TEXT_BUFFER_WIDTH], int height, int x,
                    int y, unsigned char character, ega_color color) {

  // substitute a question mark for unsupported characters
  if (character >= 128) {
    character = '?';
  }

  for (int row = 0; row < FONT_HEIGHT; row++) {
    // retrieve the 8 bits representing this row
    uint8_t bits = font8x8_basic[character][row];

    for (int col = 0; col < FONT_WIDTH; col++) {
      // check whether this bit represents a visible pixel
      if ((bits >> col) & 1) {
        int px = x + col;
        int py = y + row;

        // ignore pixels outside the destination buffer
        if (px >= 0 && px < TEXT_BUFFER_WIDTH && py >= 0 && py < height) {
          buffer[py][px] = color;
        }
      }
    }
  }
}

// draw a string of characters
void draw_text(uint8_t buffer[][TEXT_BUFFER_WIDTH], int height, int x, int y,
               const char *text, ega_color color) {
  while (*text != '\0' && x < TEXT_BUFFER_WIDTH) {
    draw_character(buffer, height, x, y, (unsigned char)*text, color);

    // advance to the next character position
    x += FONT_WIDTH;
    text++;
  }
}
