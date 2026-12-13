#include "term/term.h"

void scale(Terminal& term, float& x, float& y) {     // Move (0, 0) to the center and normalize coordinates
    int translated_x = (term.width-1) * (x + 1) /2;    // Substract 1 to include the last column
    int translated_y = (term.height-1) * (1 - y) /2;
}

void draw_2d(Terminal& term, float x, float y) {
    scale(term, x, y);
    term.set_pixel(x, y);
}

void draw_3d(Terminal& term, float x, float y, float z) {
    if (z == 0) { return; }
    x = x/z;
    y = y/z;
    draw_2d(term, x, y);
}

int main() {
    Terminal term;

    int center_y;
    int center_x; 
    term.get_center(center_x, center_y);
    size_t fps = 0;
    float i = 0;

    while (true) {
        if (term.read_char() == 'q') {
            break;
        }
        if (fps % 60 == 0) {
            draw_3d(term, 0.1, 0.1, i);
            i += 0.1;
        }
        term.render();
    }


    return 0;
}
