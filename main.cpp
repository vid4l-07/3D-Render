#include "term/term.h"

void scale(Terminal& term, float& x, float& y) {       // Move (0, 0) to the center and normalize coordinates
    x = int((term.width-1) * (x + 1) /2);    // Substract 1 to include the last column
    y = int((term.height-1) * (1 - y) /2);
}

void connect(Terminal& term, float x0, float y0, float z0, float x1, float y1, float z1) {  // Bresenham algorithm
    x0 = x0 / z0;
    y0 = y0 / z0;
    x1 = x1 / z1;
    y1 = y1 / z1;
    scale(term, x0, y0);
    scale(term, x1, y1);

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int error = dx - dy;

    while (true) {
        term.set_pixel(x0,y0);
        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * error;

        if (e2 > -dy) {
            error -= dy;
            x0 += sx;
        }

        if (e2 < dx) {
            error += dx;
            y0 += sy;
        }
    }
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

    while (true) {
        if (term.read_char() == 'q') {
            break;
        }
        if (fps % 60 == 0) {
            connect(term, -0.5,  0.5, 2,   0.5,  0.5, 2);
            connect(term,  0.5,  0.5, 2,   0.5, -0.5, 2);
            connect(term,  0.5, -0.5, 2,  -0.5, -0.5, 2);
            connect(term, -0.5, -0.5, 2,  -0.5,  0.5, 2);

            connect(term, -0.5,  0.5, 1,   0.5,  0.5, 1);
            connect(term,  0.5,  0.5, 1,   0.5, -0.5, 1);
            connect(term,  0.5, -0.5, 1,  -0.5, -0.5, 1);
            connect(term, -0.5, -0.5, 1,  -0.5,  0.5, 1);

            connect(term, -0.5,  0.5, 1,  -0.5,  0.5, 2);
            connect(term,  0.5,  0.5, 1,   0.5,  0.5, 2);
            connect(term,  0.5, -0.5, 1,   0.5, -0.5, 2);
            connect(term, -0.5, -0.5, 1,  -0.5, -0.5, 2);
        }
        term.render();
    }


    return 0;
}
