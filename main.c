#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "raylib.h"
#include "vector.h"
#include "math.h"

#define WIDTH 900
#define HEIGHT 600
#define PIXEL_SIZE 10
#define GRID_W (WIDTH/PIXEL_SIZE)
#define GRID_H (WIDTH/PIXEL_SIZE)
#define SEGMENTS 100
#define WHEEL_CENTER ((Vector2){ 100, 140 })
#define WHEEL_RADIUS 50


typedef struct {
  Color c;
  const char *color_string;
} raylib_c_pair;

static const raylib_c_pair named_colors[] = {
    { LIGHTGRAY, "LIGHTGRAY" }, { GRAY, "GRAY" },       { DARKGRAY, "DARKGRAY" },
    { YELLOW, "YELLOW" },       { GOLD, "GOLD" },       { ORANGE, "ORANGE" },
    { PINK, "PINK" },           { RED, "RED" },         { MAROON, "MAROON" },
    { GREEN, "GREEN" },         { LIME, "LIME" },       { DARKGREEN, "DARKGREEN" },
    { SKYBLUE, "SKYBLUE" },     { BLUE, "BLUE" },       { DARKBLUE, "DARKBLUE" },
    { PURPLE, "PURPLE" },       { VIOLET, "VIOLET" },   { DARKPURPLE, "DARKPURPLE" },
    { BEIGE, "BEIGE" },         { BROWN, "BROWN" },     { DARKBROWN, "DARKBROWN" },
    { WHITE, "WHITE" },         { BLACK, "BLACK" },     
    { MAGENTA, "MAGENTA" },     { RAYWHITE, "RAYWHITE" },
};

const char *ColorToString(Color c) {
  for(int i=0; i<sizeof(named_colors)/sizeof(raylib_c_pair); i++) {
    if(ColorIsEqual(c, named_colors[i].c)) {
      return named_colors[i].color_string;
    }
  }

  return NULL;
}

typedef struct {
  int x;
  int y;
} Vector2i;

typedef struct {
  Vector2i pos;
  Color color;
  int size;
} Pixel;

typedef struct {
  Color current_color;
  size_t current_size;
  Vector* pixels;
  bool hide_ui;
} pixel_state;

Vector2i getIntMousePosition() {
  int x = GetMouseX();
  int y = GetMouseY();
  return (Vector2i){x, y};
}

void __DrawPixel(Vector2i pos, Color color, size_t size) {
  DrawRectangle(pos.x, pos.y, size, size, color);
}

Pixel createPixel(pixel_state *state) {
  int size = state->current_size;
  Vector2i mouse = getIntMousePosition();

  Vector2i pos = {
    (mouse.x / size) * size,
    (mouse.y / size) * size
  };

  return (Pixel){pos, state->current_color, size};
}

void storePixel(Vector *v, Pixel pixel) {
  if(IsCursorOnScreen() && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
    vector_push(v, &pixel);
  }
}

void drawPixels(Vector *v) {
  for(size_t i=0; i<v->size; i++) {
    Pixel *pixel = (Pixel*)vector_get(v, i);
    __DrawPixel(pixel->pos, pixel->color, pixel->size);
  }
}

void init_state(pixel_state *state) {
  state->current_color = WHITE;
  state->current_size = 20;
  state->pixels = NULL;
  state->hide_ui = false;
}

void drawColorWheel() {
  int named_colors_size = sizeof(named_colors)/sizeof(raylib_c_pair);
  float current_angle = 0;
  for(int i=0; i<named_colors_size; i++) {
    float proportion = 1.0f/named_colors_size;
    int segments = SEGMENTS*proportion;
    
    int x = GetMouseX();
    int y = GetMouseY();

    float ending_angle = current_angle + proportion*360;
    Vector2 center = WHEEL_CENTER;
    float dx = x - center.x;
    float dy = y - center.y;
    float rad_angle_mouse = atan2f(dy, dx);
    float degree_angle_mouse = rad_angle_mouse*RAD2DEG;
    if(degree_angle_mouse < 0) {
      degree_angle_mouse += 360;
    }

    float hypot = dx*dx + dy*dy;
    float radius = WHEEL_RADIUS;

    if(degree_angle_mouse > current_angle && degree_angle_mouse <= ending_angle && hypot <= radius*radius) {
      radius = radius * 1.2;
    }

    DrawCircleSector(center, radius, current_angle, ending_angle, segments, named_colors[i].c);
    current_angle = ending_angle;
  }
}

bool insideWheel() {
  Vector2 wheel_center = WHEEL_CENTER;
  float dx = GetMouseX() - wheel_center.x;
  float dy = GetMouseY() - wheel_center.y;
  float radius = WHEEL_RADIUS;
  return dx*dx + dy*dy <= radius*radius;
}

// % n is for a small a small negative number edge back to convert it to 0 and not n index
int wheelIndex() {
  float angle = atan2f(GetMouseY()-WHEEL_CENTER.y, GetMouseX()-WHEEL_CENTER.x) * RAD2DEG;
  if(angle < 0) {
    angle+= 360;
  }
  int n = sizeof(named_colors)/sizeof(raylib_c_pair);
  return (int)(angle / (360.0f/n)) % n;
}

int main(void) {
  InitWindow(WIDTH, HEIGHT, "Pixel Art");
  // TODO:
  // add function to manage draw conditions
  // add ability to hide ui
  Vector *pixels = malloc(sizeof(Vector));
  if(pixels == NULL) {
    return 0;
  }
  
  vector_init(pixels, sizeof(Pixel));
  pixel_state *state = malloc(sizeof(pixel_state));
  init_state(state);
  state->pixels = pixels;
  

  SetTargetFPS(60); 

  char buf[8] = {0};
  int len = 0;
  int size = 0;

while (!WindowShouldClose() && size == 0) {
    int ch = GetCharPressed();
    if (ch >= '0' && ch <= '9' && len < 6) buf[len++] = ch;
    if (IsKeyPressed(KEY_BACKSPACE) && len > 0) buf[--len] = '\0';
    if (IsKeyPressed(KEY_ENTER) && len > 0) {
      size = atoi(buf);
      state->current_size = size;
    }

    BeginDrawing();
        ClearBackground(BLACK);
        DrawText(TextFormat("Pixel size: %s", buf), WIDTH/2 - 50, HEIGHT/4, 20, WHITE);
    EndDrawing();
  }

  while(!WindowShouldClose())
  {
    BeginDrawing();
      ClearBackground(BLACK);

      if(IsKeyPressed(KEY_H)) {
        state->hide_ui = state->hide_ui ? false : true;
        printf("Hide UI %d", state->hide_ui);
      }
      
      if(!state->hide_ui) {
        drawColorWheel();
        DrawText(TextFormat("Resolution: %zux%zu", state->current_size, state->current_size), 30, 30, 20, WHITE);
        DrawText(TextFormat("Color: %s", ColorToString(state->current_color)), 30, 60, 20, WHITE);
      }

      bool over_wheel = !state->hide_ui && insideWheel();

      if(over_wheel && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        state->current_color = named_colors[wheelIndex()].c;
      }

      if (!over_wheel) {
        storePixel(pixels, createPixel(state));
      }

      drawPixels(pixels);
    EndDrawing();
  }

  CloseWindow();

  vector_free(pixels);
  
  return 0;
}
