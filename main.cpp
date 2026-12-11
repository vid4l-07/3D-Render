#include <iostream>
#include "term/term.h"

int main() {
    Terminal term;

    int row;
    int column; 
    term.get_center(row, column);

    term.set_pixel(column, row);
    term.render();
    std::cin.get();

    return 0;
}
