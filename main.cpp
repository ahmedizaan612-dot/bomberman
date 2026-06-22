#include "raylib.h"
#include "game.h"
#include "constants.h"
#include "world.h"

 int Row = 12;
 int Col = 22;
 int World[12][22]= 
 {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1 , 1 , 1 , 1 , 1 , 1 ,  1, 1 , 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1 , 1 , 1 , 1 , 1 , 1 ,  1, 1  ,1,1,1, 1, 1}

};
int Default[12][22] = 
{
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1 , 1 , 1 , 1 , 1 , 1 ,  1, 1 , 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1 , 1 , 1 , 1 , 1 , 1 ,  1, 1  ,1,1,1, 1, 1}

};
 const int ScreenWidth = 1366;
 const int ScreenHeight = 768;
 const int WorldWidth = 2560;
 const int WorldHeight = 1280;
 const int CellSize = 64;
 bool is_game_over = false;
enum GameStat
{
   MENU,
   PLAYING,
   WIN,
   LOSE
};
GameStat gamestat = MENU;
int currentlevel = 1;
int main()
{
    InitWindow(ScreenWidth, ScreenHeight, "BOMBERMAN");
    InitAudioDevice();
   
   
    Sound MenuClickSound = LoadSound("ClickSound.mp3");
    
   
    Sound loseSound = LoadSound("lose.wav");
    Sound menuMusic = LoadSound("MenuMusic.mp3");
    SetWindowPosition(0, 20);
    Texture2D playerTexture = LoadTexture("Player_walk.png");
    Texture2D MainMenu = LoadTexture("MainMenuBackground.png");
    Texture2D WinBackground = LoadTexture("WinBackground.png");
    Texture2D LossBackground = LoadTexture("LossBackground.png");

    Game game = Game();
   
    SetTargetFPS(60);
    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground({85, 80, 60, 255});
        switch (gamestat)
        {
            case MENU:
                if(!IsSoundPlaying(menuMusic))
                {
                   PlaySound(menuMusic);
                }
                DrawTexturePro(MainMenu, {0, 0, 1376, 768}, {0, 0, 1366, 768}, {0, 0}, 0, WHITE);
               
               if(IsKeyPressed(KEY_ENTER))
               {
                StopSound(menuMusic);
                PlaySound(MenuClickSound);
                RandomBrickGen();
                Makepower(game.powers, game.player);
                EnemySpawner(game.enemies);
               
                gamestat = PLAYING;
               }
               break;
            case PLAYING:
            {
               float delay = GetFrameTime();
               static float time = 0.0f;
               game.update();
               game.draw(playerTexture, currentlevel);
               if(is_game_over)
               {
                time += delay;
                if(time >= 0.16f)
                {
                    gamestat = LOSE;
                    time = 0.0f;
                }
               }
               else
               {
                   time = 0.0f;
               }
               if(game.enemies.size() == 0)
               {
                gamestat = WIN;
                
               }
               break;
            }
            case LOSE:
                PlaySound(loseSound);
                DrawTexturePro(LossBackground, {0, 0, 1376, 768}, {0, 0, 1366, 768}, {0, 0}, 0, WHITE);
                if(IsKeyPressed(KEY_R))
                {
                    for(int r=0; r<12; r++)
                        {
                            for(int c=0; c<22; c++)
                            {
                                World[r][c] = Default[r][c];
                            }

                        }
                    gamestat = PLAYING;
                    is_game_over = false;
                    RandomBrickGen();
                    game.player.position.x = 1*CellSize;
                    game.player.position.y = 1*CellSize;
                    game.bombs = {};
                    game.mines = {};
                    game.decoys = {};
                    EnemySpawner(game.enemies);
                    Makepower(game.powers, game.player);
                    
                }
                break;
            case WIN:
               
               DrawTexturePro(WinBackground, {0, 0, 1376, 768}, {0, 0, 1366, 768}, {0, 0}, 0, WHITE);
              
               if(IsKeyPressed(KEY_ENTER))
               {
                for(int r=0; r<12; r++)
                        {
                            for(int c=0; c<22; c++)
                            {
                                World[r][c] = Default[r][c];
                            }

                        }
                    currentlevel ++;
                    gamestat = PLAYING;
                    is_game_over = false;
                    MaxBrick += 5;
                    RandomBrickGen();
                    game.player.position.x = 1*CellSize;
                    game.player.position.y = 1*CellSize;
                    enemyLimit++;
                    game.bombs = {};
                    game.mines = {};
                    game.decoys = {};
                    EnemySpawner(game.enemies);
                    Makepower(game.powers, game.player);

               }
        }
       
        EndDrawing();
    }
    CloseWindow();

}
