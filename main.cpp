#include "term/term.h"

int main() {
    Terminal term;

    int center_y;
    int center_x; 
    term.get_center(center_x, center_y);

    size_t fps = 0;
    int i = 0;

    while (true) {
        if (term.read_char() == 'q') {
            break;
        }

        if (fps % 60 == 0){
            term.clear_buffer();
            term.set_pixel(i, 0);
            i++;
        }

        term.render();
        fps ++;
    }


    return 0;
}
