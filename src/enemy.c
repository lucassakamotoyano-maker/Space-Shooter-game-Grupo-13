#include "enemy.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <stdlib.h>

#define ENEMY_SPAWN_DELAY 45

static void enemy_spawn(EnemySystem *system, int screen_width)
{
    /* Reuse the first inactive slot, following the entity-pool pattern in Vivace. */
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!system->items[i].active) {
            Enemy *enemy = &system->items[i];

            enemy->width = 30.0f;
            enemy->height = 22.0f;
            enemy->x = (float)(rand() % (screen_width - (int)enemy->width));
            enemy->y = -enemy->height;
            enemy->speed = 1.5f + (float)(rand() % 16) / 10.0f;
            enemy->active = true;
            return;
        }
    }
}

void enemies_init(EnemySystem *system)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        system->items[i].active = false;
    }
    system->spawn_timer = ENEMY_SPAWN_DELAY;
}

void enemies_update(EnemySystem *system, int screen_width, int screen_height)
{
    system->spawn_timer--;
    if (system->spawn_timer <= 0) {
        enemy_spawn(system, screen_width);
        system->spawn_timer = ENEMY_SPAWN_DELAY;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!system->items[i].active) {
            continue;
        }

        system->items[i].y += system->items[i].speed;
        if (system->items[i].y > screen_height) {
            system->items[i].active = false;
        }
    }
}

void enemies_draw(const EnemySystem *system)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        const Enemy *enemy = &system->items[i];

        if (!enemy->active) {
            continue;
        }

        al_draw_filled_rounded_rectangle(enemy->x, enemy->y,
                                         enemy->x + enemy->width,
                                         enemy->y + enemy->height,
                                         5.0f, 5.0f, al_map_rgb(235, 70, 95));
        al_draw_filled_circle(enemy->x + 8.0f, enemy->y + 10.0f, 3.0f,
                              al_map_rgb(255, 230, 120));
        al_draw_filled_circle(enemy->x + enemy->width - 8.0f, enemy->y + 10.0f,
                              3.0f, al_map_rgb(255, 230, 120));
    }
}
