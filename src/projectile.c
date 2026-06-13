#include "projectile.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

static bool projectile_spawn(Projectile projectiles[], float center_x, float y,
                             float width, float height, float velocity_x,
                             float velocity_y, ProjectileOwner owner)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].active) {
            projectiles[i].x = center_x - width / 2.0f;
            projectiles[i].y = y;
            projectiles[i].width = width;
            projectiles[i].height = height;
            projectiles[i].velocity_x = velocity_x;
            projectiles[i].velocity_y = velocity_y;
            projectiles[i].owner = owner;
            projectiles[i].active = true;
            return true;
        }
    }

    return false;
}

void projectiles_init(Projectile projectiles[])
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        projectiles[i].active = false;
    }
}

bool projectile_spawn_player(Projectile projectiles[], float center_x, float y)
{
    return projectile_spawn(projectiles, center_x, y - 12.0f, 4.0f, 12.0f,
                            0.0f, -7.0f, PROJECTILE_PLAYER);
}

bool projectile_spawn_enemy(Projectile projectiles[], float center_x, float y,
                            float velocity_x, float velocity_y)
{
    return projectile_spawn(projectiles, center_x, y, 6.0f, 10.0f,
                            velocity_x, velocity_y, PROJECTILE_ENEMY);
}

void projectiles_update(Projectile projectiles[], int screen_width, int screen_height)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].active) {
            continue;
        }

        projectiles[i].x += projectiles[i].velocity_x;
        projectiles[i].y += projectiles[i].velocity_y;

        if (projectiles[i].x + projectiles[i].width < 0.0f ||
            projectiles[i].x > screen_width ||
            projectiles[i].y + projectiles[i].height < 0.0f ||
            projectiles[i].y > screen_height) {
            projectiles[i].active = false;
        }
    }
}

void projectiles_draw(const Projectile projectiles[])
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        ALLEGRO_COLOR color;

        if (!projectiles[i].active) {
            continue;
        }

        color = projectiles[i].owner == PROJECTILE_PLAYER
                    ? al_map_rgb(255, 235, 80)
                    : al_map_rgb(255, 100, 80);

        al_draw_filled_rectangle(projectiles[i].x, projectiles[i].y,
                                 projectiles[i].x + projectiles[i].width,
                                 projectiles[i].y + projectiles[i].height,
                                 color);
    }
}
