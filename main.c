#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"


int main(void) {
    srand((unsigned int)time(NULL));

    return run_game();
}
