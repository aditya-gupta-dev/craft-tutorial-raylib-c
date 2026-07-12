#include "./include/model.h"
#include "./include/texture.h"
#include <raylib.h>
#include <stdlib.h>
#define Font X11Font
#include <X11/Xlib.h>
#undef Font

static int display_is_available(void) {
  Display *display = XOpenDisplay(NULL);
  if (display == NULL) {
    return 0;
  }

  XCloseDisplay(display);
  return 1;
}

int main() {
  struct GameData *game_data = init_game_data();

  if (game_data == NULL) {
    TraceLog(LOG_FATAL, "failed to dynamically allocate game-data\n");
    return -1;
  }

  if (!display_is_available()) {
    TraceLog(LOG_FATAL, "failed to connect to X11 display. Check DISPLAY/Xwayland.");
    return -1;
  }

  InitWindow(game_data->screen_width, game_data->screen_height, "Craft");
  if (!IsWindowReady()) {
    TraceLog(LOG_FATAL, "failed to initialize window/display.");
    return -1;
  }

  struct Textures *textures = load_textures();
  if (textures == NULL) {
    TraceLog(LOG_FATAL, "failed to load textures.");
    CloseWindow();
    return -1;
  }

  if (game_data->vsync) {
    int refresh_rate = GetMonitorRefreshRate(GetCurrentMonitor());
    SetTargetFPS(refresh_rate);
  }

  if (game_data->fullscreen && !(IsWindowFullscreen())) { 
    ToggleFullscreen(); 
  }

  while (!WindowShouldClose()) {
    int block_x = (GetScreenWidth() - textures->block_texture->width) / 2;
    int block_y = (GetScreenHeight() - textures->block_texture->height) / 2;

    BeginDrawing();
    ClearBackground(BLUE);
    DrawTexture(*textures->block_texture, block_x, block_y, WHITE);
    if (game_data->debug_mode) {
      DrawFPS(30, 30);
    }
    EndDrawing();
  }

  UnloadTexture(*textures->block_texture);
  free(textures->block_texture);
  free(textures);
  free(game_data);
  CloseWindow();
  return 0;
}
