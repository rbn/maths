#include <raylib.h>
#include <stddef.h>
#include <stdio.h>

#define COLWIDTH 50.0
#define ROWHEIGHT 50.0
#define GRIDHEIGHT 1000.0
#define GRIDWIDTH 1000.0
#define originX (GRIDWIDTH / 2)
#define originY (GRIDHEIGHT / 2)

typedef struct {
  double x;
  double y;
} Vec2;

typedef struct {
  double a, b;
  double c, d;
} Mat2;

typedef enum {
  FORWARD = 1,
  REVERSE = -1,
} WindingDir;

// static const Vec2 origin = {0.0, 0.0};

Vec2 transform(Mat2 m, Vec2 v) {
  //  a  b [ x ]
  //  [ c  d ] [ y ]
  Vec2 transformed;
  transformed.x = m.a * v.x + m.b * v.y;
  transformed.y = m.c * v.x + m.d * v.y;
  return transformed;
}

double x_to_screen(double x) { return x * COLWIDTH; }
double y_to_screen(double y) { return -y * ROWHEIGHT; }
Vec2 v_to_screen(Vec2 v) {
  return (Vec2){originX + x_to_screen(v.x), originY + y_to_screen(v.y)};
}

double get_determinant(Mat2 m) { return m.a * m.d - m.b * m.c; }

void draw_origin() { DrawCircle(originX, originY, 4, RED); }

void draw_vector(Vec2 start, Vec2 displacement, Color c) {
  double startPosX, startPosY, endPosX, endPosY;
  startPosX = originX + x_to_screen(start.x);
  startPosY = originY + y_to_screen(start.y);
  endPosX = startPosX + x_to_screen(displacement.x);
  endPosY = startPosY + y_to_screen(displacement.y);
  DrawLine(startPosX, startPosY, endPosX, endPosY, c);
  DrawCircle(endPosX, endPosY, 4, c);
}

void draw_line(Vec2 start, Vec2 end, Color c) {
  Vec2 vstart = v_to_screen(start);
  Vec2 vend = v_to_screen(end);
  DrawLine(vstart.x, vstart.y, vend.x, vend.y, c);
  DrawCircle(vend.x, vend.y, 4, c);
}

void fill(const Vec2 points[], int pointCount, Color color, WindingDir dir) {
  if (pointCount < 3) // polygons must have at least 3 vertexes
    return;

  Vector2 tpoints[pointCount]; // translated points
  int j;
  for (int i = 0; i < pointCount; i++) {
    j = dir == FORWARD ? i : pointCount - 1 - i;
    tpoints[j] = (Vector2){originX + x_to_screen(points[i].x),
                           originY + y_to_screen(points[i].y)};
  }
  DrawTriangleFan(tpoints, pointCount, color);
}

void task1() {
  draw_vector((Vec2){0, 0}, (Vec2){2, 3}, GREEN);
  draw_vector((Vec2){3, 1}, (Vec2){2, 3}, YELLOW);
}

void task2() {
  Vec2 square[] = {{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
  for (size_t i = 0; i < 4 && i < sizeof(square) / sizeof(square[0]); i++) {
    draw_line(square[i], square[(i + 1) % 4], GREEN);
  }
}

Mat2 matrix_multiply(Mat2 m, Mat2 n) {
  Mat2 resultant;
  resultant.a = m.a * n.a + m.b * n.c;
  resultant.b = m.a * n.b + m.b * n.d;
  resultant.c = m.c * n.a + m.d * n.c;
  resultant.d = m.c * n.b + m.d * n.d;
  return resultant;
}

void task3() {
  Vec2 square[] = {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
  Vec2 sq_transformed[sizeof(square) / sizeof(square[0])];
  // Mat2 m = {1.0, 2.0, 3.0, 1.5};
  // Mat2 m = {1.0, 0.0, 0.0, 1.0};
  Mat2 m = {2.0, -1.0, -3.0, 2.0};
  double det = get_determinant(m);
  // printf("%lf\n", det);

  Vec2 start, end;
  for (size_t i = 0; i < sizeof(square) / sizeof(square[0]); i++) {
    start = transform(m, square[i]);
    end = transform(m, square[(i + 1) % 4]);
    draw_line(start, end, GREEN);
    sq_transformed[i] = start;
  }

  fill(sq_transformed, sizeof(sq_transformed) / sizeof(sq_transformed[0]),
       GREEN, det >= 0 ? FORWARD : REVERSE);
}

void task4() {
  Vec2 square[] = {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
  Vec2 sq_transformed[4];
  //  1  2
  //  1  4
  Mat2 m = {1.0, 2.0, 1.0, 4.0};
  //  3  1
  //
  Mat2 n = {3.0, 1.0, -1.0, 2.0};
  Mat2 r = matrix_multiply(m, n);
  double det = get_determinant(r);
  Vec2 start, end;
  for (size_t i = 0; i < sizeof(square) / sizeof(square[0]); i++) {
    start = transform(r, square[i]);
    end = transform(r, square[(i + 1) % 4]);
    draw_line(start, end, GREEN);
    sq_transformed[i] = start;
  }

  fill(sq_transformed, sizeof(sq_transformed) / sizeof(sq_transformed[0]),
       GREEN, det >= 0 ? FORWARD : REVERSE);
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
    task1();
    // task2();
    // task3();
    // task4();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
