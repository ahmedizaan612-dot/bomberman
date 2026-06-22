#include "raylib.h"
class Decoy
{
    public:
        int col;
        int row;
        Texture2D decoyTexture = LoadTexture("Bomberman\\Assets\\Sprites\\Player_Walk.png");
        Decoy(int player_col, int player_row)
        {
            col = player_col;
            row = player_row;
        }
        void Draw(float camera_x, float camera_y);


};