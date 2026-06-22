
#include "constants.h"
#include "raylib.h"
#include "camera.h"
#include "world.h"
#include <iostream>
#include <vector>
class Enemy;
class explosion;
class Decoy;
class Mine;
class Bomb
{
    public:
        Vector2 position;
        int col;
        int row;
        float timer = 3.0f;
        Vector2 radius[4] = {Vector2{1, 0}, Vector2{-1, 0}, Vector2{0, -1}, Vector2{0, 1}};
        int range = 2;
        bool is_explode = false;
        Texture2D bombTexture = LoadTexture("bomb-export.png");
        Bomb(int x, int y, int bomb_radius)
        {
           
            col = x;
            row = y;
            range = bomb_radius;
        }
        void draw(CameraGame camera_pos);
        
        void explode(int player_col, int player_row, std::vector<Bomb>& bombs, std::vector<Enemy>& enemies, std::vector<explosion>& expo, std::vector<Decoy>& decoys, std::vector<Mine>& mines);
        
         

};