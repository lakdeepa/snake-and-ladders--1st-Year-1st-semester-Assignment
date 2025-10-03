#ifndef TYPE_H
#define TYPE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

// ANSI color codes
#define RED   "\x1b[31m"
#define GREEN "\x1b[32m"
#define BLUE  "\x1b[34m"
#define RESET "\x1b[0m"

#define MAX_PLAYERS 3
#define WIDTH 10
#define LENGTH 25
#define NORTHEND 0
#define EASTEND 24
#define SOUTHEND 9
#define WESTEND 0
#define MAZE_WIDTH 10
#define MAZE_LENGTH 25
#define STARTING_AREA_WIDTH 4
#define STARTING_AREA_LENGTH 9
#define STARTING_AREA_W_OFFSET 8
#define STARTING_AREA_L_OFFSET 8
#define STARTING_POS_A_W 6
#define STARTING_POS_A_L 12
#define STARTING_POS_B_W 9
#define STARTING_POS_B_L 8
#define STARTING_POS_C_W 9
#define STARTING_POS_C_L 16


/////////////////////////////////////////////////////////////////////////



// Direction constants
typedef enum {
    NORTH = 1,
    EAST = 2,
    SOUTH = 3,
    WEST = 4,
    EMPTY = -1
} Direction;

// Position structure
typedef struct {
    short floor;
    short width;
    short length;
} Position;


//Player structure
typedef struct{
    char name;
    Position position;
    Direction direction;
    bool in_maze;
    short throwCount;
    int movementPoints;
    short poison_turns;
    bool isDisoriented;
    short disorientation_turns;
    bool isTriggered;
    bool isHappy;
} Player;


//Flag position
typedef struct{
    Position flag_position;
} Flag;


struct Stair
{
    Position startPosition;
    Position endPosition;
};

struct Wall
{
    int floor;
    int startWidth;
    int startLength;
    int endWidth;
    int endLength;
};

struct Pole
{
    int startFloor;
    int endFloor;
    int width;
    int length;
};

//Bawana
typedef enum {
    FOOD_POISONING,
    DISORIENTED,
    TRIGGERED,
    HAPPY,
    RANDOM_POINTS
} BawanaEffect;


typedef struct {
    Position position;
    BawanaEffect effect;
} BawanaCell;

//Cell properties
typedef struct {
    int consumable_value;
    int bonus_value;
    int multiplier;
} CellProperty;


/////////////////////////////////////////////////////////////////////////////




// Function declarations
void play();
void loadStairs();
void loadPoles();
void loadWalls();
void loadFlag();
int getSeed();
void initialize_maze_properties();
void initialize_players();
void movePlayers();
void updateCurrentPlayer();
int role_dice_movement();
int role_dice_direction();
void update_direction();
void makeMove();
void sendto_starting_point(short player_id);
void enter_maze(short player_id);
void moveNorth(short steps_to_move);
void moveEast(short steps_to_move);
void moveSouth(short steps_to_move);
void moveWest(short steps_to_move);
bool isWall(short curW, short curL, short nextW, short nextL, short floor);
bool isPole(short width , short length , short floor);
bool isStair(short width , short length , short floor);
void handle_stair_or_pole(short floor, short width, short length, short original_steps, short steps_moved);
bool isCapture();
void change_stair_direction();
bool check_win_condition();
void apply_cell_effects();
void land_on_pole(short pole_index);
void land_on_stair(short stair_index);
void transport_to_bawana(int player_id);
void enter_bawana_effect(int player_id);
BawanaEffect get_random_bawana_effect();
void print_player_details();
void north_bound();
void east_bound();
void south_bound();
void west_bound();

// Manhattan Distance Algorithm
int calculate_manhattan_distance(Position pos1, Position pos2);
int find_closest_stair_to_flag(short width, short length, short floor);

#endif