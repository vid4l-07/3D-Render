#include <poll.h>
#include <unistd.h>
#include <cstdint>
#include <csignal>
#include <ostream>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <iostream>
#include <algorithm>
#include "term.h"

Terminal::Terminal() {
	termios newt;
	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    disable_ctrl_c();
	std::cout << "\033[?25l";           // hide cursor
	change_screen();
    clear();

    get_sizes(columns, rows);

    height = rows * 3;                  // 3 subcells
    width = columns * 2;                // 2 subcells

    cels_status_buffer.resize(columns * rows, 0);
}

Terminal::~Terminal() {
	end();
}

void Terminal::disable_ctrl_c() {
	signal(SIGINT, SIG_IGN);
}

char Terminal::read_char(){
    pollfd fd;
    fd.fd = STDIN_FILENO;
    fd.events = POLLIN;
    fd.revents = 0;

    if (poll(&fd, 1, 0) > 0) {
        char c;
        if (read(STDIN_FILENO, &c, 1) == 1)
            return c;
    }

    return '\0';
}

void Terminal::change_screen() {
	std::cout << "\033[?1049h";         // alternate screen
}

void Terminal::hide_cursor(){
	std::cout << "\033[?25l";           // hide cursor
}

void Terminal::end(){
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << "\033[?25h";           // show cursor
    std::cout << "\033[?1049l";         // return to previous screen
}

void Terminal::clear(){
	std::cout << "\033[2J";
	std::cout << "\033[?25l";           // hide cursor
}

void Terminal::get_center(int& x, int& y) {
	y = height / 2;               // 3 subcells
	x = width / 2;                          // 2 subcells (width * 2 / 2)
}

void Terminal::get_sizes(int& columns, int& rows) {
	struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    columns = w.ws_col;
    rows = w.ws_row;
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
    if (word == 0) {                    // Space 
        return to_utf8(0x0020);
    } else if (word == 21) {            // Left half block
        return to_utf8(0x258C);
    } else if (word == 42) {            // Right half block
        return to_utf8(0x2590);
    } else if (word == 63) {            // Full block
        return to_utf8(0x2588);
    } else {
        return to_utf8(0x1FB00 + word - 1 - (word > 21) - (word > 42));  
    }
}

void Terminal::clear_buffer() {
    std::fill(cels_status_buffer.begin(), cels_status_buffer.end(), 0);    
}

void Terminal::set_pixel(int x, int y){
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return;
    }
    int real_x = x / 2;
    int subcell_x = (x % 2) + 1;

    int real_y = y / 3;
    int subcell_y = y % 3;
    
    int position = 2 * subcell_y + subcell_x;
    uint8_t word = 1 << (position - 1) ;

    size_t index = real_y * columns + real_x;
    cels_status_buffer[index] |= word;              // Merge new bits while preserving existing ones.
}

void Terminal::render() {
    std::cout << "\033[H";
    for (size_t i = 0; i < cels_status_buffer.size(); i++) {
        std::cout << get_code(cels_status_buffer[i]);
    }
    std::cout << std::flush;
}

