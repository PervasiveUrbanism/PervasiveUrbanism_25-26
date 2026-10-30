
#include <Arduino_LED_Matrix.h>

ArduinoLEDMatrix matrix;

// 5x7 pixel font for R, C, 1, 5
const uint8_t letters[4][7] = {
  // R
  {
    0b11110,
    0b10001,
    0b10001,
    0b11110,
    0b10100,
    0b10010,
    0b10001
  },

  // C
  {
    0b01111,
    0b10000,
    0b10000,
    0b10000,
    0b10000,
    0b10000,
    0b01111
  },

  // 1
  {
    0b00100,
    0b01100,
    0b00100,
    0b00100,
    0b00100,
    0b00100,
    0b01110
  },

  // 5
  {
    0b11111,
    0b10000,
    0b10000,
    0b11110,
    0b00001,
    0b00001,
    0b11110
  }
};

// LED matrix dimensions
const int MATRIX_WIDTH = 12;
const int MATRIX_HEIGHT = 8;

// Text dimensions
const int LETTER_WIDTH = 5;
const int LETTER_SPACING = 1;
const int LETTER_COUNT = 4;
const int TEXT_WIDTH = LETTER_COUNT *
                       (LETTER_WIDTH + LETTER_SPACING);

// Frame buffer
uint8_t frame[8][12] = {0};

// Scrolling speed in milliseconds
const int SCROLL_SPEED = 80;

void setup() {
  matrix.begin();
}

void loop() {

  // Scroll from right to left
  for (int offset = MATRIX_WIDTH;
       offset > -TEXT_WIDTH;
       offset--) {

    // Clear the matrix
    for (int y = 0; y < MATRIX_HEIGHT; y++) {
      for (int x = 0; x < MATRIX_WIDTH; x++) {
        frame[y][x] = 0;
      }
    }

    // Draw all four characters
    for (int letter = 0; letter < LETTER_COUNT; letter++) {

      for (int y = 0; y < 7; y++) {

        for (int x = 0; x < LETTER_WIDTH; x++) {

          // Position on the LED matrix
          int screenX = offset +
                        letter * (LETTER_WIDTH + LETTER_SPACING) +
                        x;

          // Only draw visible pixels
          if (screenX >= 0 && screenX < MATRIX_WIDTH) {

            bool pixel =
              (letters[letter][y] >> (4 - x)) & 1;

            frame[y][screenX] = pixel ? 1 : 0;
          }
        }
      }
    }

    // Display the frame
    matrix.renderBitmap(frame, 8, 12);

    // Control animation speed
    delay(SCROLL_SPEED);
  }
}
