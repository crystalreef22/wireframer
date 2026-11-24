#include "rasterizer.h"

#include <SDL3/SDL.h>

Rasterizer::Rasterizer(std::vector<Vec3> vertices, std::vector<std::pair<size_t, size_t>> edges)
    : vertices{vertices}, edges{edges}
{}

Rasterizer::Rasterizer()
    : vertices{
          { 1 , 1 , 1 },
          {-1 , 1 , 1 },
          {-1 ,-1 , 1 },
          { 1 ,-1 , 1 },
          { 1 , 1 ,-1 },
          {-1 , 1 ,-1 },
          {-1 ,-1 ,-1 },
          { 1 ,-1 ,-1 },
      }, edges{
          {0,1},
          {1,2},
          {2,3},
          {3,0},
          {0,4},
          {1,5},
          {2,6},
          {3,7},
          {4,5},
          {5,6},
          {6,7},
          {7,4}
      }
{std::cout << "made cube" << std::endl;}

void Rasterizer::wireframe(SDL_Renderer *renderer, int x, int y, int w, int h, double scale) {
    for (std::pair<size_t, size_t> edge : edges) {
        Vec2 v1 = projection * vertices[edge.first];
        Vec2 v2 = projection * vertices[edge.second];
        SDL_RenderLine(renderer,
                       toScreenX(v1[0]*scale, w) + x,
                       toScreenY(v1[1]*scale, h) + y,
                       toScreenX(v2[0]*scale, w) + x,
                       toScreenY(v2[1]*scale, h) + y
        );
    }
}

int Rasterizer::toScreenX(double x, int sw) {
    return ((x + 1) / 2) * sw;
}

int Rasterizer::toScreenY(double y, int sh) {
    return ((1 - y) / 2) * sh;
}