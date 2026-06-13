#include "collision.h"

bool rectangles_collide(float ax, float ay, float aw, float ah,
                        float bx, float by, float bw, float bh)
{
    return ax < bx + bw &&
           ax + aw > bx &&
           ay < by + bh &&
           ay + ah > by;
}

AttackResult collision_process_player_attacks(Projectile projectiles[],
                                               EnemySystem *enemies)
{
    AttackResult result = {0, false};

    for (int projectile_index = 0; projectile_index < MAX_PROJECTILES;
         projectile_index++) {
        Projectile *projectile = &projectiles[projectile_index];

        if (!projectile->active || projectile->owner != PROJECTILE_PLAYER) {
            continue;
        }

        for (int enemy_index = 0; enemy_index < MAX_ENEMIES; enemy_index++) {
            Enemy *enemy = &enemies->items[enemy_index];

            if (!enemy->active) {
                continue;
            }

            if (rectangles_collide(projectile->x, projectile->y,
                                   projectile->width, projectile->height,
                                   enemy->x, enemy->y,
                                   enemy->width, enemy->height)) {
                projectile->active = false;
                enemy->active = false;
                result.enemies_destroyed++;
                break;
            }
        }

        if (!projectile->active || !enemies->boss.active) {
            continue;
        }

        if (rectangles_collide(projectile->x, projectile->y,
                               projectile->width, projectile->height,
                               enemies->boss.x, enemies->boss.y,
                               enemies->boss.width, enemies->boss.height)) {
            projectile->active = false;
            enemies->boss.health--;

            if (enemies->boss.health <= 0) {
                enemies->boss.active = false;
                result.boss_defeated = true;
            }
        }
    }

    return result;
}

bool collision_process_player_damage(Player *player, EnemySystem *enemies,
                                     Projectile projectiles[])
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        Projectile *projectile = &projectiles[i];

        if (!projectile->active || projectile->owner != PROJECTILE_ENEMY) {
            continue;
        }

        if (rectangles_collide(player->x, player->y,
                               player->width, player->height,
                               projectile->x, projectile->y,
                               projectile->width, projectile->height)) {
            projectile->active = false;
            return player_take_hit(player);
        }
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy *enemy = &enemies->items[i];

        if (!enemy->active) {
            continue;
        }

        if (rectangles_collide(player->x, player->y,
                               player->width, player->height,
                               enemy->x, enemy->y,
                               enemy->width, enemy->height)) {
            enemy->active = false;
            return player_take_hit(player);
        }
    }

    if (enemies->boss.active &&
        rectangles_collide(player->x, player->y, player->width, player->height,
                           enemies->boss.x, enemies->boss.y,
                           enemies->boss.width, enemies->boss.height)) {
        return player_take_hit(player);
    }

    return false;
}
