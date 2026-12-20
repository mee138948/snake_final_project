#include "raylib.h"
#include "game.h"
#include <stdlib.h>

void StartGame(GameState *state, int rows, int cols){
    state->rows=rows;
    state->cols=cols;
    state->winscore=(rows*cols)*2;
    state->score = state->winscore*0.2;
    state->snakebody = (Point *)calloc(rows * cols, sizeof(Point));
    state->obstacles = (Point *)calloc(rows * cols, sizeof(Point));//TBD
    state->foods = (FoodItem *)calloc(30,sizeof(FoodItem));//TBD

    ResetSnake(state);

    state->invincibleTimer = 0;
    state->ghostTimer = 0;
    state->rotateTimer = 0;
    state->reversedTimer = 0;
    state->speedTimer = 0;
    state->deductionTimer = 0;
    state->obstaclescount = 0;
    state->helditem=0;
    state->screen=0;
}
void ResetSnake(GameState *state){
    int cx = (state->rows/2)+1;
    int cy = (state->cols/2)+1;
    state->snakelength = 3;
    state->tempgrowth = 0;
    state->snakebody[0].x = cx;
    state->snakebody[0].y = cy;

    state->snakebody[1].x = cx+1;
    state->snakebody[1].y = cy;

    state->snakebody[2].x = cx+2;
    state->snakebody[2].y = cy;
    state->direction.x = -1;
    state->direction.y = 0;
}
void UpdateGame(GameState *state, float d_time){
    if (state->invincibleTimer != 0) state->invincibleTimer-=d_time;
    if (state->ghostTimer != 0) state->ghostTimer-=d_time;
    if (state->rotateTimer != 0) state->rotateTimer-=d_time;
    if (state->reversedTimer != 0) state->reversedTimer-=d_time;
    if (state->speedTimer != 0) state->speedTimer-=d_time;
    if (state->deductionTimer != 0) state->deductionTimer-=d_time;

    //check keyboard status qnd players' directions
    if ((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && state->direction.y != 1) {
        state->direction = (Point){ 0, -1 };
    } else if ((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && state->direction.y != -1) {
        state->direction = (Point){ 0, 1 };
    } else if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && state->direction.x != 1) {
        state->direction = (Point){ -1, 0 };
    } else if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && state->direction.x != -1) {
        state->direction = (Point){ 1, 0 };
    }//add state->direction.y(x) to prevent the snake from colliding itself
    
    float moveinterval = (state->speedTimer > 0) ? normal_speed : acc_speed;
    state->movecounter += d_time;
    if ((IsKeyPressed(KEY_ENTER)){
        switch (state->helditem){
            case 0:
            //NONE
            break;
            case 1:
            //INVINCIBLE
            break;
            case 2:
            //GHOST
            break;
            case 3:
            //SIZE_REDUCE
            break;
            case 4:
            //NUTRIENT
            break;
        }
        state->helditem = 0;
    }

}//ai using dt to determine the time left
void FreeGame(GameState *state){
    free(state->snakebody);
    state->snakebody=NULL;
    free(state->obstacles);
    state->obstacles=NULL;
    free(state->foods);
    state->foods=NULL;

}