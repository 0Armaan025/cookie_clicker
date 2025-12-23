#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_video.h>
#include <iostream>
#include <string>
using namespace std;

SDL_Texture *createText(SDL_Renderer *renderer, TTF_Font *font,
                        const string &text, SDL_Color color,
                        SDL_Rect &destRect) {
  SDL_Surface *surface = TTF_RenderText_Solid(font, text.c_str(), color);

  if (!surface) {
    cout << "there was an error" << TTF_GetError() << endl;
    return nullptr;
  }

  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  destRect.w = surface->w;
  destRect.h = surface->h;

  SDL_FreeSurface(surface);

  return texture;
}

int main() {

  int SCREEN_WIDTH = 800, SCREEN_HEIGHT = 400;
  TTF_Font *font;
  int clickCount = 0;
  bool buttonClicked = false;

  int time = 400;
  bool stopwatchDancingOnHehe = false;

  if (!SDL_Init(SDL_INIT_VIDEO)) {

    cout << "error: " << SDL_GetError() << endl;
  }

  SDL_Window *window = SDL_CreateWindow("my window", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                        SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE);

  if (!window) {

    cout << "error: " << SDL_GetError() << endl;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (!renderer) {

    cout << "error: " << SDL_GetError() << endl;
  }

  if (TTF_Init() != 0) {
    cout << "error: " << TTF_GetError() << endl;
  }

  font = TTF_OpenFont("JetBrains.ttf", 36);

  if (!font) {
    cout << "font error: " << TTF_GetError() << endl;
  }

  bool running = true;
  SDL_Event e;

  SDL_Color text_color = {0, 0, 0, 255};
  string s = to_string(time);
  const char *timechar = s.c_str();

  SDL_Rect timeRect;
  SDL_Texture *timeTexture = createText(renderer, font, to_string(clickCount),
                                        {0, 0, 0, 255}, timeRect);

  timeRect.x = SCREEN_WIDTH / 2 - timeRect.w / 2;
  timeRect.y = 50;

  SDL_Rect start_button = {200, 200, 400, 60};
  // creating a button class is a good option, but we ain't a super god-level
  // dev rn

  SDL_Rect buttonTextRect;
  SDL_Texture *buttonTextTexture = createText(
      renderer, font, "Click me", {255, 255, 255, 255}, buttonTextRect);

  SDL_Color buttonColor = {0, 0, 0, 255};
  SDL_Color buttonClickedColor = {50, 150, 50, 255};

  buttonTextRect.x = start_button.x + (start_button.w - buttonTextRect.w) / 2;

  buttonTextRect.y = start_button.y + (start_button.h - buttonTextRect.h) / 2;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) {
        running = false;
      }

      if (e.type == SDL_MOUSEBUTTONDOWN) {
        if (e.button.button == SDL_BUTTON_LEFT) {
          int mouseX = e.button.x;
          int mouseY = e.button.y;

          bool isInsideYouKnowWhere =
              mouseX >= start_button.x &&
              mouseX <= start_button.x + start_button.w &&
              mouseY >= start_button.y &&
              mouseY <= start_button.y + start_button.h;

          if (isInsideYouKnowWhere) {
            clickCount++;
            buttonClicked = true;

            SDL_DestroyTexture(timeTexture);

            timeTexture = createText(renderer, font, to_string(clickCount),
                                     {0, 0, 0, 255}, timeRect);

            timeRect.x = SCREEN_WIDTH / 2 - timeRect.w / 2;
            timeRect.y = 80;
            cout << "Button clicked";
            stopwatchDancingOnHehe = !stopwatchDancingOnHehe;
          }
        }
      }

      if (e.type == SDL_MOUSEBUTTONUP) {
        buttonClicked = false;
      }
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_RenderClear(renderer);
    if (buttonClicked) {

      SDL_SetRenderDrawColor(renderer, 50, 150, 50, 255);
    } else {
      SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    }
    SDL_RenderFillRect(renderer, &start_button);
    SDL_RenderCopy(renderer, timeTexture, nullptr, &timeRect);
    SDL_RenderCopy(renderer, buttonTextTexture, nullptr, &buttonTextRect);

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyTexture(timeTexture);
  TTF_CloseFont(font);
  font = nullptr;
  SDL_DestroyRenderer(renderer);
  TTF_Quit();
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
