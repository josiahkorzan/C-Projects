#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y;
    char *name;
} Player;

typedef struct {
    int x, y;
} Enemy;

typedef struct {
    //Entities
    Player player;

    Enemy enemies[100];

    //Images
    SDL_Texture *marioTexture;

    //Game variables
    SDL_Renderer *renderer;
} GameState;

int processEvents(SDL_Window *window) {
    SDL_Event e;
    int quit = 0;

    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                quit = 1;
                break;
            case SDL_KEYDOWN:
                if (e.key.keysym.sym == SDLK_ESCAPE) {
                    quit = 1;
                }
                break;
            default:
                break;
        }
    }

    return quit;
}

void updatePlayer(Player *player, float deltaTime) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    float speed = 500.0f; // pixels per second

    if (state[SDL_SCANCODE_W]) {
        player->y -= speed * deltaTime;
    }
    if (state[SDL_SCANCODE_S]) {
        player->y += speed * deltaTime;
    }
    if (state[SDL_SCANCODE_A]) {
        player->x -= speed * deltaTime;
    }
    if (state[SDL_SCANCODE_D]) {
        player->x += speed * deltaTime;
    }
}

void renderScreen(SDL_Renderer *renderer, GameState *gameState) {
    // Clear the screen with a blue color
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderClear(renderer);

    // Render the mario texture
    for (int i = 0; i < 100; i++) {
        SDL_Rect marioRect = { gameState->enemies[i].x, gameState->enemies[i].y, 64, 64 };
        SDL_RenderCopy(renderer, gameState->marioTexture, NULL, &marioRect);
    }

    // Set draw color to white
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);  

    // Draw a filled rectangle
    SDL_Rect rect = { gameState->player.x, gameState->player.y, 100, 100 };
    SDL_RenderFillRect(renderer, &rect);

    //Update the screen with any rendering performed since the previous call
    SDL_RenderPresent(renderer);
}

int initSDL(SDL_Window **window, SDL_Renderer **renderer) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    *window = SDL_CreateWindow("Game Window",
                               SDL_WINDOWPOS_UNDEFINED,
                               SDL_WINDOWPOS_UNDEFINED,
                               640, 
                               480,
                               0);
    if (!*window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!*renderer) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(*window);
        SDL_Quit();
        return 1;
    }

    return 0;
}

void loadGame(GameState *gameState) {
    SDL_Surface *marioSurface = NULL;

    // Initialize SDL_image
    marioSurface = IMG_Load("player.png");
    if (!marioSurface) {
        printf("IMG_Load Error: %s\n", IMG_GetError());
        SDL_Quit();
        exit(1);
    }

    gameState->marioTexture = SDL_CreateTextureFromSurface(gameState->renderer, marioSurface);
    SDL_FreeSurface(marioSurface);
    gameState->player = (Player){ 220, 140, "Player1" };

    //init marios
    for (int i = 0; i < 100; i++) {
        gameState->enemies[i].x = random() % 600;
        gameState->enemies[i].y = random() % 480;
    }

}

int main(int argc, char *argv[]) {
    //Create window and renderer pointers
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    GameState gameState;
    Uint32 lastTick = SDL_GetTicks();
    
    if (initSDL(&window, &renderer) != 0) {
        return 1;
    }

    //srandom(SDL_GetTicks());

    gameState.renderer = renderer;
    loadGame(&gameState);

    // Main Loop
    int quit = 0;
    while (!quit) 
    {
        //Delta time is the time (in seconds) since the last frame.
        Uint32 currentTick = SDL_GetTicks();
        float deltaTime = (currentTick - lastTick) / 1000.0f; // seconds
        lastTick = currentTick;

        // This checks for the close window event 
        quit = processEvents(window);
        
        // Draws to the screen
        renderScreen(renderer, &gameState);

        // Pass deltaTime to your movement logic
        updatePlayer(&gameState.player, deltaTime);

        // Delay to control frame rate
        SDL_Delay(1);
    }

    // Cleanup
    SDL_DestroyTexture(gameState.marioTexture);

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();

    return 0;
}