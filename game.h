#ifndef GAME_H
#define GAME_H
#define normal_speed 0.1f
#define acc_speed 0.16f


#include <stdbool.h>

typedef struct{
    int x;
    int y;
} Point;

typedef enum{
    SCREEN_PLAYING,
    SCREEN_MANUAL,
    SCREEN_WIN,
    SCREEN_LOSE,

} GameScreen;

typedef enum{
    FOOD_SMALL,
    FOOD_BIG,
    FOOD_MYSTERY,

} Food;

typedef enum{
    ITEM_NONE,
    ITEM_INVINCIBLE,
    ITEM_GHOST,
    ITEM_SIZE_REDUCE,
    ITEM_NUTRIENT,

} StoredBenefit;

typedef struct{
    Point location;
    Food type;
    bool active; 
} FoodItem;//ai

typedef struct{
    int rows;
    int cols;
    Point *snakebody;//malloc max size r*c
    int snakelength;
    int tempgrowth;
    Point direction;

    Point *obstacles;//malloc/realloc
    int obstaclescount;

    FoodItem *foods;//malloc
    int foodcount;

    int score;
    int winscore;//adjust based on r*c
    int movecounter;//ai 控制移動速度的幀數計數器
    GameScreen screen;

    StoredBenefit helditem;//timers of each benefit
    float invincibleTimer;
    float ghostTimer;
    float rotateTimer;
    float reversedTimer;
    float speedTimer;
    float deductionTimer;

} GameState;

void StartGame(GameState *state, int rows,int cols);
void ResetSnake(GameState *state);//ai
void UpdateGame(GameState *state, float d_time);
void FreeGame(GameState *state);

#endif