#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>

#include "level.h"
#include "projectile.h"

#define MAX_ENEMIES 32

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float speed;
    int shot_timer;
    bool active;
} Enemy;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float velocity_x;
    int health;
    int max_health;
    int shot_timer;
    bool active;
} Boss;

typedef struct {
    Enemy items[MAX_ENEMIES];
    Boss boss;
    int wave_timer;
    int wave_number;
} EnemySystem;

void enemies_init(EnemySystem *system);
void enemies_update(EnemySystem *system, const LevelConfig *level,
                    Projectile projectiles[], int screen_width, int screen_height);
void boss_spawn(EnemySystem *system, const LevelConfig *level, int screen_width);
void enemies_draw(const EnemySystem *system);

#endif
