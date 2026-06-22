
#include <raylib.h>
#include "constants.h"

#include <vector>
#include "world.h"
#include "camera.h"
#include <iostream>

class Bomb;
class Decoy;
class Enemy
{
    public:
    Vector2 postion = {0, 0};
    int col = postion.x/CellSize;
    int row = postion.y/CellSize; 
    std::vector<Vector2> direction = {Vector2{1, 0}, Vector2{-1, 0}, Vector2{0, 1}, Vector2{0, -1}};
    float RIGHT = 0;
    float LEFT = 0;
    float UP = 0;
    float DOWN = 0;
    float to_choose[4] = {RIGHT, LEFT, DOWN, UP};
    Vector2 best_direction = direction[2];
    bool player_found = false;
    bool bomb_found = false;
    int move_timer = 0;
    int direction_counter = 0;
    bool dead = false;
    Texture2D texture = LoadTexture("Bomberman\\Assets\\Sprites\\Enemy.png");
    Enemy(float x, float y)
    {
        col = x;
        row = y;

    }
    void GetBestDirection(std::vector<Bomb>bombs_list, int player_col, int player_row, std::vector<Decoy>& decoys);
    void FindFromList(std::vector<Bomb>bombs_list);
    void Update(std::vector<Bomb> bombs_list, std::vector<Enemy> enemies_list);
    void draw(CameraGame camera);
    bool CanMove(std::vector<Bomb> bombs_list, std::vector<Enemy> enemies_list);
    
};