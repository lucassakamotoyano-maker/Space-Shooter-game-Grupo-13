#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>

#include "enemy.h"
#include "player.h"
#include "projectile.h"

bool rectangles_collide(float ax, float ay, float aw, float ah,
                        float bx, float by, float bw, float bh);
int collision_process_projectiles(Projectile projectiles[], Enemy enemies[]);
bool collision_process_player(const Player *player, Enemy enemies[]);

#endif
