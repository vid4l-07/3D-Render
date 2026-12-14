#include "term/term.h"
#include <cmath>
#include <chrono>

void scale(Terminal& term, float& x, float& y) {       // Move (0, 0) to the center and normalize coordinates
    x = int((term.width-1) * (x + 1) /2);    // Substract 1 to include the last column
    y = int((term.height-1) * (1 - y) /2);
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

void rotate_x(float& x, float& y, float& z, float angle) {
    float c = cos(angle);
    float s = sin(angle);

    float newy = y * c - z * s;
    float newz = y * s + z * c;

    y = newy;
    z = newz;
}

void rotate_y(float& x, float& y, float& z, float angle) {
    float c = cos(angle);
    float s = sin(angle);

    float newx = x * c + z * s;
    float newz = -x * s + z * c;

    x = newx;
    z = newz;
}

void rotate_z(float& x, float& y, float& z, float angle) {
    float c = cos(angle);
    float s = sin(angle);

    float newx = x * c - y * s;
    float newy = x * s + y * c;

    x = newx;
    y = newy;
}

int main() {
    Terminal term;

    using clock = std::chrono::steady_clock;
    auto last_frame = clock::now();

    const auto frame_duration = std::chrono::milliseconds(30);

    int center_y;
    int center_x; 
    term.get_center(center_x, center_y);
    float x1, y1, z1, x2, y2, z2;
    float angle = 0;

    while (true) {
        if (term.read_char() == 'q') {
            break;
        }
        auto now = clock::now();

        if (now - last_frame < frame_duration)
            continue;
        last_frame = now;


        x1=-0.5; y1=0.5; z1=2; x2=0.5; y2=0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=0.5; y1=0.5; z1=2; x2=0.5; y2=-0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=0.5; y1=-0.5; z1=2; x2=-0.5; y2=-0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=-0.5; y1=-0.5; z1=2; x2=-0.5; y2=0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=-0.5; y1=0.5; z1=1; x2=0.5; y2=0.5; z2=1;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=0.5; y1=0.5; z1=1; x2=0.5; y2=-0.5; z2=1;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=0.5; y1=-0.5; z1=1; x2=-0.5; y2=-0.5; z2=1;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=-0.5; y1=-0.5; z1=1; x2=-0.5; y2=0.5; z2=1;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=-0.5; y1=0.5; z1=1; x2=-0.5; y2=0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=0.5; y1=0.5; z1=1; x2=0.5; y2=0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=0.5; y1=-0.5; z1=1; x2=0.5; y2=-0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);

        x1=-0.5; y1=-0.5; z1=1; x2=-0.5; y2=-0.5; z2=2;
        z1-=1.5; z2-=1.5;
        rotate_y(x1,y1,z1,angle); rotate_y(x2,y2,z2,angle);
        connect(term,x1,y1,z1+1.5,x2,y2,z2+1.5);
        angle += 0.01;
        term.render();
        term.clear_buffer();
    }


    return 0;
}
