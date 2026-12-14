// Model taken from https://github.com/Max-Kawula/penger-obj
#pragma once
#include <vector>
struct Point {
    float x, y, z;
};

extern std::vector<Point> model;
extern std::vector<std::vector<size_t>> faces;

