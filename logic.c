#include "type.h"

// Global variables
Player players[MAX_PLAYERS];
bool game_over = false;
short currentPlayer = 0;
int round_num = 0;
short movementDice;
short directionDice;
bool direction_changed_this_turn = false;

short northBoundCell[MAX_PLAYERS];
short eastBoundCell[MAX_PLAYERS];
short southBoundCell[MAX_PLAYERS];
short westBoundCell[MAX_PLAYERS];

struct Stair *stairs = NULL;
int numStairs = 0;

struct Pole *poles = NULL;
int numPoles = 0;

struct Wall *walls = NULL;
int numWalls = 0;

Flag flag;

CellProperty mazeCells[3][MAZE_WIDTH][MAZE_LENGTH];

//////////////////////////////////////////////////////////////////////////////

// Load stairs
void loadStairs()
{
    FILE *file = fopen("stairs.txt", "r");
    if (!file)
    {
        perror("Error opening stairs.txt");
        exit(1);
    }

    int capacity = 10;
    int count = 0;
    stairs = malloc(capacity * sizeof(struct Stair));
    if (!stairs)
    {
        perror("Memory allocation failed");
        exit(1);
    }

    while (fscanf(file, " [%d , %d , %d , %d , %d , %d] ",
                  &stairs[count].startPosition.floor,
                  &stairs[count].startPosition.width,
                  &stairs[count].startPosition.length,
                  &stairs[count].endPosition.floor,
                  &stairs[count].endPosition.width,
                  &stairs[count].endPosition.length) == 6)
    {
        count++;
        if (count >= capacity)
        {
            capacity *= 2;
            stairs = realloc(stairs, capacity * sizeof(struct Stair));
            if (!stairs)
            {
                perror("Memory reallocation failed");
                exit(1);
            }
        }
    }

    fclose(file);
    numStairs = count;
}


// Load poles
void loadPoles()
{
    FILE *file = fopen("poles.txt", "r");
    if (!file)
    {
        perror("Error opening poles.txt");
        exit(1);
    }

    int capacity = 10;
    int count = 0;
    poles = malloc(capacity * sizeof(struct Pole));
    if (!poles)
    {
        perror("Memory allocation failed");
        exit(1);
    }

    while (fscanf(file, " [%d , %d , %d , %d] ",
                  &poles[count].endFloor,
                  &poles[count].startFloor,
                  &poles[count].width,
                  &poles[count].length) == 4)
    {
        count++;
        if (count >= capacity)
        {
            capacity *= 2;
            poles = realloc(poles, capacity * sizeof(struct Pole));
            if (!poles)
            {
                perror("Memory reallocation failed");
                exit(1);
            }
        }
    }

    fclose(file);
    numPoles = count;
}



// Load walls
void loadWalls()
{
    FILE *file = fopen("walls.txt", "r");
    if (!file)
    {
        perror("Error opening walls.txt");
        exit(1);
    }

    int capacity = 10;
    int count = 0;
    walls = malloc(capacity * sizeof(struct Wall));
    if (!walls)
    {
        perror("Memory allocation failed");
        exit(1);
    }

    while (fscanf(file, " [%d , %d , %d , %d , %d] ",
                  &walls[count].floor,
                  &walls[count].startWidth,
                  &walls[count].startLength,
                  &walls[count].endWidth,
                  &walls[count].endLength) == 5)
    {
        // Stop if wall is diagonal
        if (walls[count].startWidth != walls[count].endWidth &&
            walls[count].startLength != walls[count].endLength)
        {
            fprintf(stderr, "Error: Diagonal walls are not allowed! Wall at floor %d from (%d,%d) to (%d,%d)\n",
                    walls[count].floor,
                    walls[count].startWidth, walls[count].startLength,
                    walls[count].endWidth, walls[count].endLength);
            fclose(file);
            exit(1);
        }

        count++;
        if (count >= capacity)
        {
            capacity *= 2;
            walls = realloc(walls, capacity * sizeof(struct Wall));
            if (!walls)
            {
                perror("Memory reallocation failed");
                exit(1);
            }
        }
    }

    fclose(file);
    numWalls = count;
}


// Load flag
void loadFlag()
{
    FILE *file = fopen("flag.txt", "r");
    if (!file)
    {
        perror("Error opening flag.txt");
        exit(1);
    }

    if (fscanf(file, " [%d , %d , %d] ", &flag.flag_position.floor, &flag.flag_position.width, &flag.flag_position.length) != 3)
    {
        fprintf(stderr, "Error: invalid flag format in flag.txt\n");
        fclose(file);
        exit(1);
    }

    fclose(file);
}


// Get seed
int getSeed()
{
    FILE *file;
    unsigned int seed;

    file = fopen("seed.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    fscanf(file, "%u", &seed);
    fclose(file);

    return seed;
}



// Initialize players
void initialize_players(){
    //Player A
    players[0].name = 'A';
    players[0].position = (Position){0,6,12};
    players[0].direction = NORTH;
    players[0].in_maze = false;
    players[0].throwCount = 0;
    players[0].movementPoints = 100;
    players[0].poison_turns = 0;
    players[0].isDisoriented = false;
    players[0].disorientation_turns = 0;
    players[0].isTriggered = false;
    players[0].isHappy = false;


    //Player B
    players[1].name = 'B';
    players[1].position = (Position){0,9,8};
    players[1].direction = WEST;
    players[1].in_maze = false;
    players[1].throwCount = 0;
    players[1].movementPoints = 100;
    players[1].poison_turns = 0;
    players[1].isDisoriented = false;
    players[1].disorientation_turns = 0;
    players[1].isTriggered = false;
    players[1].isHappy = false;

    //Player C
    players[2].name = 'C';
    players[2].position = (Position){0,9,16};
    players[2].direction = EAST;
    players[2].in_maze = false;
    players[2].throwCount = 0;
    players[2].movementPoints = 100;
    players[2].poison_turns = 0;
    players[2].isDisoriented = false;
    players[2].disorientation_turns = 0;
    players[2].isTriggered = false;
    players[2].isHappy = false;

}


//Update the current player id
void updateCurrentPlayer(){
    currentPlayer = (currentPlayer + 1) % MAX_PLAYERS;
}

//move A,B and C players to the maze and continue the game
void movePlayers(){
    while (!game_over){
        round_num++;

        printf("\n==================== ROUND %d ====================\n\n" , round_num);
        print_player_details();

        //Change stairs direction(up and down)
        if(round_num % 5 == 0){
            change_stair_direction();
        }

        for(int i = 0 ; i < MAX_PLAYERS ; i++){
            //get the current playe id
            currentPlayer = i;

            printf("\n");

            // Check if player is incapacitated by food poisoning
            if (players[currentPlayer].poison_turns > 0) {
                printf("Player %c is still food poisoned and misses the turn.\n", players[currentPlayer].name);
                players[currentPlayer].poison_turns--;
                if (players[currentPlayer].poison_turns == 0) {
                    printf("Player %c is now fit to proceed from the food poisoning episode and now placed on a random cell and the effects take place.\n", players[currentPlayer].name);
                    transport_to_bawana(currentPlayer);
                }
                continue;
            }


            //check the player status
            if(players[currentPlayer].in_maze){
                makeMove();
            }
            else{
                sendto_starting_point(currentPlayer);
            }

            if (game_over) {
                break;
            }
        }
    }
}


// First move to the starting point
void sendto_starting_point(short player_id){
    //generate random number
    movementDice = role_dice_movement();
    if(movementDice == 6){
        players[player_id].in_maze = true;
        enter_maze(player_id);
    }
    else{
        printf("Player %c is at the starting area and rolls %d on the movement dice cannot enter the maze.\n", players[player_id].name, movementDice);
    }
}


void enter_maze(short player_id){
    switch (player_id)
    {
    case 0:
        players[0].position = (Position){0,5,12};
        break;
    case 1:
        players[1].position = (Position){0,9,7};
        break;
    case 2:
        players[2].position = (Position){0,9,17};
        break;
    default:
        break;
    }

    printf("Player %c is at the starting area and rolls 6 on the movement dice and is placed on [%d, %d, %d] of the maze.\n"
        , players[player_id].name , players[player_id].position.floor , players[player_id].position.width , players[player_id].position.length);
}

//Updates a player’s position when they move through the maze
void makeMove(){
    //increas throw count of the player
    players[currentPlayer].throwCount ++;

    direction_changed_this_turn = false;

    //Limit player movement points to 250
    if(players[currentPlayer].movementPoints >= 250){
        players[currentPlayer].movementPoints = 250;
    }

    // Check disorientation
    if (players[currentPlayer].isDisoriented && players[currentPlayer].disorientation_turns > 0) {
        players[currentPlayer].disorientation_turns--;
        players[currentPlayer].direction = (Direction)(rand() % 4 + 1);
        printf("Player %c rolls and %d on the movement dice and is disoriented and move in the %s and moves %d cells and is placed at the [%d, %d, %d].\n",
               players[currentPlayer].name, movementDice, (players[currentPlayer].direction == NORTH ? "North" : players[currentPlayer].direction == EAST ? "East" : players[currentPlayer].direction == SOUTH ? "South" : "West"), movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
    }
    else if (players[currentPlayer].isDisoriented && players[currentPlayer].disorientation_turns == 0) {
        players[currentPlayer].isDisoriented = false;
        printf("Player %c has recovered from disorientation.\n", players[currentPlayer].name);
    }

    //Check if direction is changing
    if(!players[currentPlayer].isDisoriented && players[currentPlayer].throwCount % 4 == 0){
        update_direction();

        direction_changed_this_turn = true;
    }

    movementDice = role_dice_movement();
    int steps_to_move = movementDice;

    //Moving when the player triggered
    if (players[currentPlayer].isTriggered) {
        steps_to_move *= 2;
        printf("Player %c is triggered and rolls and %d on the movement dice and move in the %s and moves %d cells and is placed at the [%d, %d, %d].\n",
           players[currentPlayer].name, movementDice, (players[currentPlayer].direction == NORTH ? "North" : players[currentPlayer].direction == EAST ? "East" : players[currentPlayer].direction == SOUTH ? "South" : "West"), steps_to_move, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
    }

    // Move based on their direction
    switch (players[currentPlayer].direction)
    {
    case 1:
        moveNorth(steps_to_move);
        break;
    case 2:
        moveEast(steps_to_move);
        break;
    case 3:
        moveSouth(steps_to_move);
        break;
    case 4:
        moveWest(steps_to_move);
        break;
    default:
        break;
    }

    // Check for win condition
    if (check_win_condition()) {
        game_over = true;
    }

    // Check for movement points and if the MP <=0 the player move to the Bavana
    if (players[currentPlayer].movementPoints <= 0) {
        printf("Player %c movement points are depleted and requires replenishment. Transporting to Bawana.\n", players[currentPlayer].name);
        transport_to_bawana(currentPlayer);
    }
}

//Players move to North side
void moveNorth(short steps_to_move){
    short curW = players[currentPlayer].position.width;
    short curL = players[currentPlayer].position.length;
    short curF = players[currentPlayer].position.floor;
    short original_pos_W = curW;

    for (int i = 1; i <= steps_to_move; i++) {
        short nextW = players[currentPlayer].position.width - 1;
        
        // Check if moving out of bounds or into a wall
        if (nextW < 0) {
            printf("Player %c tried to move out of the maze to the North. Player remains at [%d, %d, %d]\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);

            return;
        }

        if (isWall(players[currentPlayer].position.width, players[currentPlayer].position.length, nextW, players[currentPlayer].position.length, curF)) {
            printf("Player %c is blocked by a wall and cannot move in the North. Player remains at [%d, %d, %d] and loses 2 movement points.\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
            players[currentPlayer].movementPoints -= 2;
            return;
        }

        // Move the player
        players[currentPlayer].position.width = nextW;
        int cost = mazeCells[curF][nextW][curL].consumable_value;
        players[currentPlayer].movementPoints -= cost;

        printf("Player %c moved [%d, %d, %d] cell that cost %d movement points and is left with %d and is moving in the %s.\n",
               players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length, cost, players[currentPlayer].movementPoints, "North");

        // Check for stairs or poles
        if (isStair(players[currentPlayer].position.width, curL, curF)) {
            handle_stair_or_pole(curF, players[currentPlayer].position.width, curL, steps_to_move, i);
            return;
        }
        if (isPole(players[currentPlayer].position.width, curL, curF)) {
            handle_stair_or_pole(curF, players[currentPlayer].position.width, curL, steps_to_move, i);
            return;
        }

        //Normal move
        if(direction_changed_this_turn){
            printf("Player %c rolls and %d on the movement dice and changes direction to North and moves %d cells and is now at [%d , %d , %d ]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
        }

        else{
            printf("Player %c rolls and %d on the movement dice and moves North by %d cells and is now at [%d , %d , %d]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length );
        }
    }

    apply_cell_effects();
    isCapture();
}


//Players move to East side
void moveEast(short steps_to_move){
    short curW = players[currentPlayer].position.width;
    short curL = players[currentPlayer].position.length;
    short curF = players[currentPlayer].position.floor;
    
    for (int i = 1; i <= steps_to_move; i++) {
        short nextL = players[currentPlayer].position.length + 1;

        if (nextL >= MAZE_LENGTH) {
            printf("Player %c tried to move out of the maze to the East. Player remains at [%d, %d, %d]\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
            
            return;
        }

        if (isWall(curW, players[currentPlayer].position.length, curW, nextL, curF)) {
            printf("Player %c is blocked by a wall and cannot move in the East. Player remains at [%d, %d, %d] and loses 2 movement points.\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
            players[currentPlayer].movementPoints -= 2;
            return;
        }

        players[currentPlayer].position.length = nextL;
        int cost = mazeCells[curF][curW][nextL].consumable_value;
        players[currentPlayer].movementPoints -= cost;

        printf("Player %c moved [%d, %d, %d] cell that cost %d movement points and is left with %d and is moving in the %s.\n",
               players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length, cost, players[currentPlayer].movementPoints, "East");

        if (isStair(curW, players[currentPlayer].position.length, curF)) {
            handle_stair_or_pole(curF, curW, players[currentPlayer].position.length, steps_to_move, i);
            return;
        }
        if (isPole(curW, players[currentPlayer].position.length, curF)) {
            handle_stair_or_pole(curF, curW, players[currentPlayer].position.length, steps_to_move, i);
            return;
        }

        //Normal move
        if(direction_changed_this_turn){
            printf("Player %c rolls and %d on the movement dice and changes direction to East and moves %d cells and is now at [%d , %d , %d ]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
        }

        else{
            printf("Player %c rolls and %d on the movement dice and moves East by %d cells and is now at [%d , %d , %d]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length );
        }
    }
    
    apply_cell_effects();
    isCapture();
}


//Players move to South side
void moveSouth(short steps_to_move){
    short curW = players[currentPlayer].position.width;
    short curL = players[currentPlayer].position.length;
    short curF = players[currentPlayer].position.floor;
    
    for (int i = 1; i <= steps_to_move; i++) {
        short nextW = players[currentPlayer].position.width + 1;

        if (nextW >= MAZE_WIDTH) {
            printf("Player %c tried to move out of the maze to the South. Player remains at [%d, %d, %d]\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);

            return;
        }
        
        if (isWall(players[currentPlayer].position.width, curL, nextW, curL, curF)) {
            printf("Player %c is blocked by a wall and cannot move in the South. Player remains at [%d, %d, %d] and loses 2 movement points.\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
            players[currentPlayer].movementPoints -= 2;
            return;
        }

        players[currentPlayer].position.width = nextW;
        int cost = mazeCells[curF][nextW][curL].consumable_value;
        players[currentPlayer].movementPoints -= cost;

        printf("Player %c moved [%d, %d, %d] cell that cost %d movement points and is left with %d and is moving in the %s.\n",
               players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length, cost, players[currentPlayer].movementPoints, "South");

        if (isStair(players[currentPlayer].position.width, curL, curF)) {
            handle_stair_or_pole(curF, players[currentPlayer].position.width, curL, steps_to_move, i);
            return;
        }
        if (isPole(players[currentPlayer].position.width, curL, curF)) {
            handle_stair_or_pole(curF, players[currentPlayer].position.width, curL, steps_to_move, i);
            return;
        }

        //Normal move
        if(direction_changed_this_turn){
            printf("Player %c rolls and %d on the movement dice and changes direction to South and moves %d cells and is now at [%d , %d , %d ]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
        }

        else{
            printf("Player %c rolls and %d on the movement dice and moves South by %d cells and is now at [%d , %d , %d]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length );
        }        

    }
    
    apply_cell_effects();
    isCapture();
}

//Players move to West side
void moveWest(short steps_to_move){
    short curW = players[currentPlayer].position.width;
    short curL = players[currentPlayer].position.length;
    short curF = players[currentPlayer].position.floor;
    
    for (int i = 1; i <= steps_to_move; i++) {
        short nextL = players[currentPlayer].position.length - 1;
        
        if (nextL < 0) {
            printf("Player %c tried to move out of the maze to the West. Player remains at [%d, %d, %d]\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);

            return;
        }

        if (isWall(curW, players[currentPlayer].position.length, curW, nextL, curF)) {
            printf("Player %c is blocked by a wall and cannot move in the West. Player remains at [%d, %d, %d] and loses 2 movement points.\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
            players[currentPlayer].movementPoints -= 2;
            return;
        }
    
        players[currentPlayer].position.length = nextL;
        int cost = mazeCells[curF][curW][nextL].consumable_value;
        players[currentPlayer].movementPoints -= cost;

        printf("Player %c moved [%d, %d, %d] cell that cost %d movement points and is left with %d and is moving in the %s.\n",
               players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length, cost, players[currentPlayer].movementPoints, "West");

        if (isStair(curW, players[currentPlayer].position.length, curF)) {
            handle_stair_or_pole(curF, curW, players[currentPlayer].position.length, steps_to_move, i);
            return;
        }
        if (isPole(curW, players[currentPlayer].position.length, curF)) {
            handle_stair_or_pole(curF, curW, players[currentPlayer].position.length, steps_to_move, i);
            return;
        }

        //Normal move
        if(direction_changed_this_turn){
            printf("Player %c rolls and %d on the movement dice and changes direction to West and moves %d cells and is now at [%d , %d , %d ]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
        }

        else{
            printf("Player %c rolls and %d on the movement dice and moves West by %d cells and is now at [%d , %d , %d]\n",
                players[currentPlayer].name, movementDice, movementDice, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length );
        }

    }
    
    apply_cell_effects();
    isCapture();
}

void handle_stair_or_pole(short floor, short width, short length, short original_steps, short steps_moved) {
    // Save remaining steps
    short remaining_steps = original_steps - steps_moved;

    // Move to stair/pole position
    players[currentPlayer].position.floor = floor;
    players[currentPlayer].position.width = width;
    players[currentPlayer].position.length = length;
    
    int pole_index = -1;
    for(int i = 0; i < numPoles; i++) {
        if(poles[i].width == width && poles[i].length == length) {
            pole_index = i;
            break;
        }
    }

    int stair_index = -1;
    for(int i = 0; i < numStairs; i++) {
        if(stairs[i].startPosition.width == width && stairs[i].startPosition.length == length) {
            stair_index = i;
            break;
        }
    }

    if (pole_index != -1) {
        land_on_pole(pole_index);
    } else if (stair_index != -1) {
        land_on_stair(stair_index);
    }

    // Continue movement from new position with remaining steps
    movementDice = remaining_steps;
    if (movementDice > 0) {
        makeMove();
    }
}


// Check walls
bool isWall(short curW, short curL, short nextW, short nextL, short floor) {
    for (short count = 0; count < numWalls; count++) {
        if (walls[count].floor != floor) continue;

        if (walls[count].startWidth == walls[count].endWidth) { // Vertical Wall
            int wall_width = walls[count].startWidth;
            int minL = (walls[count].startLength < walls[count].endLength) ? walls[count].startLength : walls[count].endLength;
            int maxL = (walls[count].startLength > walls[count].endLength) ? walls[count].startLength : walls[count].endLength;
            if (curW == wall_width && nextW == wall_width && curL >= minL && curL < maxL && nextL > curL) {
                return true;
            }
        }
        if (walls[count].startLength == walls[count].endLength) { // Horizontal Wall
            int wall_length = walls[count].startLength;
            int minW = (walls[count].startWidth < walls[count].endWidth) ? walls[count].startWidth : walls[count].endWidth;
            int maxW = (walls[count].startWidth > walls[count].endWidth) ? walls[count].startWidth : walls[count].endWidth;
            if (curL == wall_length && nextL == wall_length && curW >= minW && curW < maxW && nextW > curW) {
                return true;
            }
        }
    }
    return false;
}


// Check pole
bool isPole(short width, short length, short floor) {
    for(short count = 0; count < numPoles; count++ ){
        if(poles[count].startFloor >= floor && poles[count].endFloor <= floor &&
           width == poles[count].width && length == poles[count].length){
            return true;
        }
    }
    return false;
}

// Check stairs
bool isStair(short width, short length, short floor) {
    for(short count = 0; count < numStairs; count++ ){
        if(floor == stairs[count].startPosition.floor && width == stairs[count].startPosition.width && length == stairs[count].startPosition.length){
            return true;
        }
    }
    return false;
}

// Calculate Manhattan distance between two positions
int calculate_manhattan_distance(Position pos1, Position pos2) {
    return abs(pos1.width - pos2.width) + abs(pos1.length - pos2.length) + abs(pos1.floor - pos2.floor);
}

// Find closest stair to flag when multiple stairs exist at same position
int find_closest_stair_to_flag(short width, short length, short floor) {
    int closest_stair = -1;
    int min_distance = INT_MAX;
    int stair_count = 0;
    
    // First, count how many stairs are at this position
    for(int i = 0; i < numStairs; i++) {
        if(stairs[i].startPosition.width == width && 
           stairs[i].startPosition.length == length && 
           stairs[i].startPosition.floor == floor) {
            stair_count++;
        }
    }
    
    // If only one stair, return it directly
    if(stair_count <= 1) {
        for(int i = 0; i < numStairs; i++) {
            if(stairs[i].startPosition.width == width && 
               stairs[i].startPosition.length == length && 
               stairs[i].startPosition.floor == floor) {
                return i;
            }
        }
        return -1;
    }
    
    // Multiple stairs found, find closest to flag using Manhattan distance
    printf("Multiple stairs found at position [%d, %d, %d]. Selecting closest to flag using Manhattan distance.\n", 
           floor, width, length);
    
    for(int i = 0; i < numStairs; i++) {
        if(stairs[i].startPosition.width == width && 
           stairs[i].startPosition.length == length && 
           stairs[i].startPosition.floor == floor) {
            
            int distance = calculate_manhattan_distance(stairs[i].endPosition, flag.flag_position);
            printf("Stair %d leads to [%d, %d, %d], distance to flag: %d\n", 
                   i, stairs[i].endPosition.floor, stairs[i].endPosition.width, 
                   stairs[i].endPosition.length, distance);
            
            if(distance < min_distance) {
                min_distance = distance;
                closest_stair = i;
            } else if(distance == min_distance) {
                // In case of tie, randomly choose between them
                if(rand() % 2 == 0) {
                    closest_stair = i;
                }
                printf("Distance tie detected. Random selection applied.\n");
            }
        }
    }
    
    if(closest_stair != -1) {
        printf("Selected stair %d with distance %d to flag.\n", closest_stair, min_distance);
    }
    
    return closest_stair;
}

void land_on_pole(short pole_index) {
    printf("Player %c lands on [%d, %d, %d] which is a pole cell.", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
    players[currentPlayer].position.floor = poles[pole_index].endFloor;
    printf("Player %c slides down and now placed at [%d, %d, %d] in floor %d.\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length, players[currentPlayer].position.floor);
}

void land_on_stair(short stair_index) {
    printf("Player %c lands on [%d, %d, %d] which is a stair cell.", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length);
    players[currentPlayer].position.floor = stairs[stair_index].endPosition.floor;
    players[currentPlayer].position.width = stairs[stair_index].endPosition.width;
    players[currentPlayer].position.length = stairs[stair_index].endPosition.length;
    printf("Player %c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n", players[currentPlayer].name, players[currentPlayer].position.floor, players[currentPlayer].position.width, players[currentPlayer].position.length, players[currentPlayer].position.floor);
}


// Check the player chapture a opponent player
bool isCapture(){
    for(short i = 0 ; i < MAX_PLAYERS ; i++){
        if(i != currentPlayer && 
            players[currentPlayer].position.floor == players[i].position.floor && 
            players[currentPlayer].position.width == players[i].position.width && 
            players[currentPlayer].position.length == players[i].position.length)
            {
                printf("Player %c captured by Player %c. Player %c moved to the starting cell in the starting area.\n" , players[i].name , players[currentPlayer].name, players[i].name);
                //Captured player moved to the starting point
                switch (i)
                {
                case 0:
                    players[0].position = (Position){0,6,12};
                    players[0].in_maze = false;
                    break;
                case 1:
                    players[1].position = (Position){0,9,8};
                    players[1].in_maze = false;
                    break;
                case 2:
                    players[2].position = (Position){0,9,16};
                    players[2].in_maze = false;
                    break;
                default:
                    break;
                }
            return true;       
        }
    }
    return false;
}

// Check win condition
bool check_win_condition() {
    if (players[currentPlayer].position.floor == flag.flag_position.floor &&
        players[currentPlayer].position.width == flag.flag_position.width &&
        players[currentPlayer].position.length == flag.flag_position.length) {
        printf("\nPlayer %c has captured the flag!!! The game is over.\n", players[currentPlayer].name);
        game_over = true;
        return true;
    }
    return false;
}


//Role the movement dice
int role_dice_movement(){
    return (rand() % 6) + 1;
}

//Role the direction dice
void update_direction(){
    directionDice = role_dice_direction();

    if(directionDice != -1){
        players[currentPlayer].direction = (Direction)directionDice;
    }
}

// Role the direction dice
int role_dice_direction() {
    int roll = rand() % 6 + 1;
    switch (roll) {
        case 1:
        case 6:
            return -1; // Empty face
        case 2:
            return NORTH;
        case 3:
            return EAST;
        case 4:
            return SOUTH;
        case 5:
            return WEST;
        default:
            return -1;
    }
}


//Change stairs direction(up and down)
void change_stair_direction(){
    short temp_floor;
    short temp_width;
    short temp_length;

    for(int count = 0 ; count < numStairs ; count++){
        //Doing changes randomly
        if((rand() % 2) == 0){
            temp_floor = stairs[count].startPosition.floor;
            temp_width = stairs[count].startPosition.width;
            temp_length = stairs[count].startPosition.length;

            stairs[count].startPosition.floor = stairs[count].endPosition.floor;
            stairs[count].startPosition.width = stairs[count].endPosition.width;
            stairs[count].startPosition.length = stairs[count].endPosition.length;
            
            stairs[count].endPosition.floor = temp_floor;
            stairs[count].endPosition.width = temp_width;
            stairs[count].endPosition.length = temp_length;
        }
    }
    printf("Stairs directions have been randomly changed.\n");
}

void transport_to_bawana(int player_id) {
    players[player_id].in_maze = false;
    players[player_id].movementPoints = 0;
    players[player_id].isDisoriented = false;
    players[player_id].isTriggered = false;
    players[player_id].isHappy = false;
    players[player_id].poison_turns = 0;

    printf("Player %c is transported to Bawana due to depleted movement points.\n", players[player_id].name);
    enter_bawana_effect(player_id);
}

void enter_bawana_effect(int player_id) {
    BawanaEffect effect = get_random_bawana_effect();
    printf("Player %c is placed on a %s cell and effects take place.\n", players[player_id].name,
           (effect == FOOD_POISONING) ? "Food Poisoning" :
           (effect == DISORIENTED) ? "Disoriented" :
           (effect == TRIGGERED) ? "Triggered" :
           (effect == HAPPY) ? "Happy" : "Other");

    switch (effect) {
        case FOOD_POISONING:
            printf("Player %c eats from Bawana and has a bad case of food poisoning. Will need three rounds to recover.\n", players[player_id].name);
            players[player_id].poison_turns = 3;
            break;
        case DISORIENTED:
            printf("Player %c eats from Bawana and is disoriented and is placed at the entrance of Bawana with 50 movement points.\n", players[player_id].name);
            players[player_id].movementPoints = 50;
            players[player_id].isDisoriented = true;
            players[player_id].disorientation_turns = 4;
            break;
        case TRIGGERED:
            printf("Player %c eats from Bawana and is triggered due to bad quality of food.\n", players[player_id].name);
            printf("Player %c is placed at the entrance of Bawana with 50 movement points.\n", players[player_id].name);
            players[player_id].movementPoints = 50;
            players[player_id].isTriggered = true;
            break;
        case HAPPY:
            printf("Player %c eats from Bawana and is happy. Player %c is placed at the entrance of Bawana with 200 movement points.\n", players[player_id].name, players[player_id].name);
            players[player_id].movementPoints = 200;
            players[player_id].isHappy = true;
            break;
        case RANDOM_POINTS:
            players[player_id].movementPoints += (rand() % 91) + 10;
            printf("Player %c eats from Bawana and earns %d movement points and is placed at the [%d, %d, %d].\n", players[player_id].name, players[player_id].movementPoints, players[player_id].position.floor, players[player_id].position.width, players[player_id].position.length);
            break;
    }

    players[player_id].position = (Position){0, 9, 19};
}


BawanaEffect get_random_bawana_effect() {
    int roll = rand() % 12; // 12 cells in Bawana
    if (roll < 2) return FOOD_POISONING;
    if (roll < 4) return DISORIENTED;
    if (roll < 6) return TRIGGERED;
    if (roll < 8) return HAPPY;
    return RANDOM_POINTS;
}

void initialize_maze_properties() {
    // Implement Rule 10 to randomize cell properties.
    int total_cells = 3 * MAZE_WIDTH * MAZE_LENGTH;
    int consumable_zero_cells = total_cells * 0.25;
    int consumable_value_cells = total_cells * 0.35;
    int bonus_1_2_cells = total_cells * 0.25;
    int bonus_3_5_cells = total_cells * 0.10;
    int multiplier_cells = total_cells * 0.05;

    // A more complete implementation would shuffle all cells to ensure distribution
    // For simplicity, this is a basic distribution
    int count = 0;
    for (int f = 0; f < 3; f++) {
        for (int w = 0; w < MAZE_WIDTH; w++) {
            for (int l = 0; l < MAZE_LENGTH; l++) {
                if (count < consumable_zero_cells) {
                    mazeCells[f][w][l].consumable_value = 0;
                } else if (count < consumable_zero_cells + consumable_value_cells) {
                    mazeCells[f][w][l].consumable_value = (rand() % 4) + 1;
                } else if (count < consumable_zero_cells + consumable_value_cells + bonus_1_2_cells) {
                    mazeCells[f][w][l].bonus_value = (rand() % 2) + 1;
                } else if (count < consumable_zero_cells + consumable_value_cells + bonus_1_2_cells + bonus_3_5_cells) {
                    mazeCells[f][w][l].bonus_value = (rand() % 3) + 3;
                } else {
                    mazeCells[f][w][l].multiplier = (rand() % 2) + 2;
                }
                count++;
            }
        }
    }
}

void apply_cell_effects() {
    Position pos = players[currentPlayer].position;
    CellProperty cell = mazeCells[pos.floor][pos.width][pos.length];

    if (cell.consumable_value > 0) {
        players[currentPlayer].movementPoints -= cell.consumable_value;
    }
    if (cell.bonus_value > 0) {
        players[currentPlayer].movementPoints += cell.bonus_value;
    }
    if (cell.multiplier > 0) {
        players[currentPlayer].movementPoints *= cell.multiplier;
    }
}

void print_player_details() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (i == 0) {
            printf(RED);
        } else if (i == 1) {
            printf(GREEN);
        } else {
            printf(BLUE);
        }

        printf("Player %c Details:\n", players[i].name);
        printf("  - Position: [%d, %d, %d]\n", players[i].position.floor, players[i].position.width, players[i].position.length);
        printf("  - In Maze: %s\n", players[i].in_maze ? "Yes" : "No");
        printf("  - Movement Points: %d\n", players[i].movementPoints);
        printf("  - Poison Turns: %d\n", players[i].poison_turns);
        printf("  - Disoriented: %s\n", players[i].isDisoriented ? "Yes" : "No");
        printf("  - Triggered: %s\n", players[i].isTriggered ? "Yes" : "No");
        printf("  - Happy: %s\n", players[i].isHappy ? "Yes" : "No");
        printf(RESET);
    }
    printf("\n\n");
}

void north_bound() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        northBoundCell[i] = players[i].position.width;
    }
}

void east_bound() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        eastBoundCell[i] = players[i].position.length;
    }
}

void south_bound() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        southBoundCell[i] = players[i].position.width;
    }
}

void west_bound() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        westBoundCell[i] = players[i].position.length;
    }
}


//Control the game
void play(){

    loadStairs();
    loadPoles();
    loadWalls();
    loadFlag();
    initialize_players();
    north_bound();
    east_bound();
    south_bound();
    west_bound();

    movePlayers();

    // Free memory
    free(stairs);
    free(walls);
    free(poles);

}