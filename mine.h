#include "raylib.h"
#include "constants.h"
#include <vector>
#include <iostream>
class Enemy;
class explosion;

class Mine
{
    public:
        int col;
        int row;
        bool exploded = false;
        bool armed = false;
        Texture2D mineTexture = LoadTexture("mine-Sheet.png");
        float animeTimer = 0;
        int currentFrame = 0;
        Rectangle source = {0, 0, 160, 160};
        Mine(float player_col, float player_row)
        {
            
            col = player_col;
            row = player_row;
        }
       
        
        void explode(int player_x, int player_y, std::vector<Enemy>& enemies, std::vector<explosion>& expo);
        void draw(float camera_x, float camera_y);
};