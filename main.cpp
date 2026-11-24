#include <iostream>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_init.h>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

#include "rasterizer.h"
#include "vec.hpp"
#include "matrix.hpp"
#include <algorithm>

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
    if (!SDL_CreateWindowAndRenderer("Cube Wireframe with Linear Transformations", 1920, 1080, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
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

    // main loop
    bool quit{false};
    SDL_Event event;

    double scale;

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
        ImGui::ShowDemoWindow();

        ImGui::Begin("hi");
            float minscale = 0;
            ImGui::DragScalar("scale", ImGuiDataType_Double, &scale, 0.01, &minscale, nullptr);

            ImGui::Text("Matrix");
            ImGui::PushID("matrix row 1");
                ImGui::DragScalarN("", ImGuiDataType_Double, rasterizer.projection.elements, 3, 0.01);
            ImGui::PopID();
            ImGui::PushID("matrix row 2");
                ImGui::DragScalarN("", ImGuiDataType_Double, rasterizer.projection.elements + 3, 3, 0.01);
            ImGui::PopID();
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
        rasterizer.wireframe(renderer, 0, 0, size, size, scale);

        SDL_SetRenderDrawColorFloat(renderer, 0.2, 0.2, 0.2, SDL_ALPHA_OPAQUE_FLOAT);  // draw black
        SDL_RenderFillRect(renderer, new SDL_FRect{(float)size, 0, (float)(winw-size), (float)(winh)});
        SDL_RenderFillRect(renderer, new SDL_FRect{0,(float)size, (float)(winw), (float)(winh-size)});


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


