#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define BUTTON_PIN 0

const uint32_t FRAME_TIME_MS = 33;
const int16_t GROUND_Y = 55;
const int16_t DINO_X = 14;
const int16_t DINO_WIDTH = 12;
const int16_t DINO_HEIGHT = 14;
const float GRAVITY = 0.28f;
const float JUMP_SPEED = -4.3f;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

enum GameState : uint8_t {
  START_SCREEN,
  PLAYING,
  GAME_OVER
};

GameState gameState = START_SCREEN;

float dinoY = GROUND_Y - DINO_HEIGHT;
float dinoVelocity = 0.0f;
float obstacleX = SCREEN_WIDTH;
float gameSpeed = 2.0f;

int16_t obstacleWidth = 6;
int16_t obstacleHeight = 16;
uint32_t score = 0;
uint32_t highScore = 0;
uint32_t frameCounter = 0;
uint32_t lastFrameTime = 0;
bool pendingButtonPress = false;

bool buttonPressed() {
  static bool lastReading = HIGH;
  static bool stableState = HIGH;
  static uint32_t changedAt = 0;

  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastReading = reading;
    changedAt = millis();
  }

  if (millis() - changedAt >= 25 && reading != stableState) {
    stableState = reading;

    if (stableState == LOW) {
      return true;
    }
  }

  return false;
}

void placeObstacle(bool firstObstacle) {
  obstacleWidth = random(5, 9);
  obstacleHeight = random(11, 22);

  if (firstObstacle) {
    obstacleX = SCREEN_WIDTH + random(25, 60);
  } else {
    obstacleX = SCREEN_WIDTH + random(50, 110);
  }
}

void startGame() {
  dinoY = GROUND_Y - DINO_HEIGHT;
  dinoVelocity = 0.0f;
  gameSpeed = 2.0f;
  score = 0;
  frameCounter = 0;
  placeObstacle(true);
  gameState = PLAYING;
}

bool dinoIsOnGround() {
  return dinoY >= GROUND_Y - DINO_HEIGHT - 0.1f;
}

bool collisionDetected() {
  int16_t dinoLeft = DINO_X + 1;
  int16_t dinoRight = DINO_X + DINO_WIDTH - 1;
  int16_t dinoTop = (int16_t)dinoY + 1;
  int16_t dinoBottom = (int16_t)dinoY + DINO_HEIGHT;

  int16_t obstacleLeft = (int16_t)obstacleX;
  int16_t obstacleRight = obstacleLeft + obstacleWidth;
  int16_t obstacleTop = GROUND_Y - obstacleHeight;
  int16_t obstacleBottom = GROUND_Y;

  return dinoRight > obstacleLeft &&
         dinoLeft < obstacleRight &&
         dinoBottom > obstacleTop &&
         dinoTop < obstacleBottom;
}

void updateGame(bool pressed) {
  if (pressed && dinoIsOnGround()) {
    dinoVelocity = JUMP_SPEED;
  }

  dinoVelocity += GRAVITY;
  dinoY += dinoVelocity;

  float groundLevel = GROUND_Y - DINO_HEIGHT;

  if (dinoY >= groundLevel) {
    dinoY = groundLevel;
    dinoVelocity = 0.0f;
  }

  obstacleX -= gameSpeed;

  if (obstacleX + obstacleWidth < 0) {
    score++;
    gameSpeed = 2.0f + score * 0.12f;

    if (gameSpeed > 4.5f) {
      gameSpeed = 4.5f;
    }

    placeObstacle(false);
  }

  if (collisionDetected()) {
    if (score > highScore) {
      highScore = score;
    }

    gameState = GAME_OVER;
  }

  frameCounter++;
}

void drawGround() {
  display.drawLine(0, GROUND_Y, 127, GROUND_Y, SSD1306_WHITE);

  int16_t offset = (frameCounter * 2) % 12;

  for (int16_t x = -offset; x < SCREEN_WIDTH; x += 12) {
    display.drawPixel(x, 59, SSD1306_WHITE);
    display.drawPixel(x + 4, 62, SSD1306_WHITE);
  }
}

void drawDino() {
  int16_t y = (int16_t)dinoY;
  bool runningFrame = (frameCounter / 4) % 2;

  display.fillRect(DINO_X + 2, y + 5, 8, 7, SSD1306_WHITE);
  display.fillRect(DINO_X + 7, y, 5, 7, SSD1306_WHITE);
  display.drawPixel(DINO_X + 10, y + 2, SSD1306_BLACK);

  display.fillTriangle(
    DINO_X + 2, y + 6,
    DINO_X - 3, y + 4,
    DINO_X + 2, y + 10,
    SSD1306_WHITE
  );

  if (!dinoIsOnGround()) {
    display.drawLine(
      DINO_X + 4, y + 11,
      DINO_X + 2, y + 14,
      SSD1306_WHITE
    );

    display.drawLine(
      DINO_X + 8, y + 11,
      DINO_X + 10, y + 14,
      SSD1306_WHITE
    );
  } else if (runningFrame) {
    display.drawLine(
      DINO_X + 4, y + 11,
      DINO_X + 3, y + 14,
      SSD1306_WHITE
    );

    display.drawLine(
      DINO_X + 8, y + 11,
      DINO_X + 10, y + 13,
      SSD1306_WHITE
    );
  } else {
    display.drawLine(
      DINO_X + 4, y + 11,
      DINO_X + 2, y + 13,
      SSD1306_WHITE
    );

    display.drawLine(
      DINO_X + 8, y + 11,
      DINO_X + 8, y + 14,
      SSD1306_WHITE
    );
  }
}

void drawObstacle() {
  int16_t x = (int16_t)obstacleX;
  int16_t y = GROUND_Y - obstacleHeight;

  display.fillRect(
    x,
    y,
    obstacleWidth,
    obstacleHeight,
    SSD1306_WHITE
  );

  if (obstacleHeight >= 15) {
    display.fillRect(x - 3, y + 5, 3, 4, SSD1306_WHITE);
    display.fillRect(
      x + obstacleWidth,
      y + 8,
      3,
      4,
      SSD1306_WHITE
    );
  }
}

void drawPlayingScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.print("HI ");
  display.print(highScore);

  display.setCursor(92, 0);
  display.print(score);

  drawGround();
  drawDino();
  drawObstacle();
  display.display();
}

void drawStartScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(16, 8);
  display.println("DINO RUN");

  display.setTextSize(1);
  display.setCursor(21, 35);
  display.println("Press BOOT");
  display.setCursor(21, 49);
  display.println("to jump!");

  display.display();
}

void drawGameOverScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 5);
  display.println("GAME OVER");

  display.setTextSize(1);
  display.setCursor(20, 30);
  display.print("Score: ");
  display.println(score);

  display.setCursor(20, 41);
  display.print("Best : ");
  display.println(highScore);

  display.setCursor(20, 54);
  display.println("Press BOOT");

  display.display();
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  randomSeed(micros());

  Wire.begin(8, 9);
  Wire.setClock(400000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true) {
      delay(10);
    }
  }

  drawStartScreen();
}

void loop() {
  if (buttonPressed()) {
    pendingButtonPress = true;
  }

  uint32_t now = millis();

  if (now - lastFrameTime < FRAME_TIME_MS) {
    return;
  }

  lastFrameTime = now;
  bool pressed = pendingButtonPress;
  pendingButtonPress = false;

  if (gameState == START_SCREEN) {
    if (pressed) {
      startGame();
    }

    drawStartScreen();
  } else if (gameState == PLAYING) {
    updateGame(pressed);

    if (gameState == PLAYING) {
      drawPlayingScreen();
    } else {
      drawGameOverScreen();
    }
  } else {
    if (pressed) {
      startGame();
      drawPlayingScreen();
    } else {
      drawGameOverScreen();
    }
  }
}
