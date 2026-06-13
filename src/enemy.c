#include "enemy.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

static void enemy_spawn(EnemySystem *system, float x, float y, float speed,
                        int shot_timer)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!system->items[i].active) {
            system->items[i].x = x;
            system->items[i].y = y;
            system->items[i].width = 30.0f;
            system->items[i].height = 22.0f;
            system->items[i].speed = speed;
            system->items[i].shot_timer = shot_timer;
            system->items[i].active = true;
            return;
        }
    }
}

static void enemy_spawn_wave(EnemySystem *system, const LevelConfig *level,
                             int screen_width)
{
    const float spacing = 78.0f;
    const float first_x = (screen_width - spacing * FORMATION_COLUMNS) / 2.0f + 25.0f;

    for (int row = 0; row < FORMATION_ROWS; row++) {
        for (int column = 0; column < FORMATION_COLUMNS; column++) {
            if (level_formation_has_enemy(row, column)) {
                float x = first_x + column * spacing;
                float y = -30.0f - row * 38.0f;
                float wave_bonus = system->wave_number * 0.08f;
                int shot_timer = 100 + row * 35 + column * 12;

                enemy_spawn(system, x, y, level->enemy_speed + wave_bonus,
                            shot_timer);
            }
        }
    }

    system->wave_number++;
}

void enemies_init(EnemySystem *system)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        system->items[i].active = false;
    }

    system->boss.active = false;
    system->wave_timer = 30;
    system->wave_number = 0;
}

void boss_spawn(EnemySystem *system, const LevelConfig *level, int screen_width)
{
    Boss *boss = &system->boss;

    boss->width = 120.0f;
    boss->height = 55.0f;
    boss->x = (screen_width - boss->width) / 2.0f;
    boss->y = 45.0f;
    boss->velocity_x = level->difficulty == DIFFICULTY_HARD ? 3.2f : 2.4f;
    boss->health = level->boss_health;
    boss->max_health = level->boss_health;
    boss->shot_timer = 30;
    boss->active = true;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        system->items[i].active = false;
    }
}

void enemies_update(EnemySystem *system, const LevelConfig *level,
                    Projectile projectiles[], int screen_width, int screen_height)
{
    if (system->boss.active) {
        Boss *boss = &system->boss;

        boss->x += boss->velocity_x;
        if (boss->x <= 0.0f || boss->x + boss->width >= screen_width) {
            boss->velocity_x = -boss->velocity_x;
        }

        boss->shot_timer--;
        if (boss->shot_timer <= 0) {
            projectile_spawn_enemy(projectiles, boss->x + boss->width / 2.0f,
                                   boss->y + boss->height, 0.0f,
                                   level->enemy_bullet_speed);
            projectile_spawn_enemy(projectiles, boss->x + 18.0f,
                                   boss->y + boss->height, -1.2f,
                                   level->enemy_bullet_speed);
            projectile_spawn_enemy(projectiles, boss->x + boss->width - 18.0f,
                                   boss->y + boss->height, 1.2f,
                                   level->enemy_bullet_speed);
            boss->shot_timer = level->difficulty == DIFFICULTY_HARD ? 35 : 50;
        }
        return;
    }

    system->wave_timer--;
    if (system->wave_timer <= 0) {
        enemy_spawn_wave(system, level, screen_width);
        system->wave_timer = level->wave_delay;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy *enemy = &system->items[i];

        if (!enemy->active) {
            continue;
        }

        enemy->y += enemy->speed;
        enemy->shot_timer--;

        if (enemy->shot_timer <= 0) {
            projectile_spawn_enemy(projectiles, enemy->x + enemy->width / 2.0f,
                                   enemy->y + enemy->height, 0.0f,
                                   level->enemy_bullet_speed);
            enemy->shot_timer = level->difficulty == DIFFICULTY_HARD ? 105 : 145;
        }

        if (enemy->y > screen_height) {
            enemy->active = false;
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

    if (system->boss.active) {
        const Boss *boss = &system->boss;
        al_draw_filled_rounded_rectangle(boss->x, boss->y,
                                         boss->x + boss->width,
                                         boss->y + boss->height,
                                         12.0f, 12.0f, al_map_rgb(150, 55, 210));
        al_draw_filled_circle(boss->x + boss->width / 2.0f,
                              boss->y + boss->height / 2.0f,
                              13.0f, al_map_rgb(255, 100, 180));
    }
}
