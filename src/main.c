#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "collision.h"
#include "enemy.h"
#include "player.h"
#include "projectile.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FPS 60.0

static void must_init(bool success, const char *description)
{
    if (success) {
        return;
    }

    fprintf(stderr, "Falha ao inicializar %s.\n", description);
    exit(EXIT_FAILURE);
}

int main(void)
{
    must_init(al_init(), "Allegro");
    must_init(al_install_keyboard(), "teclado");
    must_init(al_init_primitives_addon(), "primitivas");

    ALLEGRO_DISPLAY *display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / FPS);
    ALLEGRO_FONT *font = al_create_builtin_font();

    must_init(display != NULL, "display");
    must_init(queue != NULL, "fila de eventos");
    must_init(timer != NULL, "timer");
    must_init(font != NULL, "fonte");

    al_set_window_title(display, "Space Shooter - Protótipo");
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool keys[ALLEGRO_KEY_MAX] = {false};
    bool running = true;
    bool redraw = true;
    int score = 0;
    ALLEGRO_EVENT event;

    Player player;
    Projectile projectiles[MAX_PROJECTILES];
    EnemySystem enemies;

    srand((unsigned int)time(NULL));
    player_init(&player, SCREEN_WIDTH, SCREEN_HEIGHT);
    projectiles_init(projectiles);
    enemies_init(&enemies);

    al_start_timer(timer);

    /*
     * Following Allegro Vivace, game state changes only on timer events.
     * Rendering is separate and happens only after pending events are handled.
     */
    while (running) {
        al_wait_for_event(queue, &event);

        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                running = false;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                keys[event.keyboard.keycode] = true;
                if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                    running = false;
                }
                break;

            case ALLEGRO_EVENT_KEY_UP:
                keys[event.keyboard.keycode] = false;
                break;

            case ALLEGRO_EVENT_TIMER:
                player_update(&player, keys, SCREEN_WIDTH, SCREEN_HEIGHT);

                if (keys[ALLEGRO_KEY_SPACE] && player_can_shoot(&player)) {
                    if (projectile_spawn(projectiles, player.x + player.width / 2.0f,
                                         player.y)) {
                        player_mark_shot(&player);
                    }
                }

                projectiles_update(projectiles);
                enemies_update(&enemies, SCREEN_WIDTH, SCREEN_HEIGHT);
                score += collision_process(projectiles, enemies.items) * 100;
                redraw = true;
                break;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            redraw = false;
            al_clear_to_color(al_map_rgb(5, 8, 20));

            player_draw(&player);
            projectiles_draw(projectiles);
            enemies_draw(&enemies);

            al_draw_textf(font, al_map_rgb(255, 255, 255), 12, 12, 0,
                          "Score: %d", score);
            al_draw_text(font, al_map_rgb(170, 180, 210), SCREEN_WIDTH - 12, 12,
                         ALLEGRO_ALIGN_RIGHT, "WASD/Setas: mover | Espaço: atirar");

            al_flip_display();
        }
    }

    al_destroy_font(font);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_display(display);
    al_shutdown_primitives_addon();

    return 0;
}
