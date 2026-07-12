#include "raylib.h"

#define BLOCK_TEXTURE_FILE_PATH "./textures/block.png"

struct Textures { 
  Texture2D *block_texture; 
}; 

struct Textures* load_textures(); 
Texture2D* load_block_texture(); 
