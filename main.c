#include <stdio.h>
#include <SDL2/SDL.h>

int main(void)
{
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    SDL_Window *window = SDL_CreateWindow(
        "Placa de Captura",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,SDL_WINDOW_SHOWN);
    SDL_Renderer *render = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED);
    SDL_Surface *surface = SDL_LoadBMP("foto.bmp");
    SDL_Texture *texture = SDL_CreateTextureFromSurface(
        render,
        surface);
    SDL_RenderCopy(render, texture, NULL, NULL);
    int running = 1;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = 0;

            }
        }
        SDL_SetRenderDrawColor(render, 30, 30, 30, 255);
        SDL_RenderClear(render);
        SDL_RenderPresent(render);

    }
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(render);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
