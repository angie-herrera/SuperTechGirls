#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <stdbool.h>
#include <math.h>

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


char starSprite = '*'; 
char enemiesSprite = 'E'; 
int worldLength = 200; 

int main (){

    initscr();

    int numEnemies = worldLength/20;
    struct enemy enemies[numEnemies];

    for(int e = 0; e < numEnemies; e++){
        enemies[e].enemyX = randomizer('x', worldLength);
        enemies[e].enemyY = randomizer('y', worldLength);
        enemies[e].moveCounterX = randomizer('y', worldLength) - 18;
        enemies[e].ascend = true;
    }

    for(int s = 0; s < numStars; s++){
        stars[s].starX = randomizer('x', worldLength);
        stars[s].starY = randomizer('y', worldLength);
        stars[s].collected = false; 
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


    return 0;
}