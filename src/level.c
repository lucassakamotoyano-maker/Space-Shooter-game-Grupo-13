#include "level.h"

/*
 * A matriz representa uma formacao simples. Ela demonstra matrizes de forma
 * util: cada valor 1 indica uma posicao onde um inimigo sera criado.
 */
static const int ENEMY_FORMATION[FORMATION_ROWS][FORMATION_COLUMNS] = {
    {1, 0, 1, 0, 1},
    {0, 1, 0, 1, 0}
};

void level_configure(LevelConfig *config, Difficulty difficulty)
{
    config->difficulty = difficulty;

    if (difficulty == DIFFICULTY_HARD) {
        config->enemy_speed = 2.4f;
        config->enemy_bullet_speed = 4.0f;
        config->wave_delay = 150;
        config->boss_score = 1800;
        config->boss_health = 40;
        config->score_multiplier = 2;
    } else {
        config->enemy_speed = 1.7f;
        config->enemy_bullet_speed = 3.0f;
        config->wave_delay = 210;
        config->boss_score = 1200;
        config->boss_health = 28;
        config->score_multiplier = 1;
    }
}

Difficulty level_toggle_difficulty(Difficulty difficulty)
{
    return difficulty == DIFFICULTY_EASY ? DIFFICULTY_HARD : DIFFICULTY_EASY;
}

const char *level_difficulty_name(Difficulty difficulty)
{
    return difficulty == DIFFICULTY_HARD ? "DIFICIL" : "FACIL";
}

bool level_formation_has_enemy(int row, int column)
{
    if (row < 0 || row >= FORMATION_ROWS ||
        column < 0 || column >= FORMATION_COLUMNS) {
        return false;
    }

    return ENEMY_FORMATION[row][column] == 1;
}
