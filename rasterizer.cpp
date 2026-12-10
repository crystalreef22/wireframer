#include "rasterizer.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <fstream>
#include <sstream>

Rasterizer::Rasterizer(const std::vector<Vec3> &vertices, const std::vector<std::pair<size_t, size_t> > &edges)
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

void Rasterizer::wireframe(SDL_Renderer *renderer, int x, int y, int w, int h, float scale) {
    for (std::pair<size_t, size_t> edge : edges) {
        Vec4 a1 = projection * vertices[edge.first].append(1);
        Vec4 a2 = projection * vertices[edge.second].append(1);

        // do clip
        if (clip && (a1[2] > 0.1 || a2[2] > 0.1)) {
            if (a1[2] > 0.1 && a2[2] > 0.1) continue;
            float percentclip;
            if (a1[2] > 0.1) {
                percentclip = 1- a2[2]/(a2[2]-a1[2]);
                a1 = lerp(a1, a2, percentclip);
            }
            else {
                percentclip = 1- a1[2]/(a1[2]-a2[2]);
                a2 = lerp(a2, a1, percentclip);
            }
        }

        Vec2 v1 = perspectiveDivide ? a1.truncate<2>() / a1[3] : a1.truncate<2>();
        Vec2 v2 = perspectiveDivide ? a2.truncate<2>() / a2[3] : a2.truncate<2>();

        SDL_RenderLine(renderer,
                       toScreenX(v1[0]*scale, w) + x,
                       toScreenY(v1[1]*scale, h) + y,
                       toScreenX(v2[0]*scale, w) + x,
                       toScreenY(v2[1]*scale, h) + y
        );
    }
}

bool Rasterizer::drawPoint(SDL_Renderer *renderer, Vec4 pt, int x, int y, int w, int h, float scale) {
    Vec4 a1 = projection * pt;
    Vec3 v1 = perspectiveDivide ? a1.truncate<3>() / a1[3] : a1.truncate<3>();

    if (clip && a1[2] > 0.0) return false;

    int fx = toScreenX(v1[0]*scale, w)+x;
    int fy = toScreenY(v1[1]*scale, h)+y;


    SDL_FRect r{static_cast<float>(fx-3), static_cast<float>(fy-3), 6, 6};
    SDL_RenderFillRect(renderer, &r);
    std::string disp;
    switch (pointDispMode) {
    case DISP_OFF:
        break;
    case DISP_COORDS: {
        Vec4 p = pt / pt[3]; p[3] = 1;
        disp = "(" + std::to_string(p[0]) + ", " +  std::to_string(p[1]);
        if (!pointDisp2D) disp +=     + ", " + std::to_string(p[2]);
        disp += ")";
        break; }
    case DISP_PROJECTED:
        disp = "(" + std::to_string(v1[0]) + ", " +  std::to_string(v1[1]);
        if (!pointDisp2D) disp +=     + ", " + std::to_string(v1[2]);
        disp += ")";
        break;
    }
    SDL_RenderDebugText(renderer, fx+3, fy+3, disp.c_str());
    return true;
}

void Rasterizer::drawVertices(SDL_Renderer *renderer, int x, int y, int w, int h, float scale) {
    for (const Vec3& v : vertices) {
        drawPoint(renderer, v.append(1), x, y, w, h, scale);
    }
}


void Rasterizer::loadFromObj(const std::string& filepath) {
    vertices.clear();
    edges.clear();

    std::ifstream f{filepath};
    std::string s;
    while(std::getline(f, s)) {
        switch (s[0]) {
        case 'v': {
            if (s[1] != ' ') break;
            std::istringstream ss{s};
            ss.ignore(2);
            Vec3 point;
            ss >> point[0] >> point[2] >> point[1];
            float w;
            if (ss >> w) {
                point /= w;
            }
            std::cout << point << std::endl;
            vertices.push_back(point);
        } break;
        case 'f': {
            if (s[1] != ' ') break;
            std::istringstream ss{s};
            size_t edge;
            std::string thingy;
            ss.ignore(2);
            ss >> thingy;
            std::cout << thingy << std::endl;
            size_t firstEdge{std::stoull(thingy.substr(0,thingy.find('/')))};
            size_t lastEdge{firstEdge};
            while (ss >> thingy) {
                edge = std::stoull(thingy.substr(0,thingy.find('/')));
                edges.push_back(std::pair<size_t,size_t>{lastEdge-1, edge-1});
                lastEdge = edge;
            }
            edges.push_back(std::pair<size_t,size_t>{lastEdge-1, firstEdge-1});
        } break;
        }
    }

    // dedupe
    std::sort(edges.begin(), edges.end());
    edges.erase(std::unique(edges.begin(), edges.end()), edges.end());

    vertices.shrink_to_fit();
    edges.shrink_to_fit();
}

int Rasterizer::toScreenX(float x, int sw) {
    return ((x + 1) / 2) * sw;
}

int Rasterizer::toScreenY(float y, int sh) {
    return ((1 - y) / 2) * sh;
}