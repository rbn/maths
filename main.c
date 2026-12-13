#include <raylib.h>
#include <stdio.h>

#define COLWIDTH 50
#define ROWHEIGHT 50
#define GRIDHEIGHT 1000
#define GRIDWIDTH 1000
#define originX GRIDWIDTH / 2
#define originY GRIDHEIGHT / 2

typedef struct {
  double x;
  double y;
} Vec2;

typedef struct {
  double a, b;
  double c, d;
} Mat2;

Vec2 transform(Mat2 m, Vec2 v) {
  //  [ a  b ] [ x ]
  //  [ c  d ] [ y ]
  Vec2 transformed;
  transformed.x = m.a * v.x + m.b * v.y;
  transformed.y = m.c * v.x + m.d * v.y;
  return transformed;
}

int x_to_screen(int x) { return x * COLWIDTH; }
int y_to_screen(int y) { return y * -1 * ROWHEIGHT; }

void draw_origin() { DrawCircle(originX, originY, 4, RED); }

void draw_vector(int startPosX, int startPosY, Vec2 v, Color c) {
  int _startPosX, _startPosY, _endPosX, _endPosY;
  _startPosX = originX + x_to_screen(startPosX);
  _startPosY = originY + y_to_screen(startPosY);
  _endPosX = _startPosX + x_to_screen(v.x);
  _endPosY = _startPosY + y_to_screen(v.y);
  DrawLine(originX, originY, _endPosX, _endPosY, c);
}

int main(void) {
  InitWindow(GRIDWIDTH, GRIDHEIGHT, "Linear Transformations");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {

    BeginDrawing();

    ClearBackground(BLACK);

    int numcols = GRIDWIDTH / COLWIDTH;
    for (int i = 0; i <= numcols; i++) {
      int x = i * COLWIDTH;
      int y = i * ROWHEIGHT;
      DrawLine(x, 0, x, GRIDHEIGHT, GRAY); // cols
      DrawLine(0, y, GRIDWIDTH, y, GRAY);  // rows
    }

    // core routine
    draw_origin();
    Vec2 i = {1, 2};
    Vec2 j = {3, 0};
    draw_vector(0, 0, i, RED);
    draw_vector(0, 0, j, RED);
    draw_vector(i.x, i.y, j, YELLOW);
    // Mat2 m = {i.x, j.x, i.y, j.y};
    // Vec2 v = {2, 2};
    // Vec2 t = transform(m, v);
    // draw_vector_from_origin(i);
    // draw_vector_from_origin(j);
    // draw_vector_from_origin(t);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
