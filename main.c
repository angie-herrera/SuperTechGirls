//compile with "gcc main.c -o marioLetters -lncurses -lm"
//run with "./marioLetters"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <stdbool.h>
#include <math.h>

//declaration of gamestates
typedef enum {
    IDLE, //Removal: may not need idle
    RUNNING,
    JUMPING,
    COLLISION,
    FALL,
    WIN
}GameState;

GameState currentState = IDLE; //starting gamestate

struct enemy{
    int enemyX;
    int enemyY;
    int moveCounterX;
    bool ascend; //Removal:may not need ascend
};

struct star{
    int starX;
    int starY;
    bool collected;
};


int randomizer(char direction, int worldLength);
char spriteChanger(char spriteVal, GameState currentState);
void drawCastle(int screenX);
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]);
void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX);
void drawStars(struct star stars[], int numStars, int cameraX);

char starSprite = '*'; 
char enemiesSprite = 'E'; 
int worldLength = 200; 
int floorHeight = 20;
int worldX = 0; //world X location 
int worldY = 0; //may not need but the world Y loc
char starSprite = '*'; 
char enemiesSprite = 'E'; 

int main (){
    int key; //use for the user input value
    bool quit = false; //use to keep game loop running

    initscr();

    int numEnemies = worldLength/20;
    struct enemy enemies[numEnemies];

    srand(time(NULL));
    worldLength = (rand() % 500) + 300;
    
    //these to change the font colors
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK); //enemy color
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //star color
    init_pair(3, COLOR_GREEN, COLOR_BLACK); 

    for(int e = 0; e < numEnemies; e++){
        enemies[e].enemyX = randomizer('x', worldLength);
        enemies[e].enemyY = randomizer('y', worldLength);
        enemies[e].moveCounterX = randomizer('y', worldLength) - 18;
        enemies[e].ascend = true;
    }
    if(enemies[e].enemyY < floorHeight){
            floor[enemies[e].enemyX] = ' ';
            holes[h] = enemies[e].enemyX;
            h++;
        }
    }
    int numStars = worldLength/100; 
    struct star stars[numStars];

    for(int s = 0; s < numStars; s++){
        stars[s].starX = randomizer('x', worldLength);
        stars[s].starY = randomizer('y', worldLength);
        stars[s].collected = false; 
    }

    //determine gamestates
    while(quit == false){
        //get user's input
        key = getch();

        //mariowin

        //collision and lose states

        //game playing
            //collision checks
            //jump states
            //move camera
            //draw all characters visible
            
    }


    return 0;
}


void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX){
    for(int e = 0; e < numEnemies; e++){
        int screenEnemyX = enemies[e].enemyX - cameraX;
        if(screenEnemyX >= 0 && screenEnemyX < COLS){
            mvprintw(enemies[e].enemyY - 1, screenEnemyX, "(%d,%d)", enemies[e].enemyX, enemies[e].enemyY);
            attron(COLOR_PAIR(1));
            mvaddch(enemies[e].enemyY, screenEnemyX, enemiesSprite); //draw enemies sprites
            attroff(COLOR_PAIR(1));
        }
    }
}

void drawStars(struct star stars[], int numStars, int cameraX){

    for(int s = 0; s <numStars; s++){
        int screenStarX = stars[s].starX - cameraX;
        if(screenStarX >= 0 && screenStarX < COLS && stars[s].collected == false){
            attron(COLOR_PAIR(2));
            mvaddch(stars[s].starY, screenStarX, starSprite); 
            attroff(COLOR_PAIR(2));
        }
    }
    
}

void drawCastle(int screenX){

    mvprintw(floorHeight - 14, screenX, "               |\\");
    mvprintw(floorHeight - 13, screenX,"               |/");
    mvprintw(floorHeight - 12, screenX,"               |");
    mvprintw(floorHeight - 11, screenX,"              / \\");
    mvprintw(floorHeight - 10, screenX,"             /   \\");
    mvprintw(floorHeight - 9, screenX,"            | { } |");
    mvprintw(floorHeight - 8, screenX,"           _|     |_");
    mvprintw(floorHeight - 7, screenX,"          /         \\");
    mvprintw(floorHeight - 6, screenX,"         /     /\\    \\");
    mvprintw(floorHeight - 5, screenX,"         |    |__|   |");
    mvprintw(floorHeight - 4, screenX," |   ____|           |____   |");
    mvprintw(floorHeight - 3, screenX,"/ \\ /       _______       \\ / \\");
    mvprintw(floorHeight - 2, screenX,"| |/       |  | |  |       \\| |");
    mvprintw(floorHeight - 1, screenX,"| |        |  | |  |        | |");
    mvprintw(floorHeight, screenX,"| |________|  | |  |________| |");
}
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]){

    for(int i = 0; i < numStars; i++){
        if(((int)marioX == stars[i].starX) && ((int)marioY == stars[i].starY)){
            stars[i].collected = true;
            return true;
        }
    }

    return false;
}
int randomizer(char direction, int worldLength){
    
    int randVal = 0;

    if (direction == 'x'){
        randVal = (rand() % (worldLength - 20 + 1)) + 20;
    } else {
        randVal = (rand() % 3) + 18; //20-18
    }
    
    return randVal;
}


//need draw classes
//need win/lose classes

