#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <stdbool.h>

/* Pool fixo simples, seguindo o padrao de entidades do Allegro Vivace. */
#define MAX_PROJECTILES 64

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float speed;
    bool active;
} Projectile;

void projectiles_init(Projectile projectiles[]);
bool projectile_spawn(Projectile projectiles[], float center_x, float y);
void projectiles_update(Projectile projectiles[]);
void projectiles_draw(const Projectile projectiles[]);

#endif
