/*
  Mini Snake with two buttons (turn left/right)
  Buttons: D2 left-turn, D3 right-turn (to GND, INPUT_PULLUP)
*/
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int BTN_LEFT = 2;
const int BTN_RIGHT = 3;

#define MAX_LENGTH 50
int snakeX[MAX_LENGTH];
int snakeY[MAX_LENGTH];
int length = 3;

int dir = 1; // 0=up,1=right,2=down,3=left
int foodX, foodY;
bool gameOver = false;

void spawnFood() {
  foodX = (random(0, SCREEN_WIDTH/4)) * 4;
  foodY = (random(0, SCREEN_HEIGHT/4)) * 4;
}
void resetGame() {
  length = 3;
  dir = 1;
  for (int i=0; i<length; i++) { snakeX[i] = 20 - i*4; snakeY[i] = 20; }
  spawnFood();
  gameOver = false;
}

void setup() {
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { for(;;); }
  randomSeed(analogRead(0));
  resetGame();
}

void loop() {
  if (gameOver) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(20, 20);
    display.print("Game Over");
    display.display();
    delay(2000);
    resetGame();
  }

  if (digitalRead(BTN_LEFT) == LOW)  dir = (dir + 3) % 4;
  if (digitalRead(BTN_RIGHT) == LOW) dir = (dir + 1) % 4;

  for (int i=length-1; i>0; i--) { snakeX[i] = snakeX[i-1]; snakeY[i] = snakeY[i-1]; }
  if (dir == 0) snakeY[0] -= 4;
  if (dir == 1) snakeX[0] += 4;
  if (dir == 2) snakeY[0] += 4;
  if (dir == 3) snakeX[0] -= 4;

  if (snakeX[0] < 0 || snakeX[0] >= SCREEN_WIDTH || snakeY[0] < 0 || snakeY[0] >= SCREEN_HEIGHT) gameOver = true;
  for (int i=1; i<length; i++) if (snakeX[0]==snakeX[i] && snakeY[0]==snakeY[i]) gameOver = true;

  if (snakeX[0]==foodX && snakeY[0]==foodY) {
    if (length < MAX_LENGTH) length++;
    snakeX[length-1] = snakeX[length-2];
    snakeY[length-1] = snakeY[length-2];
    spawnFood();
  }

  display.clearDisplay();
  for (int i=0; i<length; i++) display.fillRect(snakeX[i], snakeY[i], 4, 4, SSD1306_WHITE);
  display.fillRect(foodX, foodY, 4, 4, SSD1306_WHITE);
  display.display();
  delay(150);
}
