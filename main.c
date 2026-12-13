#include <raylib.h>
#include <stdio.h>

#define COLWIDTH 50
#define ROWHEIGHT 50
#define GRIDHEIGHT 500
#define GRIDWIDTH 500

typedef struct {
  double x;
  double y;
} Vec2;

typedef struct {
  double a, b;
  double c, d;
} Mat2;

Vector2 transform(Mat2 m, Vec2 v);

int origin_x() { return GRIDWIDTH / 2; }
int origin_y() { return GRIDHEIGHT / 2; }

int main(void) {
  InitWindow(800, 600, "Linear Transformations");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {

    BeginDrawing();

    ClearBackground(BLACK);
    // DrawLine(100, 100, 400, 300, WHITE);

    int numcols = GRIDWIDTH / COLWIDTH;
    for (int i = 0; i <= numcols; i++) {
      int x = i * COLWIDTH;
      int y = i * ROWHEIGHT;
      DrawLine(x, 0, x, GRIDHEIGHT, WHITE);
      DrawLine(0, y, GRIDWIDTH, y, WHITE);
      printf("%d\n", origin_x());
    }

    DrawCircle(origin_x(), origin_y(), 4, RED);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
