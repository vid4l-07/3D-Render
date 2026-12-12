#pragma once
#include <cstdint>
#include <termios.h>
#include <string>
#include <vector>

// Subcells format
// |1|2|
// |3|4|
// |5|6|

class Terminal { 
	private:
	termios oldt;
    std::vector<uint8_t> cels_status_buffer; 

    void change_screen();
    void hide_cursor();
    void disable_ctrl_c();

    std::string to_utf8(char32_t c);
    std::string get_code(uint8_t word);

    int height;
    int width;

	public:
	Terminal();
	~Terminal();

    char read_char();
    void end();
	void clear();
	void get_center(int& x, int& y);
	void get_sizes(int& width, int& height);
    void clear_buffer();
    void set_pixel(int x, int y);
    void render();
};
