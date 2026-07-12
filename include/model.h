#pragma once

struct GameData {
  int screen_width;
  int screen_height;
  int vsync;
  int debug_mode; 
  int fullscreen; 
};

struct GameData *init_game_data();
