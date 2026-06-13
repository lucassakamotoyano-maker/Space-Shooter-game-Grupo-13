#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float speed;
    int lives;
    int shot_cooldown;
} Player;

void player_init(Player *player, int screen_width, int screen_height);
void player_update(Player *player, const bool keys[], int screen_width, int screen_height);
bool player_can_shoot(const Player *player);
void player_mark_shot(Player *player);
void player_take_hit(Player *player);
void player_draw(const Player *player);

#endif
