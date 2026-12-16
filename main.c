#include <math.h>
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

// ---- VECTORS

Vec2 vector_add(Vec2 a, Vec2 b) { return (Vec2){a.x + b.x, a.y + b.y}; }

Mat2 matrix_multiply(Mat2 m, Mat2 n) {
  Mat2 resultant;
  resultant.a = m.a * n.a + m.b * n.c;
  resultant.b = m.a * n.b + m.b * n.d;
  resultant.c = m.c * n.a + m.d * n.c;
  resultant.d = m.c * n.b + m.d * n.d;
  return resultant;
}

Vec2 transform(Mat2 m, Vec2 v) {
  //  a  b [ x ]
  //  [ c  d ] [ y ]
  Vec2 transformed;
  transformed.x = m.a * v.x + m.b * v.y;
  transformed.y = m.c * v.x + m.d * v.y;
  return transformed;
}

double get_determinant(Mat2 m) { return m.a * m.d - m.b * m.c; }

// double theta == PI/2.0
Mat2 rotation_matrix(double theta) {
  return (Mat2){cos(theta), -sin(theta), sin(theta), cos(theta)};
}

// ---- DRAWING

double x_to_screen(double x) { return x * COLWIDTH; }
double y_to_screen(double y) { return -y * ROWHEIGHT; }
Vec2 v_to_screen(Vec2 v) {
  return (Vec2){originX + x_to_screen(v.x), originY + y_to_screen(v.y)};
}

void draw_origin() { DrawCircle(originX, originY, 4, RED); }

void draw_line(Vec2 start, Vec2 end, Color c) {
  Vec2 vstart = v_to_screen(start);
  Vec2 vend = v_to_screen(end);
  DrawLine(vstart.x, vstart.y, vend.x, vend.y, c);
  DrawCircle(vend.x, vend.y, 4, c);
}

void draw_vector(Vec2 start, Vec2 displacement, Color c) {
  Vec2 end = vector_add(start, displacement);
  draw_line(start, end, c);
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

// ---- TASKS

static const Vec2 square[] = {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}};

void task1_displace() {
  draw_vector((Vec2){0, 0}, (Vec2){2, 3}, GREEN);
  draw_vector((Vec2){3, 1}, (Vec2){2, 3}, YELLOW);
}

void task2_square() {
  for (size_t i = 0; i < 4 && i < sizeof(square) / sizeof(square[0]); i++) {
    draw_line(square[i], square[(i + 1) % 4], GREEN);
  }
}

void task3_transform() {
  Vec2 sq_transformed[4];
  // Mat2 m = {1.0, 2.0, 3.0, 1.5};
  // Mat2 m = {1.0, 0.0, 0.0, 1.0};
  Mat2 m = {2.0, -1.0, -3.0, 2.0};
  double det = get_determinant(m);
  // printf("%lf\n", det);

  for (size_t i = 0; i < 4; i++) {
    sq_transformed[i] = transform(m, square[i]);
  }

  for (size_t i = 0; i < 4; i++) {
    draw_line(sq_transformed[i], sq_transformed[(i + 1) % 4], GREEN);
  }
  fill(sq_transformed, sizeof(sq_transformed) / sizeof(sq_transformed[0]),
       GREEN, det >= 0 ? FORWARD : REVERSE);
}

void task4_multiply() {
  Vec2 sq_transformed[4];
  Mat2 m = {1.0, 2.0, 1.0, 4.0};
  Mat2 n = {3.0, 1.0, -1.0, 2.0};
  Mat2 r = matrix_multiply(m, n);
  double det = get_determinant(r);
  for (size_t i = 0; i < 4; i++) {
    sq_transformed[i] = transform(m, square[i]);
  }

  for (size_t i = 0; i < 4; i++) {
    draw_line(sq_transformed[i], sq_transformed[(i + 1) % 4], GREEN);
  }

  fill(sq_transformed, sizeof(sq_transformed) / sizeof(sq_transformed[0]),
       GREEN, det >= 0 ? FORWARD : REVERSE);
}

void task5_rotate() {
  float dt = GetFrameTime();

  static double theta = 0;
  double angular_velocity = PI / 4;
  theta += angular_velocity * dt;
  Vec2 sq_transformed[4];
  Mat2 r = rotation_matrix(theta);
  double det = get_determinant(r);

  for (size_t i = 0; i < 4; i++) {
    sq_transformed[i] = transform(r, square[i]);
  }

  for (size_t i = 0; i < 4; i++) {
    draw_line(sq_transformed[i], sq_transformed[(i + 1) % 4], GREEN);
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
    // task1_displace();
    // task2();
    // task3_transform();
    // task4_multiply();
    task5_rotate();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
