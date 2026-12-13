#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "graphics.h"

int main(void){
    int rows = 0, cols = 0;
    while (rows < 5 || cols < 5 || rows > 30 || cols > 30){
        printf("Enter the rows and columns of the map (range 5~30):");
        scanf("%d %d",&rows,&cols);

        if (rows < 5 || cols < 5 || rows > 30 || cols > 30){
            printf("Invalid size, try again\n");
        }
    }
    InitWindow(1000,650,"Snake");//create a gamewindow ai
    SetTargetFPS(60);
    
    GameState state;
    InitGame(&state, rows, cols);

    while(!WindowShouldClose()){
        float dt = GetFrameTime();//ai
        if (IsKeyPressed(KEY_H)){
            if (state.screen == SCREEN_PLAYING){
                state.screen = SCREEN_MANUAL;
            }
            else if (state.screen == SCREEN_MANUAL){
                state.screen = SCREEN_PLAYING;
            }
        }
        if (state.screen == SCREEN_WIN || state.screen == SCREEN_LOSE){
            if (IsKeyPressed(KEY_SPACE)){
                FreeGame(&state);
                InitGame(&state, rows, cols);
            }
        }
        if (state.screen == SCREEN_PLAYING){
            UpdateGame(&state, dt);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawGame(&state);
        EndDrawing();//assist by ai

        FreeGame(&state);
        CloseWindow();
        return 0;
    }
    
}
