#include "raylib.h"
class PowerUps
{
    public:
        float col;
        float row;
        int type;
        Texture2D type_colour;
        Texture2D wallrunner = LoadTexture("wallRunner.png");
        Texture2D minePlus = LoadTexture("minePlus.png");
        Texture2D decoyPlus = LoadTexture("DecoyPlus.png");
        Texture2D BombRadius = LoadTexture("BombPlus.png");
        PowerUps(int givenCol, int givenRow, int given_type)
        {
            col = givenCol;
            row = givenRow;
            type = given_type;
            if(type == 0)
            {
                type_colour = minePlus;
            }
            if(type == 1)
            {
                type_colour = wallrunner;
            }
            if(type == 2)
            {
                type_colour = BombRadius;
            }
            if(type == 3)
            {
                type_colour = decoyPlus;
            }
        }
        void Draw(float camera_x, float camera_y);

};