#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>

#define MAX_ENEMIES 32

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float speed;
    bool active;
} Enemy;

/* O vetor fixo reutiliza posicoes inativas e evita alocacoes durante o jogo. */
typedef struct {
    Enemy items[MAX_ENEMIES];
    int spawn_timer;
} EnemySystem;

void enemies_init(EnemySystem *system);
void enemies_update(EnemySystem *system, int screen_width, int screen_height);
void enemies_draw(const EnemySystem *system);

#endif
