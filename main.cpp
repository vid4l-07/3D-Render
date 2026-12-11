#include <iostream>
#include "term/term.h"

int main() {
    Terminal term;

    int y;
    int x; 
    term.get_center(x, y);

    term.set_pixel(0, 0);
    term.render();
    std::cin.get();

    return 0;
}
