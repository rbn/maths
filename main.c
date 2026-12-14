#include <raylib.h>
#include <stddef.h>

#define COLWIDTH 50.0
#define ROWHEIGHT 50.0
#define GRIDHEIGHT 1000.0
#define GRIDWIDTH 1000.0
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

static Vec2 origin = {0, 0};

Vec2 transform(Mat2 m, Vec2 v) {
  //  [ a  b ] [ x ]
  //  [ c  d ] [ y ]
  Vec2 transformed;
  transformed.x = m.a * v.x + m.b * v.y;
  transformed.y = m.c * v.x + m.d * v.y;
  return transformed;
}

double x_to_screen(double x) { return x * COLWIDTH; }
double y_to_screen(double y) { return -y * ROWHEIGHT; }

void draw_origin() { DrawCircle(originX, originY, 4, RED); }

void draw_vector(Vec2 start, Vec2 end, Color c) {
  double startPosX, startPosY, endPosX, endPosY;
  startPosX = originX + x_to_screen(start.x);
  startPosY = originY + y_to_screen(start.y);
  endPosX = startPosX + x_to_screen(end.x);
  endPosY = startPosY + y_to_screen(end.y);
  DrawLine(startPosX, startPosY, endPosX, endPosY, c);
  DrawCircle(endPosX, endPosY, 4, c);
}

void draw_line(Vec2 start, Vec2 end, Color c) {
  double startPosX, startPosY, endPosX, endPosY;
  startPosX = originX + x_to_screen(start.x);
  startPosY = originY + y_to_screen(start.y);
  endPosX = originX + x_to_screen(end.x);
  endPosY = originY + y_to_screen(end.y);
  DrawLine(startPosX, startPosY, endPosX, endPosY, c);
  DrawCircle(endPosX, endPosY, 4, c);
}

void task1() {
  Vec2 i = {1, 2};
  Vec2 j = {3, 0};
  draw_vector(origin, i, RED);
  draw_vector(origin, j, RED);
  Mat2 m = {i.x, j.x, i.y, j.y};
  Vec2 v_orig = {2, 2};
  Vec2 v_trans = transform(m, v_orig);
  draw_vector(origin, v_orig, GREEN);
  draw_vector(origin, v_trans, YELLOW);
}

void task2() {
  Vec2 square[] = {{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
  for (size_t i = 0; i < 4 && i < sizeof(square) / sizeof(square[0]); i++) {
    draw_line(square[i], square[(i + 1) % 4], GREEN);
  }
}

void task3() {
  Vec2 square[] = {{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
  Mat2 m = {1.0, 2.0, 3.0, 1.5};
  Vec2 start, end;
  for (size_t i = 0; i < 4 && i < sizeof(square) / sizeof(square[0]); i++) {
    start = transform(m, square[i]);
    end = transform(m, square[(i + 1) % 4]);
    draw_line(start, end, GREEN);
  }
}
/*
    _____________

    |  |  |  |  |
    _____________

    |  |  |  |  |
    _____________

    |  |  |  |  |
    _____________


  cols = 4
  vert lines = 5
  rows = 3
  horiz rows = 4

   */

int main(void) {
  InitWindow(GRIDWIDTH, GRIDHEIGHT, "Linear Transformations");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {

    BeginDrawing();

    ClearBackground(BLACK);

    int numcols = GRIDWIDTH / COLWIDTH;
    for (int i = 0; i <= numcols; i++) {
      int x = i * COLWIDTH;  // 0, 50, 100, 150
      int y = i * ROWHEIGHT; // 0, 50, 100, 150
      Color col_color = x == originX ? WHITE : BLUE;
      Color row_color = y == originY ? WHITE : BLUE;
      DrawLine(x, 0, x, GRIDHEIGHT, col_color); // cols
      DrawLine(0, y, GRIDWIDTH, y, row_color);  // rows
    }

    draw_origin();

    // core routine
    // task1();
    task2();
    task3();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
