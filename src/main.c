#include <allegro5/allegro.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"

static void must_init(bool success, const char *description)
{
    if (success) {
        return;
    }

    fprintf(stderr, "Falha ao inicializar %s.\n", description);
    exit(EXIT_FAILURE);
}

static ALLEGRO_SAMPLE *load_optional_background_sound(void)
{
    ALLEGRO_SAMPLE *sample = al_load_sample("sons/sound.wav");

    if (sample == NULL) {
        sample = al_load_sample("../../sons/sound.wav");
    }

    return sample;
}

int main(void)
{
    ALLEGRO_SAMPLE *background_sound = NULL;

    must_init(al_init(), "Allegro");
    must_init(al_install_keyboard(), "teclado");
    must_init(al_init_primitives_addon(), "primitivas");

    /*
     * O audio e opcional: se o dispositivo ou arquivo falhar, o jogo continua.
     * Isso evita que um problema de som impeça a avaliacao do gameplay.
     */
    if (al_install_audio() && al_init_acodec_addon() && al_reserve_samples(1)) {
        background_sound = load_optional_background_sound();
        if (background_sound != NULL) {
            al_play_sample(background_sound, 0.25f, 0.0f, 1.0f,
                           ALLEGRO_PLAYMODE_LOOP, NULL);
        }
    }

    ALLEGRO_DISPLAY *display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / FPS);
    ALLEGRO_FONT *font = al_create_builtin_font();

    must_init(display != NULL, "janela");
    must_init(queue != NULL, "fila de eventos");
    must_init(timer != NULL, "temporizador");
    must_init(font != NULL, "fonte");

    al_set_window_title(display, "Space Shooter - Grupo 13");
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool keys[ALLEGRO_KEY_MAX] = {false};
    bool running = true;
    bool redraw = true;
    ALLEGRO_EVENT event;
    Game game;

    srand((unsigned int)time(NULL));
    game_init(&game);
    al_start_timer(timer);

    /*
     * Padrao Allegro Vivace: eventos controlam entrada, o timer atualiza toda
     * a logica e o desenho ocorre somente quando a fila de eventos esvazia.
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
                } else {
                    game_handle_key_down(&game, event.keyboard.keycode);
                }
                break;

            case ALLEGRO_EVENT_KEY_UP:
                keys[event.keyboard.keycode] = false;
                break;

            case ALLEGRO_EVENT_TIMER:
                game_update(&game, keys);
                redraw = true;
                break;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            redraw = false;
            game_draw(&game, font);
            al_flip_display();
        }
    }

    if (background_sound != NULL) {
        al_stop_samples();
        al_destroy_sample(background_sound);
    }
    al_destroy_font(font);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_display(display);
    al_shutdown_primitives_addon();

    return 0;
}
