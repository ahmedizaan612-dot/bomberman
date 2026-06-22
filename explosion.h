#include "raylib.h"
class explosion
{
    public:
        int col;
        int row;
        float timer = 0.3f;
        Texture2D explosion_texture = LoadTexture("explosion.png");
        explosion(int col_bomb, int row_bomb)
        {
            col = col_bomb;
            row = row_bomb;
        }
};


