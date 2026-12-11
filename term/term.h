#pragma once
#include <cstdint>
#include <termios.h>
#include <string>
#include <vector>

enum Key{
	KEY_MIN = 32,
	KEY_UP = 65,
	KEY_DOWN = 66,
	KEY_RIGHT = 67,
	KEY_LEFT = 68,
	KEY_BACKSPACE = 127,
	KEY_TAB = 9,
	ENTER = 10,
	ESC = 27
};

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

    void end();
	void clear();
	void get_center(int& rows, int& columns);
	void get_sizes(int& width, int& height);
    void clear_buffer();
    void set_pixel(int column, int row);
    void render();
};
