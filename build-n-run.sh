gcc main.c -Iinclude/ lib/input.c lib/texture.c lib/model.c -lGL -lpthread -lraylib -lX11 -o game
./game
