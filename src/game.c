#include "game.h"

#include <allegro5/allegro.h>

#include "collision.h"

static void draw_centered_text(ALLEGRO_FONT *font, ALLEGRO_COLOR color,
                               float y, const char *text)
{
    al_draw_text(font, color, SCREEN_WIDTH / 2.0f, y, ALLEGRO_ALIGN_CENTER, text);
}

void game_init(Game *game)
{
    game->state = GAME_START_SCREEN;
    game->score = 0;
    player_init(&game->player, SCREEN_WIDTH, SCREEN_HEIGHT);
    projectiles_init(game->projectiles);
    enemies_init(&game->enemies);
}

void game_start(Game *game)
{
    if (game->state == GAME_PLAYING) {
        return;
    }

    game->state = GAME_PLAYING;
    game->score = 0;
    player_init(&game->player, SCREEN_WIDTH, SCREEN_HEIGHT);
    projectiles_init(game->projectiles);
    enemies_init(&game->enemies);
}

void game_update(Game *game, const bool keys[])
{
    if (game->state != GAME_PLAYING) {
        return;
    }

    player_update(&game->player, keys, SCREEN_WIDTH, SCREEN_HEIGHT);

    if (player_can_shoot(&game->player)) {
        float shot_x = game->player.x + game->player.width / 2.0f;
        if (projectile_spawn(game->projectiles, shot_x, game->player.y)) {
            player_mark_shot(&game->player);
        }
    }

    projectiles_update(game->projectiles);
    enemies_update(&game->enemies, SCREEN_WIDTH, SCREEN_HEIGHT);

    game->score += collision_process_projectiles(game->projectiles,
                                                  game->enemies.items) * 100;

    if (collision_process_player(&game->player, game->enemies.items)) {
        player_take_hit(&game->player);
        if (game->player.lives == 0) {
            game->state = GAME_OVER;
        }
    }
}

void game_draw(const Game *game, ALLEGRO_FONT *font)
{
    al_clear_to_color(al_map_rgb(5, 8, 20));

    if (game->state == GAME_START_SCREEN) {
        draw_centered_text(font, al_map_rgb(100, 200, 255), 180,
                           "SPACE SHOOTER");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 220,
                           "Pressione ENTER para iniciar");
        draw_centered_text(font, al_map_rgb(170, 180, 210), 250,
                           "WASD ou setas para mover");
        return;
    }

    player_draw(&game->player);
    projectiles_draw(game->projectiles);
    enemies_draw(&game->enemies);

    al_draw_textf(font, al_map_rgb(255, 255, 255), 12, 12, 0,
                  "Score: %d", game->score);
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH - 12, 12,
                  ALLEGRO_ALIGN_RIGHT, "Vidas: %d", game->player.lives);

    if (game->state == GAME_OVER) {
        draw_centered_text(font, al_map_rgb(255, 90, 100), 205, "GAME OVER");
        draw_centered_text(font, al_map_rgb(255, 255, 255), 235,
                           "ENTER: reiniciar | ESC: sair");
    }
}
