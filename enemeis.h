#pragma once

#include <raylib.h>
#include "constants.h"

#include <vector>
#include "world.h"
#include "camera.h"

class Bomb;
class Decoy;
class Enemy
{
    public:
    Vector2 position = {0, 0};
    int col = 0;
    int row = 0; 
    std::vector<Vector2> direction = {Vector2{1, 0}, Vector2{-1, 0}, Vector2{0, 1}, Vector2{0, -1}};
    float to_choose[4] = {0, 0, 0, 0};
    Vector2 best_direction = direction[2];
    bool player_found = false;
    bool bomb_found = false;
    int move_timer = 0;
    int direction_counter = 0;
    bool dead = false;
    
    // Texture should be loaded after InitWindow()
    static Texture2D texture;
    
    Enemy(int x, int y)
    {
        col = x;
        row = y;
        position = { col * (float)CellSize, row * (float)CellSize };
    }
    void GetBestDirection(const std::vector<Bomb>& bombs_list, int player_col, int player_row, const std::vector<Decoy>& decoys);
    void FindFromList(const std::vector<Bomb>& bombs_list);
    void Update(const std::vector<Bomb>& bombs_list, const std::vector<Enemy>& enemies_list);
    void draw(const CameraGame& camera) const;
    bool CanMove(const std::vector<Bomb>& bombs_list, const std::vector<Enemy>& enemies_list) const;
    
};
