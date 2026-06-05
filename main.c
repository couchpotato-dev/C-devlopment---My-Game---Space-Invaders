#include "cjson/cJSON.h"
#include "raylib.h"
#include "stdio.h"

/*---- CONSTANT VARIABLES ----*/
// SCREEN VARIABLES
#define SCREEN_TITLE "Space Invaders"
#define SCREEN_HEIGHT 1000
#define SCREEN_WIDTH 1000

// PLAYER VARIABLES
#define PLAYER_HEIGHT 50
#define PLAYER_WIDTH 20
#define PLAYER_COLOR GREEN
#define PLAYER_SPEED 0.1f

// BULLET VARIABLES
#define BULLET_HEIGHT 15
#define BULLET_WIDTH 5
#define BULLET_COLOR YELLOW
#define BULLET_SPEED 1.0f

// NUMBER OF ENEMIES
#define ENEMY_ROWS 3
#define ENEMY_COLS 8

// ENEMY VARIABLES
#define ENEMY_HEIGHT 20
#define ENEMY_WIDTH 40
#define ENEMY_COLOR RED
#define ENEMY_SPEED 4.0f
#define ENEMY_DOWN_SPEED 10

// SCORE VARIABLES
#define SCORE_X 20
#define SCORE_Y 20
#define SCORE_SIZE 20
#define SCORE_COLOR WHITE

// Bullet Structure
typedef struct {
  float x;
  float y;
  bool active;
} Bullet;

// Enemy Structure
typedef struct {
  float x;
  float y;
  bool active;
} Enemy;

// Enemies
Enemy enemies[ENEMY_ROWS][ENEMY_COLS];

void saveScore(int score);
bool allEnemiesDead(Enemy enemies[ENEMY_ROWS][ENEMY_COLS]);

// MAIN FUNCTION
int main(void) {
  /*----- Initilization -----*/

  // Game Variable
  bool GameOver = false;

  // Player Position Variables
  float PLAYER_X = 375.00f;
  float PLAYER_Y = 520.00f;

  // Enemy 'unknown' Variables
  float ENEMY_DIRECTION = 1.0f;

  // Hit Wall
  bool hitWall;

  // Score
  int SCORE = 0;

  // Player Bullet
  Bullet bullet = {0, 0, false};

  // Enemies
  for (int r = 0; r < ENEMY_ROWS; r++)
    for (int c = 0; c < ENEMY_COLS; c++) {
      enemies[r][c].x = 80 + c * 100;
      enemies[r][c].y = 50 + r * 60;
      enemies[r][c].active = true;
    }

  // Audio
  InitAudioDevice();
  Sound shootSound	= LoadSound("shoot.wav");
  Sound boomSound	= LoadSound("boom.ogg");
  Sound winSound	= LoadSound("win.wav");
  Sound defeatSound	= LoadSound("defeat.wav");

  // Play Once Victory And Defeat
  bool	victory	= false;
  bool	defeat	= false;

  // Window
  InitWindow(SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_TITLE);

  while (!WindowShouldClose()) {
    hitWall = false;
    // Left Key
    if (IsKeyDown(KEY_LEFT) && !(PLAYER_X < 0))
      PLAYER_X -= PLAYER_SPEED;

    // Right Key
    if (IsKeyDown(KEY_RIGHT) && PLAYER_X < (SCREEN_WIDTH - PLAYER_WIDTH))
      PLAYER_X += PLAYER_SPEED;

    // Up Key
    if (IsKeyDown(KEY_UP) && !(PLAYER_Y < 0))
      PLAYER_Y -= PLAYER_SPEED;

    // Down Key
    if (IsKeyDown(KEY_DOWN) && PLAYER_Y < (SCREEN_HEIGHT - PLAYER_HEIGHT))
      PLAYER_Y += PLAYER_SPEED;

    printf("\rINFO: PLAYER POSITION = X: %.2f, Y: %.2f", PLAYER_X, PLAYER_Y);
    fflush(stdout);

    // Space Key -- BULLET SHOOT
    if (IsKeyPressed(KEY_SPACE) && !bullet.active) {
      bullet.x = PLAYER_X + 10;
      bullet.y = PLAYER_Y;
      bullet.active = true;
      if(!GameOver)
	PlaySound(shootSound);
    }

    if (bullet.active)
      bullet.y -= BULLET_SPEED;
    if (bullet.y < 0)
      bullet.active = false;

    // Check for collusion
    for (int r = 0; r < ENEMY_ROWS; r++)
      for (int c = 0; c < ENEMY_COLS; c++)
        if (enemies[r][c].active && bullet.active)
          if (bullet.x < enemies[r][c].x + ENEMY_HEIGHT &&
              bullet.x > enemies[r][c].x &&
              bullet.y < enemies[r][c].y + ENEMY_WIDTH &&
              bullet.y > enemies[r][c].y) {
            enemies[r][c].active = false;
            bullet.active = false;
            PlaySound(boomSound);
            SCORE += 10;
          }

    // Enemy Movement
    for (int r = 0; r < ENEMY_ROWS; r++)
      for (int c = 0; c < ENEMY_COLS; c++)
        if (enemies[r][c].active)
          enemies[r][c].x += ENEMY_SPEED * ENEMY_DIRECTION;

    for (int r = 0; r < ENEMY_ROWS; r++)
      for (int c = 0; c < ENEMY_COLS; c++)
        if (enemies[r][c].active)
          if (enemies[r][c].x > (SCREEN_WIDTH - ENEMY_WIDTH) ||
              enemies[r][c].x < 0)
            hitWall = true;

    // Wall Hit
    if (hitWall) {
      ENEMY_DIRECTION *= -1;

      for (int r = 0; r < ENEMY_ROWS; r++)
        for (int c = 0; c < ENEMY_COLS; c++) {
          enemies[r][c].y += ENEMY_DOWN_SPEED;
          if (enemies[r][c].y > (SCREEN_HEIGHT - ENEMY_HEIGHT))
            GameOver = true;
        }
    }

    BeginDrawing();
    ClearBackground(BLACK);

    DrawText(TextFormat("SCORE: %d", SCORE), SCORE_X, SCORE_Y, SCORE_SIZE,
             SCORE_COLOR);
    if (allEnemiesDead(enemies)) {
      DrawText("YOU WIN!", 370, 480, 40, GREEN);
      if (!victory) {
	      victory = true;
	      PlaySound(defeatSound);
      }

    } else if (!GameOver) {
      // Player
      DrawRectangle(PLAYER_X, PLAYER_Y, PLAYER_WIDTH, PLAYER_HEIGHT,
                    PLAYER_COLOR);

      // Bullet
      if (bullet.active)
        DrawRectangle(bullet.x, bullet.y, BULLET_WIDTH, BULLET_HEIGHT,
                      BULLET_COLOR);

      // Enemies
      for (int r = 0; r < ENEMY_ROWS; r++)
        for (int c = 0; c < ENEMY_COLS; c++)
          if (enemies[r][c].active)
            DrawRectangle(enemies[r][c].x, enemies[r][c].y, ENEMY_WIDTH,
                          ENEMY_HEIGHT, ENEMY_COLOR);

    } else {
      DrawText("GAME OVER", 350, 480, 40, RED);
      UnloadSound(shootSound);
      UnloadSound(boomSound);
      if (!defeat) {
      	defeat = true;
      	PlaySound(defeatSound);
      }
    }

    EndDrawing();
  }
  printf("\n");

  UnloadSound(winSound);
  UnloadSound(defeatSound);

  CloseAudioDevice();
  CloseWindow();

  saveScore(SCORE);

  return 0;
}

void saveScore(int score) {
  cJSON *root = cJSON_CreateObject();
  cJSON_AddNumberToObject(root, "score", score);
  char *out = cJSON_Print(root);

  FILE *f = fopen("score.json", "w");
  fprintf(f, "%s", out);
  fclose(f);

  cJSON_free(out);
  cJSON_Delete(root);
}

bool allEnemiesDead(Enemy enemies[ENEMY_ROWS][ENEMY_COLS]) {
  for (int r = 0; r < ENEMY_ROWS; r++)
    for (int c = 0; c < ENEMY_COLS; c++)
      if (enemies[r][c].active)
        return false;
  return true;
}
