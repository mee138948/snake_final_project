#include "raylib.h"
#include "game.h"

void StartGame(GameState *state, int rows, int cols){
    state->rows=rows;
    state->cols=cols;
    state->snakelength=3;
    state->winscore=(rows*cols)*2;
    state->score = state->winscore*0.2;
    state->snakebody = (Point *)calloc(sizeof(Point)*(rows*cols));
    state->obstacles = (Point *)calloc(sizeof(Point)*(rows*cols));//TBD
    state->foods = (FoodItem *)calloc(sizeof(FoodItem)*30);//TBD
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

}