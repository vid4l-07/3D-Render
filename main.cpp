#include <iostream>
#include "term/term.h"

int main() {
    Terminal term;

    int row;
    int column; 
    term.get_center(row, column);

    term.draw(2, 3);
    std::cin.get();

    return 0;
}
