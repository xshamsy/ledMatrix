#include "constants.h"
char currentFrame=0;

typedef struct {
  uint8_t matrix[ROWS][COLS];
  uint16_t frameDuration;
} frame;

typedef struct {
  frame frames[29];
  uint8_t framesNumber;
} animation;

#pragma region animation frames
frame f0 = { .matrix = {
               { 0, 1, 1, 1, 0, 0 },
               { 1, 0, 0, 0, 1, 0 },
               { 1, 0, 0, 0, 1, 0 },
               { 1, 1, 1, 1, 1, 0 },
               { 1, 0, 0, 0, 1, 0 },
               { 1, 0, 0, 0, 1, 0 } },
             .frameDuration = FRAME_DURATION };

#pragma endregion

animation anim = { .frames = { f0 }, .framesNumber = 1 };
