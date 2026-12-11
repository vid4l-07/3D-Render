#include <cstdint>
#include <csignal>
#include <ostream>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <iostream>
#include "term.h"

Terminal::Terminal() {
	termios newt;
	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    disable_ctrl_c();
	std::cout << "\033[?25l"; // hide cursor
	change_screen();
    clear();

    get_sizes(width, height);

    cels_status_buffer.resize(height * width, 0);
}

Terminal::~Terminal() {
	end();
}

void Terminal::disable_ctrl_c() {
	signal(SIGINT, SIG_IGN);
}

void Terminal::change_screen() {
	std::cout << "\033[?1049h"; // alternate screen
}

void Terminal::hide_cursor(){
	std::cout << "\033[?25l"; // hide cursor
}

void Terminal::end(){
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << "\033[?25h"; // show cursor
    std::cout << "\033[?1049l"; // return to previous screen
}

void Terminal::clear(){
	std::cout << "\033[2J";
	std::cout << "\033[?25l"; // hide cursor
}

void Terminal::get_center(int& rows, int& columns) {
	rows = (height * 3) / 2;      // 3 subcells
	columns = width;              // 2 subcells (width * 2 / 2)
}

void Terminal::get_sizes(int& width, int& height) {
	struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    height = w.ws_row;
    width = w.ws_col;
}

std::string Terminal::to_utf8(char32_t c) {
    std::string result;

    if (c <= 0x7F) {
        result += static_cast<char>(c);
    }
    else if (c <= 0x7FF) {
        result += static_cast<char>(0xC0 | (c >> 6));
        result += static_cast<char>(0x80 | (c & 0x3F));
    }
    else if (c <= 0xFFFF) {
        result += static_cast<char>(0xE0 | (c >> 12));
        result += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
        result += static_cast<char>(0x80 | (c & 0x3F));
    }
    else {
        result += static_cast<char>(0xF0 | (c >> 18));
        result += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
        result += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
        result += static_cast<char>(0x80 | (c & 0x3F));
    }

    return result;
}

std::string Terminal::get_code(uint8_t word) {
    if (word == 0) {            // Space 
        return to_utf8(0x0020);
    } else if (word == 21) {    // Left half block
        return to_utf8(0x258C);
    } else if (word == 42) {    // Right half block
        return to_utf8(0x2590);
    } else if (word == 63) {    // Full block
        return to_utf8(0x2588);
    } else {
        return to_utf8(0x1FB00 + word - 1 - (word > 21) - (word > 42));
    }
}

void Terminal::clear_buffer() {
    std::fill(cels_status_buffer.begin(), cels_status_buffer.end(), 0);    
}

void Terminal::set_pixel(int column, int row){
    if (column < 0 || row < 0 || column >= width * 2 || row >= height * 3) {
        return;
    }
    int real_column = column / 2;
    int subcell_x = (column % 2) + 1;

    int real_row = row / 3;
    int subcell_y = row % 3;
    
    int position = 2 * subcell_y + subcell_x;
    uint8_t word = 1 << (position - 1) ;

    size_t index = real_row * width + real_column;
    cels_status_buffer[index] |= word;   // Merge new bits while preserving existing ones.
}

void Terminal::render() {
    for (int i = 0; i < cels_status_buffer.size(); i++) {
        std::cout << get_code(cels_status_buffer[i]);
    }
    std::cout << std::flush;
}

