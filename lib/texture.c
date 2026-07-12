#include <raylib.h>
#include <stdlib.h>
#include "../include/texture.h"


Texture2D *load_block_texture() { 
  if (!FileExists(BLOCK_TEXTURE_FILE_PATH)) {
    TraceLog(LOG_WARNING, "failed to get block texture.");
    return NULL; 
  } 

  Texture2D *texture = (Texture2D*) malloc(sizeof(Texture2D));
  if (texture == NULL) { 
    TraceLog(LOG_WARNING, "failed to dynamically allocate block-texture."); 
    return NULL; 
  }

  *texture = LoadTexture(BLOCK_TEXTURE_FILE_PATH); 
  return texture; 
}

struct Textures* load_textures() {
  struct Textures* textures = (struct Textures*) malloc(sizeof(struct Textures));

  if (textures == NULL) { 
    TraceLog(LOG_WARNING, "failed to dynamically allocate textures."); 
    return NULL;
  }

  textures->block_texture = load_block_texture(); 
  if (textures->block_texture == NULL) {
    TraceLog(LOG_WARNING, "failed to load block texture.");
    free(textures);
    return NULL;
  }

  return textures;  
}
