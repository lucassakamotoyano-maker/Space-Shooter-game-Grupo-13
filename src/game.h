#ifndef GAME_H
#define GAME_H

#include <allegro5/allegro_font.h>
#include <stdbool.h>

#include "enemy.h"
#include "player.h"
#include "projectile.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FPS 60.0

typedef enum {
    GAME_START_SCREEN,
    GAME_PLAYING,
    GAME_OVER
} GameState;

/* Game centraliza o estado da partida; main.c cuida apenas do loop Allegro. */
typedef struct {
    GameState state;
    int score;
    Player player;
    Projectile projectiles[MAX_PROJECTILES];
    EnemySystem enemies;
} Game;

void game_init(Game *game);
void game_start(Game *game);
void game_update(Game *game, const bool keys[]);
void game_draw(const Game *game, ALLEGRO_FONT *font);

#endif
