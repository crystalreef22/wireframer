#include <iostream>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_init.h>

#include <imgui.h>
#include <imgui_stdlib.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

#include "rasterizer.h"
#include "vec.hpp"
#include "matrix.hpp"
#include <algorithm>
#include <numbers>
#include <unistd.h>
#include <cmath>

// todo read https://github.com/ocornut/imgui/blob/master/examples/example_sdl3_sdlrenderer3/main.cpp

int main (int argc, char *argv[]) {
    // init sdl
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Couldn't initialize SDL: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!SDL_CreateWindowAndRenderer("Wireframe demo", 1920, 1080, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1);
    SDL_ShowWindow(window);


    // init imgui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);


    // test


    Vec<3> test{1,2,8};
    std::cout << 1 * test + test - test * 1 << std::endl;
    std::cout << dot<3>({2,-3,5}, {4,1,-2}) << std::endl;
    Matrix<3,3> mat{
        1,0,0,
        0,1,0,
        0,0,1
    };
    Matrix<3,3> mat2{
        5,2,4,
        1,-29,3,
        0.4,8.2,1
    };
    std::cout << mat * mat2 << std::endl;
    std::cout << mat * test << std::endl;

    // renderer

    Rasterizer rasterizer{};

    Vec4 pt{1,2,0,1};
    bool ptEnabled{false};
    bool drawVertices{false};
    bool drawWireframe{true};
    bool drawSquare{true};

    // main loop
    bool quit{false};
    SDL_Event event;


    std::string filepath;

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            switch (event.type) {
            case SDL_EVENT_QUIT:
                quit=true;
                break;
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                if (event.window.windowID == SDL_GetWindowID(window)) quit=true;break;
            }
        }
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        // ImGui::ShowDemoWindow();

        ImGui::Begin("hi");
            static float minscale = 0;
            static float scale{0.5};
            ImGui::DragScalar("scale", ImGuiDataType_Float, &scale, 0.01, &minscale, nullptr);

            enum Mode : int {
                VECTOR = 0,
                SQUARE_LIN,
                SQUARE,
                CUBE,
                FULL
            };

            static int mode{FULL};
            static bool editRawMatrix;
            if(ImGui::Combo("Demonstration:", &mode, "Vector\0Square (linear)\0Square(homogeneous)\0Cube\0Full\0\0") | ImGui::Button("reset")) {
                rasterizer.projection = { 1,0,0,0,
                                         0,1,0,0,
                                         0,0,1,0,
                                         0,0,0,1
                };

                rasterizer.pointDisp2D = false;
                rasterizer.clip = false;
                editRawMatrix = true;
                switch(mode) {
                case 0:
                    drawVertices = false;
                    drawWireframe = false;
                    rasterizer.pointDispMode = Rasterizer::DISP_PROJECTED;
                    ptEnabled = true;
                    rasterizer.projection = { 1,0,0,0,
                                             0,1,0,0,
                                             0,0,0,0,
                                             0,0,1,0
                    };
                    rasterizer.pointDisp2D = true;
                    pt = {1,2,1,1};
                    break;
                case 1:
                case 2:
                    drawVertices = true;
                    drawWireframe = true;
                    rasterizer.pointDispMode = Rasterizer::DISP_PROJECTED;
                    ptEnabled = false;
                    rasterizer.projection = { 1,0,0,0,
                                             0,1,0,0,
                                             0,0,0,0,
                                             0,0,1,0
                    };
                    rasterizer.pointDisp2D = true;
                    rasterizer.vertices = {
                      { 1 , 1 , 1 },
                      {-1 , 1 , 1 },
                      {-1 ,-1 , 1 },
                      { 1 ,-1 , 1 }
                    };
                    rasterizer.edges = {
                        {0,1},
                        {1,2},
                        {2,3},
                        {3,0},
                    };
                    break;
                case 3:
                case 4:
                    rasterizer.vertices = {
                      { 1 , 1 , 1 },
                      {-1 , 1 , 1 },
                      {-1 ,-1 , 1 },
                      { 1 ,-1 , 1 },
                      { 1 , 1 ,-1 },
                      {-1 , 1 ,-1 },
                      {-1 ,-1 ,-1 },
                      { 1 ,-1 ,-1 },
                    };
                    rasterizer.edges = {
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
                    };
                default:
                }
            }

            if (mode != VECTOR) {
                ImGui::Checkbox("draw vertices", &drawVertices);
                ImGui::Checkbox("draw wireframe", &drawWireframe);
            }
            ImGui::Checkbox("draw square", &drawSquare);

            int tmp_pdm = rasterizer.pointDispMode;
            if (ImGui::Combo("point display mode", &tmp_pdm, "Off\0Coords\0Projected\0\0"))
                rasterizer.pointDispMode = static_cast<Rasterizer::PointDispMode>(tmp_pdm);

            if (mode >= FULL)
                ImGui::Checkbox("clip (broken)", &rasterizer.clip);


            if (mode >= FULL)
                ImGui::Checkbox("Edit raw matrix", &editRawMatrix);
            if (!editRawMatrix) {
                static float pitch{0}, roll{0}, yaw{0};
                static float perspf{1};
                static Matrix<4,4> position{1,0,0,0,0,1,0,0,0,0,1,-1,0,0,0,1};
                if (ImGui::Button("reset camera position")) {
                    pitch = roll = yaw = 0;
                    perspf = 0.8;
                    position = {1,0,0,0,0,1,0,0,0,0,1,-1,0,0,0,1};
                }

                ImGui::Text("Rotation matrix:");

                ImGui::DragFloat("Pitch", &pitch, 0.01);

                if (pitch >= std::numbers::pi) pitch -= 2*std::numbers::pi;
                if (pitch < -std::numbers::pi) pitch += 2*std::numbers::pi;

                Matrix<4,4> rot{1,0,0,0,
                                 0,std::cos(pitch),-std::sin(pitch),0,
                                 0,std::sin(pitch),std::cos(pitch),0,
                                0,0,0,1};

                ImGui::DragFloat("Roll", &roll, 0.01);

                if (roll >= std::numbers::pi) roll -= 2*std::numbers::pi;
                if (roll < -std::numbers::pi) roll += 2*std::numbers::pi;

                rot = rot * Matrix<4,4>{
                    std::cos(roll),-std::sin(roll),0,0,
                    std::sin(roll),std::cos(roll),0,0,
                    0,0,1,0,
                    0,0,0,1
                };

                ImGui::DragFloat("Yaw", &yaw, 0.01);

                if (yaw >= std::numbers::pi) yaw -= 2*std::numbers::pi;
                if (yaw < -std::numbers::pi) yaw += 2*std::numbers::pi;

                rot = rot * Matrix<4,4>{
                    std::cos(yaw),0,std::sin(yaw),0,
                    0,1,0,0,
                    -std::sin(yaw),0,std::cos(yaw),0,
                    0,0,0,1
                };



                ImGui::TextUnformatted(rot.toString().c_str());

                ImGui::Text("Perspective matrix:");
                ImGui::DragFloat("focal length", &perspf, 0.01,0,0,std::to_string(1/perspf).c_str());
                Matrix<4,4> persp{1,0,0,0,0,1,0,0,0,0,1,0,0,0,-perspf,1-perspf}; // FIXME: clipping doesnt account for persp
                ImGui::TextUnformatted(persp.toString().c_str());

                ImGui::Text("Position matrix:");
                ImGui::DragFloat("X", &position[0,3], 0.01);
                ImGui::DragFloat("Y", &position[1,3], 0.01);
                ImGui::DragFloat("Z", &position[2,3], 0.01);
                ImGui::TextUnformatted(position.toString().c_str());

                rasterizer.projection = persp * rot * position;
            }

            int s = (mode >= CUBE) ? 4 : ((mode == SQUARE_LIN) ? 2 : 3); // hide matrix row col 4 in some modes
            if (mode >= SQUARE_LIN) {
                ImGui::BeginDisabled(!editRawMatrix);
                    ImGui::Text("Matrix");
                    ImGui::PushID("matrix row 1");
                        ImGui::DragScalarN("", ImGuiDataType_Float, rasterizer.projection.elements, s, 0.01);
                    ImGui::PopID();
                    ImGui::PushID("matrix row 2");
                        ImGui::DragScalarN("", ImGuiDataType_Float, rasterizer.projection.elements + 4, s, 0.01);
                    ImGui::PopID();
                    if (s == 4) {
                    ImGui::PushID("matrix row 3");
                        ImGui::DragScalarN("", ImGuiDataType_Float, rasterizer.projection.elements + 8, s, 0.01);
                    ImGui::PopID();
                    }
                    if (s != 2) {
                    ImGui::PushID("matrix row 4");
                        ImGui::DragScalarN("", ImGuiDataType_Float, rasterizer.projection.elements + 12, s, 0.01);
                    ImGui::PopID();
                    }
                ImGui::EndDisabled();
            }

            ImGui::Checkbox("divide by w", &rasterizer.perspectiveDivide);

            ImGui::Checkbox("Point Demo", &ptEnabled);
            if (ptEnabled) {
                static Vec4 tmp_pt = pt;
                ImGui::DragScalarN("Point", ImGuiDataType_Float, pt.elements, s, 0.01f);
                static float ptmult{1};
                ImGui::DragFloat("multiply the whole vector", &ptmult, 0.1);
                if (ImGui::IsItemActivated()) tmp_pt = pt;
                if (ImGui::IsItemActive()) pt = tmp_pt * ptmult;
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    pt = tmp_pt * ptmult;
                    ptmult = 1;
                }
            }


            if (mode >= FULL) {
                ImGui::InputText("filepath", &filepath);
                if (ImGui::Button("load file")) {
                    rasterizer.loadFromObj(filepath);
                }
            }
        ImGui::End();

        ImGui::Render();

        /* clear the window to the draw color. */
        SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);  // draw black
        SDL_RenderClear(renderer);

        // do rast
        SDL_SetRenderDrawColorFloat(renderer, 0, 1.0f, 0, SDL_ALPHA_OPAQUE_FLOAT);
        int winw, winh;
        SDL_GetWindowSizeInPixels(window, &winw, &winh);
        int size = std::min(winw, winh);
        if (drawWireframe) {
            rasterizer.wireframe(renderer, 0, 0, size, size, scale);
        }
        SDL_SetRenderDrawColorFloat(renderer,1.0f,0,0, SDL_ALPHA_OPAQUE_FLOAT);
        if (ptEnabled) {
            rasterizer.drawPoint(renderer, pt, 0,0,size,size,scale);
        }
        if (drawVertices) {
            rasterizer.drawVertices(renderer, 0,0,size,size,scale);
        }

        SDL_SetRenderDrawColorFloat(renderer, 1, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);  // draw viewbox

        SDL_FRect tmp;
        if (drawSquare) {
            tmp = {(size-scale*size)/2, (size-scale*size)/2, scale*size,scale*size};
            SDL_RenderRect(renderer, &tmp);
        }

        SDL_SetRenderDrawColorFloat(renderer, 0.2, 0.2, 0.2, SDL_ALPHA_OPAQUE_FLOAT);  // draw coverer
        tmp = {(float)size, 0, (float)(winw-size), (float)(winh)};
        SDL_RenderFillRect(renderer, &tmp);
        tmp = {0,(float)size, (float)(winw), (float)(winh-size)};
        SDL_RenderFillRect(renderer, &tmp);


        // render imgui window
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);


        /* put the newly-cleared rendering on the screen. */
        SDL_RenderPresent(renderer);
    }
    // quit

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}


