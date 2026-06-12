#include "projectile.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

void projectiles_init(Projectile projectiles[])
{
    /* A fixed reusable pool keeps allocation out of the frame update loop. */
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        projectiles[i].active = false;
    }
}

bool projectile_spawn(Projectile projectiles[], float center_x, float y)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].active) {
            projectiles[i].width = 4.0f;
            projectiles[i].height = 12.0f;
            projectiles[i].x = center_x - projectiles[i].width / 2.0f;
            projectiles[i].y = y - projectiles[i].height;
            projectiles[i].speed = 7.0f;
            projectiles[i].active = true;
            return true;
        }
    }

    return false;
}

void projectiles_update(Projectile projectiles[])
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].active) {
            continue;
        }

        projectiles[i].y -= projectiles[i].speed;
        if (projectiles[i].y + projectiles[i].height < 0.0f) {
            projectiles[i].active = false;
        }
    }
}

void projectiles_draw(const Projectile projectiles[])
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].active) {
            continue;
        }

        al_draw_filled_rectangle(projectiles[i].x, projectiles[i].y,
                                 projectiles[i].x + projectiles[i].width,
                                 projectiles[i].y + projectiles[i].height,
                                 al_map_rgb(255, 235, 80));
    }
}
