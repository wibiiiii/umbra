#include <stdio.h>

#include "map.h"
#include  "ui.h"

int main(void) {
    struct Location location;
    generate_location(&location,7);
    draw_location(&location);
    return 0;
}