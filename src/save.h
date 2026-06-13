#ifndef SAVE_H
#define SAVE_H

#define PLAYER_NAME_LENGTH 32

typedef struct {
    char player_name[PLAYER_NAME_LENGTH];
    int score;
} RankingEntry;

RankingEntry *ranking_load(const char *file_name, int *entry_count);
int ranking_best_score(const char *file_name);
void ranking_append(const char *file_name, const char *player_name, int score);

#endif
