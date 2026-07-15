#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <SDL2/SDL.h>

// Screen dimensions
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 600
#define FPS 60
#define FRAME_DELAY (1000 / FPS)

// Game objects
struct Paddle {
    float x, y;
    float width, height;
    float speed;
};

struct Ball {
    float x, y;
    float vx, vy;
    float radius;
    float speed;
};

struct Game {
    struct Paddle left_paddle;
    struct Paddle right_paddle;
    struct Ball ball;
    int left_score;
    int right_score;
    int running;
};

// Function prototypes
void init_game(struct Game *game);
void handle_input(struct Game *game, const Uint8 *keys);
void update_game(struct Game *game);
void handle_collisions(struct Game *game);
void render_game(SDL_Renderer *renderer, struct Game *game);
void reset_ball(struct Game *game);
float clamp(float value, float min, float max);

// Initialize game state
void init_game(struct Game *game) {
    // Initialize left paddle (player controlled)
    game->left_paddle.x = 20;
    game->left_paddle.y = SCREEN_HEIGHT / 2 - 50;
    game->left_paddle.width = 15;
    game->left_paddle.height = 100;
    game->left_paddle.speed = 5;

    // Initialize right paddle (AI)
    game->right_paddle.x = SCREEN_WIDTH - 35;
    game->right_paddle.y = SCREEN_HEIGHT / 2 - 50;
    game->right_paddle.width = 15;
    game->right_paddle.height = 100;
    game->right_paddle.speed = 3.5;

    // Initialize ball
    game->ball.x = SCREEN_WIDTH / 2;
    game->ball.y = SCREEN_HEIGHT / 2;
    game->ball.radius = 7;
    game->ball.speed = 4;
    game->ball.vx = game->ball.speed;
    game->ball.vy = game->ball.speed;

    // Initialize scores
    game->left_score = 0;
    game->right_score = 0;
    game->running = 1;
}

// Clamp value between min and max
float clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

// Reset ball to center
void reset_ball(struct Game *game) {
    game->ball.x = SCREEN_WIDTH / 2;
    game->ball.y = SCREEN_HEIGHT / 2;

    // Random angle
    float angle = (rand() % 60 - 30) * 3.14159f / 180.0f;
    float direction = (rand() % 2) ? 1 : -1;

    game->ball.vx = cosf(angle) * game->ball.speed * direction;
    game->ball.vy = sinf(angle) * game->ball.speed;
}

// Handle keyboard and mouse input
void handle_input(struct Game *game, const Uint8 *keys) {
    // Left paddle control with arrow keys
    if (keys[SDL_SCANCODE_UP]) {
        game->left_paddle.y -= game->left_paddle.speed;
    }
    if (keys[SDL_SCANCODE_DOWN]) {
        game->left_paddle.y += game->left_paddle.speed;
    }

    // Clamp paddle to screen
    game->left_paddle.y = clamp(game->left_paddle.y, 0,
                                 SCREEN_HEIGHT - game->left_paddle.height);
}

// Update game state
void update_game(struct Game *game) {
    // Update ball position
    game->ball.x += game->ball.vx;
    game->ball.y += game->ball.vy;

    // Ball collision with top and bottom walls
    if (game->ball.y - game->ball.radius <= 0 ||
        game->ball.y + game->ball.radius >= SCREEN_HEIGHT) {
        game->ball.vy = -game->ball.vy;
        game->ball.y = clamp(game->ball.y, game->ball.radius,
                              SCREEN_HEIGHT - game->ball.radius);
    }

    // Simple AI for right paddle
    float paddle_center = game->right_paddle.y + game->right_paddle.height / 2;
    float ball_center = game->ball.y;

    if (paddle_center < ball_center - 35) {
        game->right_paddle.y += game->right_paddle.speed;
    } else if (paddle_center > ball_center + 35) {
        game->right_paddle.y -= game->right_paddle.speed;
    }

    // Clamp right paddle to screen
    game->right_paddle.y = clamp(game->right_paddle.y, 0,
                                  SCREEN_HEIGHT - game->right_paddle.height);

    // Score if ball goes out of bounds
    if (game->ball.x < 0) {
        game->right_score++;
        reset_ball(game);
    } else if (game->ball.x > SCREEN_WIDTH) {
        game->left_score++;
        reset_ball(game);
    }
}

// Handle collisions with paddles
void handle_collisions(struct Game *game) {
    // Left paddle collision
    if (game->ball.x - game->ball.radius <= game->left_paddle.x + game->left_paddle.width &&
        game->ball.y >= game->left_paddle.y &&
        game->ball.y <= game->left_paddle.y + game->left_paddle.height) {
        game->ball.vx = -game->ball.vx;
        game->ball.x = game->left_paddle.x + game->left_paddle.width + game->ball.radius;

        // Add spin based on where ball hits paddle
        float hit_pos = (game->ball.y - game->left_paddle.y) / game->left_paddle.height;
        game->ball.vy = (hit_pos - 0.5f) * 6;
    }

    // Right paddle collision
    if (game->ball.x + game->ball.radius >= game->right_paddle.x &&
        game->ball.y >= game->right_paddle.y &&
        game->ball.y <= game->right_paddle.y + game->right_paddle.height) {
        game->ball.vx = -game->ball.vx;
        game->ball.x = game->right_paddle.x - game->ball.radius;

        // Add spin based on where ball hits paddle
        float hit_pos = (game->ball.y - game->right_paddle.y) / game->right_paddle.height;
        game->ball.vy = (hit_pos - 0.5f) * 6;
    }
}

// Render game to screen
void render_game(SDL_Renderer *renderer, struct Game *game) {
    // Clear screen (black background)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw center line (dashed)
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int y = 0; y < SCREEN_HEIGHT; y += 20) {
        SDL_RenderDrawLine(renderer, SCREEN_WIDTH / 2, y, SCREEN_WIDTH / 2, y + 10);
    }

    // Draw paddles (white)
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect left_rect = {(int)game->left_paddle.x, (int)game->left_paddle.y,
                          (int)game->left_paddle.width, (int)game->left_paddle.height};
    SDL_RenderFillRect(renderer, &left_rect);

    SDL_Rect right_rect = {(int)game->right_paddle.x, (int)game->right_paddle.y,
                           (int)game->right_paddle.width, (int)game->right_paddle.height};
    SDL_RenderFillRect(renderer, &right_rect);

    // Draw ball (white circle using filled circle approximation)
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    int radius = (int)game->ball.radius;
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                SDL_RenderDrawPoint(renderer, (int)game->ball.x + x, (int)game->ball.y + y);
            }
        }
    }

    // Present frame
    SDL_RenderPresent(renderer);
}

// Main function
int main(int argc, char *argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    // Create window
    SDL_Window *window = SDL_CreateWindow(
        "Pong Game",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        printf("Renderer creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Initialize game
    struct Game game;
    init_game(&game);

    // Seed random number generator
    srand((unsigned)time(NULL));

    // Game loop
    int running = 1;
    SDL_Event event;
    Uint32 frame_start;
    int frame_time;

    while (running) {
        frame_start = SDL_GetTicks();

        // Handle events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                running = 0;
            }
        }

        // Get keyboard state
        const Uint8 *keys = SDL_GetKeyboardState(NULL);

        // Update game
        handle_input(&game, keys);
        update_game(&game);
        handle_collisions(&game);

        // Render game
        render_game(renderer, &game);

        // Frame rate control
        frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frame_time);
        }
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    printf("Final Score - Player: %d | Computer: %d\n", game.left_score, game.right_score);

    return 0;
}
