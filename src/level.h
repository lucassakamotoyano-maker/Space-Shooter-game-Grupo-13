#ifndef LEVEL_H
#define LEVEL_H

#include <stdbool.h>

#define FORMATION_ROWS 2
#define FORMATION_COLUMNS 5

typedef enum {
    DIFFICULTY_EASY,
    DIFFICULTY_HARD
} Difficulty;

typedef struct {
    Difficulty difficulty;
    float enemy_speed;
    float enemy_bullet_speed;
    int wave_delay;
    int boss_score;
    int boss_health;
    int score_multiplier;
} LevelConfig;

void level_configure(LevelConfig *config, Difficulty difficulty);
Difficulty level_toggle_difficulty(Difficulty difficulty);
const char *level_difficulty_name(Difficulty difficulty);
bool level_formation_has_enemy(int row, int column);

#endif
