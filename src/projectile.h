#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <stdbool.h>

#define MAX_PROJECTILES 96

typedef enum {
    PROJECTILE_PLAYER,
    PROJECTILE_ENEMY
} ProjectileOwner;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float velocity_x;
    float velocity_y;
    ProjectileOwner owner;
    bool active;
} Projectile;

void projectiles_init(Projectile projectiles[]);
bool projectile_spawn_player(Projectile projectiles[], float center_x, float y);
bool projectile_spawn_enemy(Projectile projectiles[], float center_x, float y,
                            float velocity_x, float velocity_y);
void projectiles_update(Projectile projectiles[], int screen_width, int screen_height);
void projectiles_draw(const Projectile projectiles[]);

#endif
