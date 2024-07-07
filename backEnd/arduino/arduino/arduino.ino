// Libreria con le costanti
#include "./Lib/constants.h"

// Frame
int currentFrame = 0;

typedef struct {
  uint8_t matrix[ROWS][COLS] = { 0 };
  uint16_t frameDuration = FRAME_DURATION;
} frame;

typedef struct {
  frame frames[2];
  uint8_t framesNumber;
} animation;

#pragma region animation frames
frame f0, f1;
animation anim = { .frames = { f0, f1 }, .framesNumber = 2 };
#pragma endregion

//Fine Frame

#include "./Lib/ledmatrix.h"

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);

  for (uint8_t i = 0; i < ROWS; i++) {
    pinMode(row[i], OUTPUT);
    digitalWrite(row[i], LOW);
  }
  for (uint8_t i = 0; i < COLS; i++) {
    pinMode(col[i], OUTPUT);
    digitalWrite(col[i], HIGH);
  }
}

String message;

void loop() {

  if (Serial1.available() > 0) {
    message = Serial1.readString();

    int exit = 0;
    for (int n = 2; n < 36; n++) {
      if (message[n] != '0') {
        exit = 1;
        break;
      }
    }
    
    if (!exit)
      currentFrame = 0;

    else if (exit) {
      currentFrame = 1;
      int k = 2;
      for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
          anim.frames[currentFrame].matrix[i][j] = message[k] - '0';
          k++;
        }
      }
    }
  }

  /*if ((millis() - prev_millis > anim.frames[currentFrame].frameDuration) && (currentFrame !=0)) {
    prev_millis = millis(); 
    currentFrame++;
  }
  if(currentFrame>=anim.framesNumber)
    currentFrame = 0;*/
  drawMatrix();
}
