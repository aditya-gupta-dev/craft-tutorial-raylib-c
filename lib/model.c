#include "../include/model.h"
#include <stdbool.h>
#include <stdlib.h>

struct GameData *init_game_data() { 
  struct GameData *data = (struct GameData*) malloc(sizeof(struct GameData));
  if (data == NULL) { 
    return NULL; 
  }

  data->screen_width = 800; 
  data->screen_height = 600; 
  data->vsync = true; 
  data->debug_mode = true;
  data->fullscreen = true; 

  return data; 
}
