#include "term/term.h"
#include <iostream>

void translate(Terminal& term, float x, float y) {  // Move (0, 0) to the center and normalize coordinates
    int translated_x = (term.width-1) * (x + 1) /2;
    int translated_y = (term.height-1) * (1 - y) /2;
    term.set_pixel(translated_x, translated_y);
}

int main() {
    Terminal term;

    int center_y;
    int center_x; 
    term.get_center(center_x, center_y);

    size_t fps = 0;
    int i = 0;

    translate(term, 0, 0);
    term.render();
    std::cin.get();

    return 0;
}
