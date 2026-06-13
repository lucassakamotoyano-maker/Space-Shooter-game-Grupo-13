#ifndef GAME_H
#define GAME_H

#include <allegro5/allegro_font.h>
#include <stdbool.h>

#include "enemy.h"
#include "level.h"
#include "player.h"
#include "projectile.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FPS 60.0

typedef enum {
    GAME_MENU,
    GAME_PLAYING,
    GAME_PAUSED,
    GAME_OVER,
    GAME_VICTORY
} GameState;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float speed;
    int spawn_timer;
    bool active;
} HealingItem;

typedef struct {
    GameState state;
    Difficulty selected_difficulty;
    LevelConfig level;
    int score;
    int high_score;
    bool boss_spawned;
    Player player;
    Projectile projectiles[MAX_PROJECTILES];
    EnemySystem enemies;
    HealingItem healing_item;
} Game;

void game_init(Game *game);
void game_handle_key_down(Game *game, int keycode);
void game_update(Game *game, const bool keys[]);
void game_draw(const Game *game, ALLEGRO_FONT *font);

#endif
