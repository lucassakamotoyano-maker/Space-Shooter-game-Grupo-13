#include "save.h"

#include <stdio.h>
#include <stdlib.h>

RankingEntry *ranking_load(const char *file_name, int *entry_count)
{
    FILE *file = fopen(file_name, "r");
    RankingEntry *entries = NULL;
    int capacity = 4;
    int read_result;

    *entry_count = 0;
    if (file == NULL) {
        return NULL;
    }

    entries = malloc((size_t)capacity * sizeof(RankingEntry));
    if (entries == NULL) {
        fclose(file);
        return NULL;
    }

    /*
     * O do-while e usado porque tentamos ler pelo menos uma linha. Se o
     * arquivo estiver vazio, fscanf falha com seguranca e o vetor fica vazio.
     */
    do {
        RankingEntry entry;
        read_result = fscanf(file, "%31s %d", entry.player_name, &entry.score);

        if (read_result == 2) {
            if (*entry_count == capacity) {
                capacity *= 2;
                RankingEntry *larger_entries =
                    realloc(entries, (size_t)capacity * sizeof(RankingEntry));

                if (larger_entries == NULL) {
                    free(entries);
                    fclose(file);
                    *entry_count = 0;
                    return NULL;
                }
                entries = larger_entries;
            }

            entries[*entry_count] = entry;
            (*entry_count)++;
        }
    } while (read_result == 2);

    fclose(file);
    return entries;
}

int ranking_best_score(const char *file_name)
{
    int entry_count;
    int best_score = 0;
    RankingEntry *entries = ranking_load(file_name, &entry_count);

    for (int i = 0; i < entry_count; i++) {
        if (entries[i].score > best_score) {
            best_score = entries[i].score;
        }
    }

    free(entries);
    return best_score;
}

void ranking_append(const char *file_name, const char *player_name, int score)
{
    FILE *file = fopen(file_name, "a");

    if (file == NULL) {
        return;
    }

    fprintf(file, "%s %d\n", player_name, score);
    fclose(file);
}
