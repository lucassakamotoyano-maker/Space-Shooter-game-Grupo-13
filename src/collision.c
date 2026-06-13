#include "collision.h"

bool rectangles_collide(float ax, float ay, float aw, float ah,
                        float bx, float by, float bw, float bh)
{
    return ax < bx + bw &&
           ax + aw > bx &&
           ay < by + bh &&
           ay + ah > by;
}

int collision_process_projectiles(Projectile projectiles[], Enemy enemies[])
{
    int destroyed_enemies = 0;

    for (int projectile_index = 0; projectile_index < MAX_PROJECTILES;
         projectile_index++) {
        if (!projectiles[projectile_index].active) {
            continue;
        }

        for (int enemy_index = 0; enemy_index < MAX_ENEMIES; enemy_index++) {
            if (!enemies[enemy_index].active) {
                continue;
            }

            if (rectangles_collide(projectiles[projectile_index].x,
                                   projectiles[projectile_index].y,
                                   projectiles[projectile_index].width,
                                   projectiles[projectile_index].height,
                                   enemies[enemy_index].x,
                                   enemies[enemy_index].y,
                                   enemies[enemy_index].width,
                                   enemies[enemy_index].height)) {
                projectiles[projectile_index].active = false;
                enemies[enemy_index].active = false;
                destroyed_enemies++;
                break;
            }
        }
    }

    return destroyed_enemies;
}

bool collision_process_player(const Player *player, Enemy enemies[])
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            continue;
        }

        if (rectangles_collide(player->x, player->y, player->width, player->height,
                               enemies[i].x, enemies[i].y,
                               enemies[i].width, enemies[i].height)) {
            enemies[i].active = false;
            return true;
        }
    }

    return false;
}
