#include "term/term.h"
#include <cmath>
#include <chrono>
#include <vector>

struct Point {
    float x, y, z;
};

void scale(Terminal& term, float& x, float& y) {       // Move (0, 0) to the center and normalize coordinates
    x = int((term.width-1) * (x + 1) /2);              // Substract 1 to include the last column
    y = int((term.height-1) * (1 - y) /2);
}

void draw_2d(Terminal& term, float x, float y) {
    scale(term, x, y);
    term.set_pixel(x, y);
}

void draw_3d(Terminal& term, const Point& p) {
    if (p.z == 0) { return; }
    float x = p.x/p.z;
    float y = p.y/p.z;
    draw_2d(term, x, y);
}

void connect(Terminal& term, const Point& p0, const Point& p1) {  // Bresenham algorithm
    float x0 = p0.x / p0.z;
    float y0 = p0.y / p0.z;
    float x1 = p1.x / p1.z;
    float y1 = p1.y / p1.z;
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

// Rotate around the origin (0,0)
void rotate_x(Point& p, float angle) {
    float c = cos(angle);
    float s = sin(angle);

    float newy = p.y * c - p.z * s;
    float newz = p.y * s + p.z * c;

    p.y = newy;
    p.z = newz;
}

void rotate_y(Point& p, float angle) {
    float c = cos(angle);
    float s = sin(angle);

    float newx = p.x * c + p.z * s;
    float newz = -p.x * s + p.z * c;

    p.x = newx;
    p.z = newz;
}

void rotate_z(Point& p, float angle) {
    float c = cos(angle);
    float s = sin(angle);

    float newx = p.x * c - p.y * s;
    float newy = p.x * s + p.y * c;

    p.x = newx;
    p.y = newy;
}

Point translate_z(const Point& p, float z) {
    return {p.x,p.y,p.z + z};
}

std::vector<Point> model = {
    {  0.25,  0.25,  0.25},
    { -0.25,  0.25,  0.25},
    { -0.25, -0.25,  0.25},
    {  0.25, -0.25,  0.25},

    {  0.25,  0.25,  -0.25},
    { -0.25,  0.25,  -0.25},
    { -0.25, -0.25,  -0.25},
    {  0.25, -0.25,  -0.25},
};

std::vector<std::vector<size_t>> faces = {
    {0,1,2,3},
    {4,5,6,7},
    {0,4},
    {1,5},
    {2,6},
    {3,7}
};

int main() {
    Terminal term;

    using clock = std::chrono::steady_clock;
    auto last_frame = clock::now();

    const auto frame_duration = std::chrono::milliseconds(100);

    float angle = 0.1;

    while (true) {
        if (term.read_char() == 'q') {
            break;
        }
        auto now = clock::now();

        if (now - last_frame < frame_duration)
            continue;
        last_frame = now;

        for (auto& p : model) {
            rotate_y(p, angle);
            draw_3d(term, translate_z(p, 1));
        }

        for (const auto& face : faces) {
            for (size_t i = 0; i < face.size(); ++i) {
                Point a = model[face[i]];
                Point b = model[face[(i+1) % face.size()]];
                connect(term, translate_z(a, 1), translate_z(b,1));
            }
        }

        term.render();
        term.clear_buffer();
    }


    return 0;
}
