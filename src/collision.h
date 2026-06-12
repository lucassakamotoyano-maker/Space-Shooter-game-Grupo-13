#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>

#include "enemy.h"
#include "projectile.h"

bool rectangles_collide(float ax, float ay, float aw, float ah,
                        float bx, float by, float bw, float bh);
int collision_process(Projectile projectiles[], Enemy enemies[]);

#endif
