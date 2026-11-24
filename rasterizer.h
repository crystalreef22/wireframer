#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <vector>
#include "vec.hpp"
#include "matrix.hpp"
#include <cstddef>

class SDL_Renderer;


class Rasterizer {
public:
    explicit Rasterizer(std::vector<Vec3> vertices, std::vector<std::pair<size_t,size_t>> edges);
    Rasterizer();

    void wireframe(SDL_Renderer* renderer, int x, int y, int w, int h, double scale);

    Matrix<2,3> projection {
        1,0,0,
        0,1,0
    };
private:
    std::vector<Vec3> vertices;
    std::vector<std::pair<size_t, size_t>> edges;

    int toScreenX(double x, int sw);
    int toScreenY(double y, int sh);
};

#endif // RASTERIZER_H
