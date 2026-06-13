#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>

#include "enemy.h"
#include "player.h"
#include "projectile.h"

typedef struct {
    int enemies_destroyed;
    bool boss_defeated;
} AttackResult;

bool rectangles_collide(float ax, float ay, float aw, float ah,
                        float bx, float by, float bw, float bh);
AttackResult collision_process_player_attacks(Projectile projectiles[],
                                               EnemySystem *enemies);
bool collision_process_player_damage(Player *player, EnemySystem *enemies,
                                     Projectile projectiles[]);

#endif
