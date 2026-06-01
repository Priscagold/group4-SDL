#define SDL_MAIN_HANDLED  
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <vector>

const int WINDOW_WIDTH = 1024;
const int WINDOW_HEIGHT = 768;

struct FramedImage {
    SDL_Texture* texture;
    SDL_Rect rect;
};

void DrawWallBackground(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 130, 130, 130, 255);
    int brickWidth = 160;
    int brickHeight = 60;

    for (int y = 0; y < WINDOW_HEIGHT; y += brickHeight) {
        int xOffset = ((y / brickHeight) % 2 == 0) ? 0 : -(brickWidth / 2);

        for (int x = xOffset; x < WINDOW_WIDTH; x += brickWidth) {
            SDL_Rect brick = { x + 2, y + 2, brickWidth - 4, brickHeight - 4 };

            if ((x + y) % 3 == 0) SDL_SetRenderDrawColor(renderer, 115, 115, 115, 255);
            else if ((x + y) % 3 == 1) SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
            else SDL_SetRenderDrawColor(renderer, 125, 125, 125, 255);

            SDL_RenderFillRect(renderer, &brick);
        }
    }
}

void DrawFrame(SDL_Renderer* renderer, SDL_Rect targetRect) {
    int frameThickness = 12;

    SDL_Rect outerShadow = { targetRect.x - frameThickness - 1, targetRect.y - frameThickness - 1,
                            targetRect.w + (frameThickness * 2) + 2, targetRect.h + (frameThickness * 2) + 2 };
    SDL_SetRenderDrawColor(renderer, 25, 20, 10, 255);
    SDL_RenderDrawRect(renderer, &outerShadow);

    for (int i = frameThickness; i > 0; i--) {
        SDL_Rect frameRing = { targetRect.x - i, targetRect.y - i, targetRect.w + (i * 2), targetRect.h + (i * 2) };

        float t = static_cast<float>(frameThickness - i) / frameThickness;

        int r, g, b;
        if (t < 0.3f) {
            r = 130 + static_cast<int>(t * 200);
            g = 95 + static_cast<int>(t * 180);
            b = 40 + static_cast<int>(t * 40);
        }
        else if (t < 0.7f) {
            float localT = (t - 0.3f) / 0.4f;
            r = 210 + static_cast<int>(localT * 45);
            g = 170 + static_cast<int>(localT * 55);
            b = 60 + static_cast<int>(localT * 60);
        }
        else {
            float localT = (t - 0.7f) / 0.3f;
            r = 255 - static_cast<int>(localT * 55);
            g = 225 - static_cast<int>(localT * 70);
            b = 120 - static_cast<int>(localT * 60);
        }

        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderDrawRect(renderer, &frameRing);
    }

    SDL_Rect innerHighlight = { targetRect.x - 1, targetRect.y - 1, targetRect.w + 2, targetRect.h + 2 };
    SDL_SetRenderDrawColor(renderer, 245, 240, 220, 255);
    SDL_RenderDrawRect(renderer, &innerHighlight);

    SDL_SetRenderDrawColor(renderer, 80, 60, 25, 80);
    for (int i = 0; i <= frameThickness; i++) {
        SDL_RenderDrawPoint(renderer, targetRect.x - i, targetRect.y - i);
        SDL_RenderDrawPoint(renderer, targetRect.x + targetRect.w - 1 + i, targetRect.y - i);
        SDL_RenderDrawPoint(renderer, targetRect.x - i, targetRect.y + targetRect.h - 1 + i);
        SDL_RenderDrawPoint(renderer, targetRect.x + targetRect.w - 1 + i, targetRect.y + targetRect.h - 1 + i);
    }
}

SDL_Texture* LoadTexture(const std::string& path, SDL_Renderer* renderer) {
    SDL_Texture* texture = IMG_LoadTexture(renderer, path.c_str());
    if (!texture) {
        std::cout << "Warning: Failed to load " << path << ". Creating a placeholder." << std::endl;

        SDL_Surface* placeholderSurface = SDL_CreateRGBSurface(0, 200, 200, 32, 0, 0, 0, 0);
        SDL_FillRect(placeholderSurface, NULL, SDL_MapRGB(placeholderSurface->format, 70, 90, 100));
        texture = SDL_CreateTextureFromSurface(renderer, placeholderSurface);
        SDL_FreeSurface(placeholderSurface);
    }
    return texture;
}

int main(int argc, char* argv[]) {
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        std::cerr << "SDL_image could not initialize! IMG_Error: " << IMG_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Computer Graphics Gallery Wall",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "Window setup failed! SDL_Error: " << SDL_GetError() << std::endl;
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        std::cerr << "Renderer setup failed! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    std::vector<FramedImage> gallery;

    gallery.push_back({ LoadTexture("scene1-destruction.png", renderer), { 60,  80, 420, 280 } });
    gallery.push_back({ LoadTexture("scene2-renewal.png", renderer),     { 544, 80, 420, 280 } });
    gallery.push_back({ LoadTexture("dodecahedron.png", renderer),     { 302, 420, 420, 280 } });

    bool isRunning = true;
    SDL_Event event;

    while (isRunning) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                isRunning = false;
            }
            else if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    isRunning = false;
                }
            }
        }

        DrawWallBackground(renderer);

        for (const auto& item : gallery) {
            if (item.texture) {
                SDL_RenderCopy(renderer, item.texture, NULL, &item.rect);
                DrawFrame(renderer, item.rect);
            }
        }

        SDL_RenderPresent(renderer);
    }

    for (auto& item : gallery) {
        if (item.texture) SDL_DestroyTexture(item.texture);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}