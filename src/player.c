#include "player.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

#define STANDARD_SHOT_DELAY 15
#define POWER_SHOT_DELAY 11
#define INVINCIBILITY_FRAMES 90

void player_init(Player *player, int screen_width, int screen_height)
{
    player->width = 32.0f;
    player->height = 28.0f;
    player->x = (screen_width - player->width) / 2.0f;
    player->y = screen_height - player->height - 24.0f;
    player->speed = 4.0f;
    player->lives = PLAYER_MAX_LIVES;
    player->shot_cooldown = 0;
    player->invincibility_timer = 0;
}

void player_update(Player *player, const bool keys[], int screen_width, int screen_height)
{
    if (keys[ALLEGRO_KEY_A] || keys[ALLEGRO_KEY_LEFT]) {
        player->x -= player->speed;
    }
    if (keys[ALLEGRO_KEY_D] || keys[ALLEGRO_KEY_RIGHT]) {
        player->x += player->speed;
    }
    if (keys[ALLEGRO_KEY_W] || keys[ALLEGRO_KEY_UP]) {
        player->y -= player->speed;
    }
    if (keys[ALLEGRO_KEY_S] || keys[ALLEGRO_KEY_DOWN]) {
        player->y += player->speed;
    }

    if (player->x < 0.0f) {
        player->x = 0.0f;
    }
    if (player->x > screen_width - player->width) {
        player->x = screen_width - player->width;
    }
    if (player->y < 0.0f) {
        player->y = 0.0f;
    }
    if (player->y > screen_height - player->height) {
        player->y = screen_height - player->height;
    }

    if (player->shot_cooldown > 0) {
        player->shot_cooldown--;
    }
    if (player->invincibility_timer > 0) {
        player->invincibility_timer--;
    }
}

bool player_can_shoot(const Player *player)
{
    return player->shot_cooldown == 0;
}

void player_mark_shot(Player *player, bool power_mode)
{
    player->shot_cooldown = power_mode ? POWER_SHOT_DELAY : STANDARD_SHOT_DELAY;
}

bool player_take_hit(Player *player)
{
    if (player->invincibility_timer > 0 || player->lives == 0) {
        return false;
    }

    player->lives--;
    player->invincibility_timer = INVINCIBILITY_FRAMES;
    return true;
}

bool player_heal(Player *player)
{
    if (player->lives >= PLAYER_MAX_LIVES) {
        return false;
    }

    player->lives++;
    return true;
}

void player_draw(const Player *player)
{
    float center_x = player->x + player->width / 2.0f;

    if (player->invincibility_timer > 0 &&
        (player->invincibility_timer / 5) % 2 == 0) {
        return;
    }

    al_draw_filled_triangle(center_x, player->y,
                            player->x, player->y + player->height,
                            player->x + player->width, player->y + player->height,
                            al_map_rgb(70, 180, 255));
    al_draw_filled_rectangle(center_x - 4.0f, player->y + 12.0f,
                             center_x + 4.0f, player->y + player->height,
                             al_map_rgb(230, 245, 255));
}
