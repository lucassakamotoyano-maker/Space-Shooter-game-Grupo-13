#include "game.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <stdlib.h>

#include "collision.h"
#include "save.h"

#define RANKING_FILE "ranking.txt"
#define POWER_MODE_SCORE 700
#define HEALING_SPAWN_DELAY 600
#define BOSS_SCORE_BONUS 2000

static void draw_centered_text(ALLEGRO_FONT *font, ALLEGRO_COLOR color,
                               float y, const char *text)
{
    al_draw_text(font, color, SCREEN_WIDTH / 2.0f, y, ALLEGRO_ALIGN_CENTER, text);
}

static void healing_init(HealingItem *item)
{
    item->width = 22.0f;
    item->height = 22.0f;
    item->speed = 2.0f;
    item->spawn_timer = HEALING_SPAWN_DELAY;
    item->active = false;
}

static void healing_update(HealingItem *item, Player *player)
{
    if (item->active) {
        item->y += item->speed;
        if (item->y > SCREEN_HEIGHT) {
            item->active = false;
            item->spawn_timer = HEALING_SPAWN_DELAY;
        }
        return;
    }

    if (item->spawn_timer > 0) {
        item->spawn_timer--;
    }

    if (item->spawn_timer == 0 && player->lives < PLAYER_MAX_LIVES) {
        item->x = (float)(rand() % (SCREEN_WIDTH - (int)item->width));
        item->y = -item->height;
        item->active = true;
    }
}

static void healing_process_collision(HealingItem *item, Player *player)
{
    if (!item->active) {
        return;
    }

    if (rectangles_collide(player->x, player->y, player->width, player->height,
                           item->x, item->y, item->width, item->height)) {
        player_heal(player);
        item->active = false;
        item->spawn_timer = HEALING_SPAWN_DELAY;
    }
}

static void healing_draw(const HealingItem *item)
{
    if (!item->active) {
        return;
    }

    al_draw_filled_rounded_rectangle(item->x, item->y,
                                     item->x + item->width,
                                     item->y + item->height,
                                     5.0f, 5.0f, al_map_rgb(70, 210, 110));
    al_draw_filled_rectangle(item->x + 8.0f, item->y + 3.0f,
                             item->x + 14.0f, item->y + 19.0f,
                             al_map_rgb(240, 255, 245));
    al_draw_filled_rectangle(item->x + 3.0f, item->y + 8.0f,
                             item->x + 19.0f, item->y + 14.0f,
                             al_map_rgb(240, 255, 245));
}

static void game_start(Game *game)
{
    level_configure(&game->level, game->selected_difficulty);
    game->state = GAME_PLAYING;
    game->score = 0;
    game->boss_spawned = false;
    player_init(&game->player, SCREEN_WIDTH, SCREEN_HEIGHT);
    projectiles_init(game->projectiles);
    enemies_init(&game->enemies);
    healing_init(&game->healing_item);
}

static void game_finish(Game *game, GameState final_state)
{
    game->state = final_state;
    ranking_append(RANKING_FILE, "PLAYER", game->score);

    if (game->score > game->high_score) {
        game->high_score = game->score;
    }
}

static void game_fire_player(Game *game)
{
    float center_x = game->player.x + game->player.width / 2.0f;
    bool power_mode = game->score >= POWER_MODE_SCORE;
    bool shot_created;

    if (power_mode) {
        bool left_shot = projectile_spawn_player(game->projectiles,
                                                  center_x - 8.0f,
                                                  game->player.y);
        bool right_shot = projectile_spawn_player(game->projectiles,
                                                   center_x + 8.0f,
                                                   game->player.y);
        shot_created = left_shot || right_shot;
    } else {
        shot_created = projectile_spawn_player(game->projectiles,
                                                center_x, game->player.y);
    }

    if (shot_created) {
        player_mark_shot(&game->player, power_mode);
    }
}

void game_init(Game *game)
{
    game->state = GAME_MENU;
    game->selected_difficulty = DIFFICULTY_EASY;
    level_configure(&game->level, game->selected_difficulty);
    game->score = 0;
    game->high_score = ranking_best_score(RANKING_FILE);
    game->boss_spawned = false;
    player_init(&game->player, SCREEN_WIDTH, SCREEN_HEIGHT);
    projectiles_init(game->projectiles);
    enemies_init(&game->enemies);
    healing_init(&game->healing_item);
}

void game_handle_key_down(Game *game, int keycode)
{
    if (keycode == ALLEGRO_KEY_ENTER &&
        (game->state == GAME_MENU ||
         game->state == GAME_OVER ||
         game->state == GAME_VICTORY)) {
        game_start(game);
    } else if (keycode == ALLEGRO_KEY_P && game->state == GAME_PLAYING) {
        game->state = GAME_PAUSED;
    } else if (keycode == ALLEGRO_KEY_P && game->state == GAME_PAUSED) {
        game->state = GAME_PLAYING;
    } else if (keycode == ALLEGRO_KEY_D && game->state == GAME_MENU) {
        game->selected_difficulty =
            level_toggle_difficulty(game->selected_difficulty);
        level_configure(&game->level, game->selected_difficulty);
    }
}

void game_update(Game *game, const bool keys[])
{
    AttackResult attack_result;

    if (game->state != GAME_PLAYING) {
        return;
    }

    player_update(&game->player, keys, SCREEN_WIDTH, SCREEN_HEIGHT);

    if (player_can_shoot(&game->player)) {
        game_fire_player(game);
    }

    projectiles_update(game->projectiles, SCREEN_WIDTH, SCREEN_HEIGHT);
    enemies_update(&game->enemies, &game->level, game->projectiles,
                   SCREEN_WIDTH, SCREEN_HEIGHT);
    healing_update(&game->healing_item, &game->player);

    attack_result = collision_process_player_attacks(game->projectiles,
                                                      &game->enemies);
    game->score += attack_result.enemies_destroyed * 100 *
                   game->level.score_multiplier;

    if (!game->boss_spawned && game->score >= game->level.boss_score) {
        boss_spawn(&game->enemies, &game->level, SCREEN_WIDTH);
        game->boss_spawned = true;
    }

    if (attack_result.boss_defeated) {
        game->score += BOSS_SCORE_BONUS * game->level.score_multiplier;
        game_finish(game, GAME_VICTORY);
        return;
    }

    collision_process_player_damage(&game->player, &game->enemies,
                                    game->projectiles);
    healing_process_collision(&game->healing_item, &game->player);

    if (game->player.lives == 0) {
        game_finish(game, GAME_OVER);
    }
}

void game_draw(const Game *game, ALLEGRO_FONT *font)
{
    al_clear_to_color(al_map_rgb(5, 8, 20));

    if (game->state == GAME_MENU) {
        draw_centered_text(font, al_map_rgb(100, 200, 255), 130,
                           "SPACE SHOOTER - GRUPO 13");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 185,
                           "ENTER: iniciar");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 215,
                           "D: trocar dificuldade");
        al_draw_textf(font, al_map_rgb(255, 230, 100), SCREEN_WIDTH / 2.0f, 250,
                      ALLEGRO_ALIGN_CENTER, "Dificuldade: %s",
                      level_difficulty_name(game->selected_difficulty));
        al_draw_textf(font, al_map_rgb(180, 190, 220), SCREEN_WIDTH / 2.0f, 285,
                      ALLEGRO_ALIGN_CENTER, "Recorde salvo: %d", game->high_score);
        draw_centered_text(font, al_map_rgb(170, 180, 210), 330,
                           "WASD/setas: mover | P: pausar | ESC: sair");
        return;
    }

    player_draw(&game->player);
    projectiles_draw(game->projectiles);
    enemies_draw(&game->enemies);
    healing_draw(&game->healing_item);

    al_draw_textf(font, al_map_rgb(255, 255, 255), 12, 12, 0,
                  "Score: %d", game->score);
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH - 12, 12,
                  ALLEGRO_ALIGN_RIGHT, "Vidas: %d", game->player.lives);
    al_draw_textf(font, al_map_rgb(180, 190, 220), 12, 32, 0,
                  "Onda: %d | %s | Arma: %s",
                  game->enemies.wave_number,
                  level_difficulty_name(game->level.difficulty),
                  game->score >= POWER_MODE_SCORE ? "POWER" : "STANDARD");

    if (game->enemies.boss.active) {
        float health_ratio = (float)game->enemies.boss.health /
                             (float)game->enemies.boss.max_health;
        al_draw_filled_rectangle(170, 55, 470, 70, al_map_rgb(70, 35, 80));
        al_draw_filled_rectangle(170, 55, 170 + 300 * health_ratio, 70,
                                 al_map_rgb(210, 70, 210));
        draw_centered_text(font, al_map_rgb(255, 255, 255), 75, "BOSS");
    }

    if (game->state == GAME_PAUSED) {
        draw_centered_text(font, al_map_rgb(255, 230, 100), 215, "PAUSADO");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 245,
                           "Pressione P para continuar");
    } else if (game->state == GAME_OVER) {
        draw_centered_text(font, al_map_rgb(255, 90, 100), 205, "GAME OVER");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 235,
                           "ENTER: reiniciar | ESC: sair");
    } else if (game->state == GAME_VICTORY) {
        draw_centered_text(font, al_map_rgb(100, 255, 150), 205,
                           "VITORIA! BOSS DERROTADO");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 235,
                           "ENTER: jogar novamente | ESC: sair");
    }
}
