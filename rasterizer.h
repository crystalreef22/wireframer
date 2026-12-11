#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <vector>
#include "vec.hpp"
#include "matrix.hpp"
#include <cstddef>

struct SDL_Renderer;


class Rasterizer {
public:
    explicit Rasterizer(const std::vector<Vec3>& vertices, const std::vector<std::pair<size_t,size_t>>& edges);
    Rasterizer();

    void wireframe(SDL_Renderer* renderer, int x, int y, int w, int h, float scale);

    enum PointDispMode : int {
        DISP_OFF = 0,
        DISP_COORDS = 1,
        DISP_PROJECTED = 2
    };
    PointDispMode pointDispMode{0};
    bool pointDisp2D{false};

    bool drawPoint(SDL_Renderer* renderer, Vec4 pt, int x, int y, int w, int h, float scale);
    void drawVertices(SDL_Renderer* renderer, int x, int y, int w, int h, float scale);


    bool perspectiveDivide{true};

    Matrix<4,4> projection {
        1,0,0,0,
        0,1,0,0,
        0,0,0,0,
        0,0,0,1
    };

    void loadFromObj(const std::string& filepath);
    bool clip{false};

    std::vector<Vec3> vertices;
    std::vector<std::pair<size_t, size_t>> edges;
private:

    int toScreenX(float x, int sw);
    int toScreenY(float y, int sh);
};

#endif // RASTERIZER_H
