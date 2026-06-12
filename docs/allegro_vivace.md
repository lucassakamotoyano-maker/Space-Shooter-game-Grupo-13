There's already quite a lot going on here, so let's explain it. Copy the above code into your text editor or IDE and view it in parallel to this page if you can; this'll help you keep track and try out your own modifications.

Header files
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
Allegro consists of a core library with various addons. Most games written with Allegro make use of several of the addons.

Allegro's core doesn't include the facility to render text, so for our "hello world" program, we include the font addon.

Initialization
The first portion of the code sets up the bits of Allegro that are necessary to display the window, show the "hello world" text, and then quit when the user presses a key.

al_init();
Allegro has to set up some bare essentials before you use any of its functions - with some exceptions. al_init() does this.

al_install_keyboard();
Believe it or not, accepting keyboard input to your program isn't mandatory! al_install_keyboard() enables keyboard input.

ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
We need a timer and an event queue to ensure the game runs at a consistent speed; we'll come back to this later on.

For bonus points, figure out what 1.0 / 30.0 is referring to...

ALLEGRO_DISPLAY* disp = al_create_display(320, 200);
al_create_display() tells Allegro to create a 320x200 pixel window. Try doubling the numbers, then recompile and note the change in size.

If you're on a newer Mac with a retina display, the window - and the "hello world" text - may be very small! Fret not, we'll remedy this later on.

ALLEGRO_FONT* font = al_create_builtin_font();
Allegro can read in various font formats (including TTF) - but for simplicity's sake, we've used the built-in pixel font that comes with it.

al_register_event_source(queue, al_get_keyboard_event_source());
al_register_event_source(queue, al_get_display_event_source(disp));
al_register_event_source(queue, al_get_timer_event_source(timer));
We'll get on to Allegro's events system shortly. Our calls to al_register_event_source() effectively say that we're interested in reacting to keyboard and display events in addition to the timer we set up earlier.

The main loop
The vast majority of games implement a main loop. True to its word, it's a piece of code that loops continuously and has the following responsibilities:

Accept input from the player (if given).
Advance the game's variables by a single frame - this is often called the game logic.
Render the graphics according to the variables.
These don't always happen in precisely the same order. The important thing is that the game calculates what'll happen within the next frame, and - ideally - renders that frame to the screen before it's time to calculate the frame after that.

If the draw isn't quick enough, you'll get frameskip. This won't be a concern when we're just writing "hello" to the screen over and over again though!

bool redraw = true;
ALLEGRO_EVENT event;

al_start_timer(timer);
while(1)
{
    // ...
The loop begins here. You'll notice that we started the timer just before the loop began.

al_wait_for_event(queue, &event);
At this point, your program's running process will block until something relevant happens.

You'll recall that we used al_register_event_source() above; this was to ensure that when the user presses a key or that it's time to advance a frame, al_wait_for_event() will stop blocking and return. The event variable will then contain useful information on what just happened.

if(event.type == ALLEGRO_EVENT_TIMER)
    redraw = true;
So, now we can see what the event was. In this case, if the timer fired an event - which it does once every 1/30th of a second - it's time to advance a frame. This means our game will aim to run at 30 frames per second.

But, because absolutely nothing in the "hello world" program changes between frames, we only need to set the redraw flag. We'll use that later on.

else if((event.type == ALLEGRO_EVENT_KEY_DOWN) || (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE))
    break;
As you can see, there are two conditions here that will cause the loop to break:

ALLEGRO_EVENT_KEY_DOWN: the user just pressed a key
ALLEGRO_EVENT_DISPLAY_CLOSE: normally this means the user clicked the × button on the window
Have a look at the while loop in context; you'll notice that once the loop is broken, the program more or less immediately quits. That's our "press any key to exit" mechanism sorted!

if(redraw && al_is_event_queue_empty(queue))
{
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");
    al_flip_display();

    redraw = false;
}
If the program hasn't rendered a frame since its "advance-one-frame" logic last executed - and there aren't any other events left to deal with - it's time to execute what is traditionally the most compute-intensive part of the game: the rendering itself.

Here, al_clear_to_color() clears the screen to black, al_draw_text() draws Hello world! in white to the top-left corner of the window, and finally al_flip_display() commits the result. We then reset the redraw flag until it's time to draw the next frame.

Also worth mentioning is al_map_rgb() - this is used to pick colors. The three values passed to it are (trivially) red, green, blue on a scale of 0 to 255.

Try changing:

...the background and text colors to something other than black.
...the text itself.
...where the text appears in the window. (Hint)
Shutdown
al_destroy_font(font);
al_destroy_display(disp);
al_destroy_timer(timer);
al_destroy_event_queue(queue);

return 0;
Once the user has pressed a key or hit the × button on the window, all that's left to do is clean up the resources we created during the initialization. Nothing more to see here. return 0;

We've covered quite a lot with the "hello world" example, but there are already some things that'll need changing if we want to go beyond a simple greeting.

Perhaps most importantly, we aren't performing any checks in our initialization - which means the program could crash without explanation in the case of a minor error!

So, let's spruce it up:
#include <stdio.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>

int main()
{
    if(!al_init())
    {
        printf("couldn't initialize allegro\n");
        return 1;
    }

    if(!al_install_keyboard())
    {
        printf("couldn't initialize keyboard\n");
        return 1;
    }

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    if(!timer)
    {
        printf("couldn't initialize timer\n");
        return 1;
    }

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    if(!queue)
    {
        printf("couldn't initialize queue\n");
        return 1;
    }

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    if(!disp)
    {
        printf("couldn't initialize display\n");
        return 1;
    }

    ALLEGRO_FONT* font = al_create_builtin_font();
    if(!font)
    {
        printf("couldn't initialize font\n");
        return 1;
    }

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");
            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
#include <stdio.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>

int main()
{
    if(!al_init())
    {
        printf("couldn't initialize allegro\n");
        return 1;
    }

    if(!al_install_keyboard())
    {
        printf("couldn't initialize keyboard\n");
        return 1;
    }

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    if(!timer)
    {
        printf("couldn't initialize timer\n");
        return 1;
    }

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    if(!queue)
    {
        printf("couldn't initialize queue\n");
        return 1;
    }

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    if(!disp)
    {
        printf("couldn't initialize display\n");
        return 1;
    }

    ALLEGRO_FONT* font = al_create_builtin_font();
    if(!font)
    {
        printf("couldn't initialize font\n");
        return 1;
    }

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");
            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
#include <stdio.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>

int main()
{
    if(!al_init())
    {
        printf("couldn't initialize allegro\n");
        return 1;
    }

    if(!al_install_keyboard())
    {
        printf("couldn't initialize keyboard\n");
        return 1;
    }

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    if(!timer)
    {
        printf("couldn't initialize timer\n");
        return 1;
    }

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    if(!queue)
    {
        printf("couldn't initialize queue\n");
        return 1;
    }

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    if(!disp)
    {
        printf("couldn't initialize display\n");
        return 1;
    }

    ALLEGRO_FONT* font = al_create_builtin_font();
    if(!font)
    {
        printf("couldn't initialize font\n");
        return 1;
    }

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");
            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
We're already up to a beefy 91 lines of code! The eagle-eyed among you may have noticed that we've also increased the resolution to 640x480, introduced a niftier switch statement to deal with events, and added a done variable.

Bonus points: why do we now need that variable?
Our program is soon to feature this rodent, so download the above image to the same directory as your hello.c file. Make sure it's saved as mysha.png.

Loading and displaying images
Load the image as part of your program's initialization by adding the following code before the main while loop starts:

ALLEGRO_BITMAP* mysha = al_load_bitmap("mysha.png");
if(!mysha)
{
    printf("couldn't load mysha\n");
    return 1;
}
At the end of the program, add a corresponding call to al_destroy_bitmap():

al_destroy_bitmap(mysha);

al_destroy_font(font);
al_destroy_display(disp);
al_destroy_timer(timer);
al_destroy_event_queue(queue);
Then compile and run your program. However, you should prepare yourself for disappointment; the program's window will immediately disappear and you'll note the printf() doing its job in your terminal window:

couldn't load mysha
The reason being: we need to use the image addon. You'll need to get used to applying addons as needed, and what better reason to learn than for a fluffy albino scavenger?

Applying an addon
Add allegro5/allegro_image.h as an include; you should now have four:

#include <stdio.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
Secondly, before the call to al_load_bitmap(), you'll need to use al_init_image_addon():

if(!al_init_image_addon())
{
    printf("couldn't initialize image addon\n");
    return 1;
}

ALLEGRO_BITMAP* mysha = al_load_bitmap("mysha.png");
// ...
Additionally, you'll need to keep a slightly-altered "compile and run" command to hand, as you'll need to instruct it to link the image addon.

If you're using Visual Studio, there's a GUI option for this. If not, this will most likely do the trick:

gcc hello.c -o hello $(pkg-config allegro-5 allegro_font-5 allegro_image-5 --libs --cflags)
./hello
Displaying the image
Now compile and run the program. There's Mysha!
(image of a rat)
Psyche - you've only loaded her. You must now render her! Update your render code by adding a call to al_draw_bitmap() above al_flip_display():

al_clear_to_color(al_map_rgb(0, 0, 0));
al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");

al_draw_bitmap(mysha, 100, 100, 0);

al_flip_display();
Then compile and run again. Mysha should grace you with her presence.
Try:

...changing Mysha's location in the window.
...moving Mysha to the same area as the "hello world" text.
...making the text appear on top of Mysha (it'll currently be underneath).
...changing Mysha's color.
Grab the code below once you're finished messing about.
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_image_addon(), "image addon");
    ALLEGRO_BITMAP* mysha = al_load_bitmap("mysha.png");
    must_init(mysha, "mysha");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");

            al_draw_bitmap(mysha, 100, 100, 0);

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_bitmap(mysha);
    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
This is so we can make sure we're all on the same page, but additionally to slim it down a bit. The code we've been working on will now have exceeded 100 lines - not that there's anything wrong with that number, but we're in the business of keeping things as concise as possible.

must_init(al_init(), "allegro");
So, we've added a helper function, must_init(), to make our initialization phase a bit less unruly with a slick check that each step executes successfully. If it doesn't, the failure is printed to the terminal and the program exits immediately - like what we had before with the multiple printf() and return statements.

Drawing primitives
In world of graphics programming, simple lines, shapes and points are referred to as primitives.

Allegro has an addon for these - so again, you'll need to include it. Append this to the list at the top of your code:

#include <allegro5/allegro_primitives.h>
Then you'll need to link it. Visual Studio users should do as they did for the image addon, but for primitives instead. Most other users can use the below commands to compile and run their program from this point on:

gcc hello.c -o hello $(pkg-config allegro-5 allegro_font-5 allegro_image-5 allegro_primitives-5 --libs --cflags)
./hello
Lurid colors
We're going to add various primitives to the screen such that it begins to look like early 90s cover art.

As with the image addon, the primitives addon needs initialization. Before the main loop starts, call al_init_primitives_addon():

must_init(al_init_primitives_addon(), "primitives");
Then add these lines just above al_flip_display():

al_draw_filled_triangle(35, 350, 85, 375, 35, 400, al_map_rgb_f(0, 1, 0));
al_draw_filled_rectangle(240, 260, 340, 340, al_map_rgba_f(0, 0, 0.5, 0.5));
al_draw_circle(450, 370, 30, al_map_rgb_f(1, 0, 1), 2);
al_draw_line(440, 110, 460, 210, al_map_rgb_f(1, 0, 0), 1);
al_draw_line(500, 220, 570, 200, al_map_rgb_f(1, 1, 0), 1);
Then compile and run:
Some things to note about the above:

We're using a variant of al_map_rgb() called al_map_rgb_f(). This takes floating point values instead when specifying a color, on a scale of 0 to 1 rather than 255. Not necessarily as precise, but more readable.
The rectangle over Mysha is translucent! We've done this with al_map_rgba_f(), which takes an extra argument for alpha (ie. opacity).
Try moving things around and adding more primitives. Have a look at the documentation for the primitives; there are far more functions to use.

Aside: a common error to make with the primitives functions is forgetting to use the filled variants to draw solid shapes. You'll notice that the circle is just an outline; you'll also have to specify a line thickness in these cases. Here, we've used 2.

Antialiasing
What's that we hear you say? "It's not smooth enough"?

al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
Try copying the above lines just prior to your call to al_create_display(). This will smooth the edges of primitives, but also any images you've drawn smaller or larger than their native size. (you'll see an example of the latter later on.)

Most graphics hardware these days will be fine with this - though there are some exceptions - for example, it's normally possible to force antialiasing on or off in one's graphics driver configuration.

All being well, things should get smoother.
See the documentation for al_set_new_display_option() and al_set_new_bitmap_flags() if you're curious.

More control
If you want to do much beyond drawing single-color primitives - such as rendering gradients or textured shapes - you'll need to use the low-level drawing routines. They aren't always as trivial to use, because they're only capable of drawing points, lines and triangles - but (as you may know) you can make any shape from multiple triangles - even circles in the world of CGI.

Let's use al_draw_prim() to put another rectangle on the screen. You'll need to pass it an array of ALLEGRO_VERTEX structs:

ALLEGRO_VERTEX v[] = {
    { .x = 210, .y = 320, .z = 0, .color = al_map_rgb_f(1, 0, 0) },
    { .x = 330, .y = 320, .z = 0, .color = al_map_rgb_f(0, 1, 0) },
    { .x = 210, .y = 420, .z = 0, .color = al_map_rgb_f(0, 0, 1) },
    { .x = 330, .y = 420, .z = 0, .color = al_map_rgb_f(1, 1, 0) },
};

al_draw_prim(v, NULL, NULL, 0, 4, ALLEGRO_PRIM_TRIANGLE_STRIP);
As you can see, this is a little more complex. It'll probably look familiar to those who've worked with 3D before - but if not, we're drawing a triangle strip using the four vertices that make up the rectangle.
Here's a recap:

View source
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_image_addon(), "image addon");
    ALLEGRO_BITMAP* mysha = al_load_bitmap("mysha.png");
    must_init(mysha, "mysha");

    must_init(al_init_primitives_addon(), "primitives");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "Hello world!");

            al_draw_bitmap(mysha, 100, 100, 0);

            al_draw_filled_triangle(35, 350, 85, 375, 35, 400, al_map_rgb_f(0, 1, 0));
            al_draw_filled_rectangle(240, 260, 340, 340, al_map_rgba_f(0, 0, 0.5, 0.5));
            al_draw_circle(450, 370, 30, al_map_rgb_f(1, 0, 1), 2);
            al_draw_line(440, 110, 460, 210, al_map_rgb_f(1, 0, 0), 1);
            al_draw_line(500, 220, 570, 200, al_map_rgb_f(1, 1, 0), 1);

            ALLEGRO_VERTEX v[] = {
                { .x = 210, .y = 320, .z = 0, .color = al_map_rgb_f(1, 0, 0) },
                { .x = 330, .y = 320, .z = 0, .color = al_map_rgb_f(0, 1, 0) },
                { .x = 210, .y = 420, .z = 0, .color = al_map_rgb_f(0, 0, 1) },
                { .x = 330, .y = 420, .z = 0, .color = al_map_rgb_f(1, 1, 0) },
            };

            al_draw_prim(v, NULL, NULL, 0, 4, ALLEGRO_PRIM_TRIANGLE_STRIP);

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_bitmap(mysha);
    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
Animation
Everything on the screen thus far has been static; let's change that.

A common first-time project for games programmers is Pong. In anticipation of this, we're going to make all of the above objects bounce around the screen.

To accomplish this, we'll need to store everything's position and velocity and update everything continually. Rather than going through the code patch-by-patch, we're just going to give you the whole thing and explain it later; there are a lot of changes to be made!

So, compile and run the below. For bonus points, spot the differences first.

View source
Initialization
enum BOUNCER_TYPE {
    BT_HELLO = 0,
    BT_MYSHA,
    BT_TRIANGLE,
    BT_RECTANGLE_1,
    BT_RECTANGLE_2,
    BT_CIRCLE,
    BT_LINE1,
    BT_LINE2,
    BT_N
};

typedef struct BOUNCER
{
    float x, y;
    float dx, dy;
    int type;
} BOUNCER;
First order of the day is to define all of the things we're animating; we do this with the BOUNCER_TYPE enumeration. Then, as everything's bouncing around in exactly the same way, we define each thing as a BOUNCER.

BOUNCER obj[BT_N];
for(int i = 0; i < BT_N; i++)
{
    BOUNCER* b = &obj[i];
    b->x = rand() % 640;
    b->y = rand() % 480;
    b->dx = ((((float)rand()) / RAND_MAX) - 0.5) * 2 * 4;
    b->dy = ((((float)rand()) / RAND_MAX) - 0.5) * 2 * 4;
    b->type = i;
}
Later on, before the main loop starts, every BOUNCER is given a random position on the screen and a random velocity (dx, dy) between -4 and +4.

type is set incrementally, so we get one of every BOUNCER_TYPE.

Some actual game logic
Up until now, we haven't had to make anything change between frames. You'll notice that lots of things are moving around now though! So, we've finally removed:

// game logic goes here
...and in its place:

for(int i = 0; i < BT_N; i++)
{
    BOUNCER* b = &obj[i];
    b->x += b->dx;
    b->y += b->dy;

    if(b->x < 0)
    {
        b->x  *= -1;
        b->dx *= -1;
    }
    if(b->x > 640)
    {
        b->x = 2*640 - b->x;
        b->dx *= -1;
    }
    if(b->y < 0)
    {
        b->y  *= -1;
        b->dy *= -1;
    }
    if(b->y > 480)
    {
        b->y = 2*480 - b->y;
        b->dy *= -1;
    }
}
If you've spent your life wondering how to make things bounce off the edges of the screen, today's your lucky day.

For each BOUNCER, we change their x and y coordinates by adding each dimension's respective velocity (dx, dy) to them. This means the velocities we set up earlier - between -4 and +4 - are the number of pixels they'll move every frame.

However, we also need to consider what happens if each object is about to go off screen. If it's bumped into the left or right, we invert dx so that it immediately starts travelling in the other direction; vice versa for dy for the top or bottom. We then make sure that the object isn't out-of-bounds any more by putting it back within-bounds by the amount it came out - so if x == -2, it becomes x == 2.

Updating the render code
The render code has gotten considerably bigger, so we won't put the whole thing here. Instead, we'll just consider the example of the "hello world" text:

for(int i = 0; i < BT_N; i++)
{
    BOUNCER* b = &obj[i];
    switch(b->type)
    {
        case BT_HELLO:
            al_draw_text(font, al_map_rgb(255, 255, 255), b->x, b->y, 0, "Hello world!");
            break;

...
We've had to take into account that everything we render is now a moving object. So, once again, we're looping through all of the BOUNCERs and deciding how to draw each as it comes up - depending on its type.

The call to al_draw_text() itself is pretty similar to what it was before - but you'll notice the inclusion of b->x and b->y. As these values get updated on every frame (as we saw earlier), the text appears to move. Exactly the same thing applies to all the other objects on the screen. Animation: sorted.

However, you want to try changing it, don't you?

Make it so there are two of every bouncing object we've defined.

You'll notice that every object drifts out of the screen slightly before it bounces off the bottom and right edges.

Figure out why this is.
Correct it, if you can be bothered. (Hint: each object will need its own care and attention!)
Try making the objects translucent, then playing around with blending. In particular, try additive blending - objects will light each other up:

al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_ONE);
That's graphics done for now. Well done for enduring this; we've covered a lot of stuff. Luckily for us all, the next section won't be nearly as trying - but regardless, it's pretty damn important.
The only input our program has accepted so far is to immediately quit upon pressing any key. This is quite prickly behaviour for a game - perhaps unless it's become self-aware - so we're going to learn how to properly handle input.

Firstly, we'll scale back our game's code such that it's free of distractions, then we'll just add some simple controls to move things around.

If you went off on a tangent towards the end of the graphics section, you'll probably want to save your work and make the below an entirely new file.

View source
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_primitives_addon(), "primitives");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    float x, y;
    x = 100;
    y = 100;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 0, 0, "X: %.1f Y: %.1f", x, y);
            al_draw_filled_rectangle(x, y, x + 10, y + 10, al_map_rgb(255, 0, 0));

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
Keyboard input
First order of the day is to get the box moving when the user presses the arrow keys. This might seem simple, but it's hard to master - mainly because there are several different ways of doing it, and it probably won't be immediately clear which to use.

The mostly-wrong way
We're going to start with what not to do - at least not in production. This method is quick (if dirty), so it's useful if you want to quickly check what keys are pressed if you're just messing around with a sandbox program.

To begin the mostly-wrong way, meet ALLEGRO_KEYBOARD_STATE. Try replacing // game logic goes here with the following:

al_get_keyboard_state(&ks);

if(al_key_down(&ks, ALLEGRO_KEY_UP))
    y--;
if(al_key_down(&ks, ALLEGRO_KEY_DOWN))
    y++;
if(al_key_down(&ks, ALLEGRO_KEY_LEFT))
    x--;
if(al_key_down(&ks, ALLEGRO_KEY_RIGHT))
    x++;

if(al_key_down(&ks, ALLEGRO_KEY_ESCAPE))
    done = true;
It should be relatively obvious from the last couple of lines that we've now set the 'Esc' key to be the one that quits the program. So, we'll now need to stop any key from also setting done = true - you can do this by removing the ALLEGRO_KEY_DOWN case:

case ALLEGRO_EVENT_KEY_DOWN: // delete this line!
case ALLEGRO_EVENT_DISPLAY_CLOSE:
    done = true;
    break;
Finally, add the declaration for ks before the loop starts:

ALLEGRO_KEYBOARD_STATE ks;

al_start_timer(timer);
while(1)
{
    // ...
Compile and run, and you should see the box changing position when you hold down any of arrow keys.

What's the problem with this? Well, try lightly tapping one of the arrow keys; you'll probably intermittently see that the box doesn't move at all.

But why!?
Firstly, we'll note that our game runs at 30 FPS - ie. 30 frames-per-second (those who figured this out earlier can cash in on smugness now) - meaning that, providing there's no frameskip, the game's logic code will run precisely 30 times a second. On each of those 30 executions, ks is updated with the keys that are held down at precisely the point of calling al_get_keyboard_state.

This would be fine if we could guarantee that every keypress will be at least as long as a 1/30th of a second - but, alas, we can't. Your fingers are too quick! Sometimes, the key is pressed and released in the gap between game logic executions; to your program, it's as if the key were never pressed at all.

That's why this method generally isn't a good idea. Never fear though - we can do better...

Using ALLEGRO_EVENT_KEY_DOWN
You'll probably recall we were using this event to previously quit the program on any keypress - but we're going to try using it to move the square.

Remove the declaration of ks (lest your compiler warn you it's unused), and replace your entire switch(event.type) block with the following code:

switch(event.type)
{
    case ALLEGRO_EVENT_TIMER:
        // once again, no game logic. fishy? maybe.
        redraw = true;
        break;

    case ALLEGRO_EVENT_KEY_DOWN:
        if(event.keyboard.keycode == ALLEGRO_KEY_UP)
            y--;
        if(event.keyboard.keycode == ALLEGRO_KEY_DOWN)
            y++;
        if(event.keyboard.keycode == ALLEGRO_KEY_LEFT)
            x--;
        if(event.keyboard.keycode == ALLEGRO_KEY_RIGHT)
            x++;

        if(event.keyboard.keycode != ALLEGRO_KEY_ESCAPE)
            break;

    case ALLEGRO_EVENT_DISPLAY_CLOSE:
        done = true;
        break;
}
Compile and run, and you'll notice you have to press your keys a lot to make the damn box move any distance - one press per pixel, actually.

On the plus side, it fixes the keypress-inbetween-frames problem we described above - but unfortunately, this is only really useful for keys that trigger an action only once per press.

So, you won't want to use this for most in-game movement - but perhaps for eg. triggering the pause menu.

Using ALLEGRO_EVENT_KEY_CHAR
Allegro provides another keyboard event type that we haven't looked at yet. In your switch block, replace:

case ALLEGRO_EVENT_KEY_DOWN:
...with:

case ALLEGRO_EVENT_KEY_CHAR:
Then compile and run and try moving the box again. It'll probably be faster this time - though this depends on your OS.

What's happening here is that the box is moving at the rate of your OS's native key repeat rate. Speed-wise, it's the equivalent of clicking on a text box, holding a character down, and seeing it repeat itself.

So again, unfortunately, not that useful for character movement. You don't want to have to demand your users set their key repeat rates to the speed your character moves "to make it fair". ;)

However, this makes ALLEGRO_EVENT_KEY_CHAR very useful for any kind of character input, or perhaps navigating your in-game menus - as it will more than likely trigger actions at a 'comfortable' rate for the user. So, like ALLEGRO_EVENT_KEY_DOWN, keep it in mind.

A better method
With all of the above in mind, we want to combine the smooth movement of the "mostly-wrong way" with the precision afforded by Allegro's events system - so that the box keeps moving whilst the key is held down, but that keypresses shorter than a frame are also acknowledged. What a pain.

Luckily, there's a relatively easy way of dealing with this. True to form, we're going to stick with our careless method of "code now, explain later". Sorry about that.

So, add the following before your loop starts:

#define KEY_SEEN     1
#define KEY_DOWN     2

unsigned char key[ALLEGRO_KEY_MAX];
memset(key, 0, sizeof(key));
...and once again, replace your switch block with this:

switch(event.type)
{
    case ALLEGRO_EVENT_TIMER:
        if(key[ALLEGRO_KEY_UP])
            y--;
        if(key[ALLEGRO_KEY_DOWN])
            y++;
        if(key[ALLEGRO_KEY_LEFT])
            x--;
        if(key[ALLEGRO_KEY_RIGHT])
            x++;

        if(key[ALLEGRO_KEY_ESCAPE])
            done = true;

        for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
            key[i] &= ~KEY_SEEN;

        redraw = true;
        break;

    case ALLEGRO_EVENT_KEY_DOWN:
        key[event.keyboard.keycode] = KEY_SEEN | KEY_DOWN;
        break;
    case ALLEGRO_EVENT_KEY_UP:
        key[event.keyboard.keycode] &= ~KEY_DOWN;
        break;

    case ALLEGRO_EVENT_DISPLAY_CLOSE:
        done = true;
        break;
}
Compile and run; problem solved. Smooth movement, no missed keypresses, have a beer (and a recap)View source

#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_primitives_addon(), "primitives");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    float x, y;
    x = 100;
    y = 100;


    #define KEY_SEEN     1
    #define KEY_DOWN     2

    unsigned char key[ALLEGRO_KEY_MAX];
    memset(key, 0, sizeof(key));


    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                if(key[ALLEGRO_KEY_UP])
                    y--;
                if(key[ALLEGRO_KEY_DOWN])
                    y++;
                if(key[ALLEGRO_KEY_LEFT])
                    x--;
                if(key[ALLEGRO_KEY_RIGHT])
                    x++;

                if(key[ALLEGRO_KEY_ESCAPE])
                    done = true;

                for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
                    key[i] &= ~KEY_SEEN;

                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                key[event.keyboard.keycode] = KEY_SEEN | KEY_DOWN;
                break;
            case ALLEGRO_EVENT_KEY_UP:
                key[event.keyboard.keycode] &= ~KEY_DOWN;
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 0, 0, "X: %.1f Y: %.1f", x, y);
            al_draw_filled_rectangle(x, y, x + 10, y + 10, al_map_rgb(255, 0, 0));

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
How it works
What should be immediately apparent is that we're now maintaining an array of all of the keys it's possible to press; the ALLEGRO_KEY_MAX constant tells us how big this array needs to be:

unsigned char key[ALLEGRO_KEY_MAX];
We'll need to make sure its contents are zeroed to begin with. Rather than using a loop, the C standard library's memset function does this efficiently:

memset(key, 0, sizeof(key));
We've also introduced a couple of #defines - more on those in a second:

#define KEY_SEEN     1
#define KEY_DOWN     2
Thus, onto the game logic. It now looks more like it did when we first tried to handle keys:

if(key[ALLEGRO_KEY_UP])
    y--;
if(key[ALLEGRO_KEY_DOWN])
    y++;
if(key[ALLEGRO_KEY_LEFT])
    x--;
if(key[ALLEGRO_KEY_RIGHT])
    x++;

if(key[ALLEGRO_KEY_ESCAPE])
    done = true;
...except we're now looking at our array, rather than an ALLEGRO_KEYBOARD_STATE, to decide what action to take. What happens next, though, is a bit weirder:

for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
    key[i] &= ~KEY_SEEN;
But we'll get to that in a sec. There are a couple of new cases to look at first:

case ALLEGRO_EVENT_KEY_DOWN:
    key[event.keyboard.keycode] = KEY_SEEN | KEY_DOWN;
    break;
case ALLEGRO_EVENT_KEY_UP:
    key[event.keyboard.keycode] &= ~KEY_DOWN;
    break;
What's happening here is that when a key is first pressed down (ALLEGRO_EVENT_KEY_DOWN), two of the bits are set to 1 in the key's corresponding entry in our key array:

00000000 // unpressed
00000011 // pressed
When the key is released, an ALLEGRO_EVENT_KEY_UP event is fired. The KEY_DOWN bit is then cleared to 0:

00000001 // released, but not yet handled by game logic
Additionally, the for loop I mentioned above ensures that after every run of the game logic, the KEY_SEEN bit is set to 0:

00000010 // logic has run, key is still pressed
00000000 // logic has run, key is no longer pressed
This means that any given member of the key array has a truthy value (ie. at least a single bit is set to 1) so long as the game logic hasn't 'seen' it yet, or the key is still held down. The combination of those conditions ensures that a keypress can't be missed between game logic runs!

It's worth saying that this will be significantly easier to understand for those who've worked with bit masks in C before. If you haven't, it's definitely worth reading up.

Using the mouse
Generally speaking, there are two ways you can choose to interpret mouse movement:

Moving the mouse pointer and clicking around as you normally would.
Using the speed of the mouse to control something in the game. This allows you to use the mouse a bit like a joystick; most PC-based first-person shooters do this to allow the player to speedily aim.
Mouse position
We can easily make our red box just track the position of the mouse. Firstly, you'll need to install the mouse as part of your initialization (like you already do with the keyboard):

al_install_mouse();
...though we'll use our must_init() function with this to ensure the mouse was installed successfully, so instead, do this:

must_init(al_install_mouse(), "mouse");
Again - similarly to the keyboard - we'll need to subscribe to the mouse's events before the main loop starts:

al_register_event_source(queue, al_get_keyboard_event_source());
al_register_event_source(queue, al_get_display_event_source(disp));
al_register_event_source(queue, al_get_timer_event_source(timer));
al_register_event_source(queue, al_get_mouse_event_source());       // add this line
Finally, update your switch block to set the x and y variables when the mouse moves (rather than when the arrow keys are pressed):

switch(event.type)
{
    case ALLEGRO_EVENT_TIMER:
        if(key[ALLEGRO_KEY_ESCAPE])
            done = true;

        for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
            key[i] &= ~KEY_SEEN;

        redraw = true;
        break;

    case ALLEGRO_EVENT_MOUSE_AXES:
        x = event.mouse.x;
        y = event.mouse.y;
        break;

    case ALLEGRO_EVENT_KEY_DOWN:
        key[event.keyboard.keycode] = KEY_SEEN | KEY_DOWN;
        break;
    case ALLEGRO_EVENT_KEY_UP:
        key[event.keyboard.keycode] &= ~KEY_DOWN;
        break;

    case ALLEGRO_EVENT_DISPLAY_CLOSE:
        done = true;
        break;
}
Compile it, run it, and you should see the box following your mouse cursor. Easy enough; only one thing to point out, though it's almost self-explanatory at this point:

case ALLEGRO_EVENT_MOUSE_AXES:
    x = event.mouse.x;
    y = event.mouse.y;
The ALLEGRO_EVENT_MOUSE_AXES event fires whenever the mouse moves - either in the X, Y or Z axes. The event struct is updated with all of the data you'll need on what just happened (again, as with keyboard events).

(Yes, most mice are three-dimensional these days - bonus points if you can figure out how...)

Getting rid of the cursor
Sick of the your mouse cursor fudging up your red box's style? Easily sorted:

al_hide_mouse_cursor(disp);
Add the above line before your loop starts and it'll disappear. al_hide_mouse_cursor() is one of many functions Allegro has for dealing with the cursor, including the ability to automatically draw a given bitmap at the position of the mouse - like we're doing manually with our box. Read up if you so desire, but we're going to carry on without that.

Mouse speed
If you had a peek at the ALLEGRO_EVENT_MOUSE_AXES documentation, there's a chance that you'll already know what we're about to do. Regardless, we're going to make it so the mouse applies speed to the box rather than controlling its position directly. For this, you'll want to add dx and dy variables before the loop starts, and then hide and grab the mouse cursor:

float dx, dy;
dx = 0;
dy = 0;

al_grab_mouse(disp);
Then, update your switch block as follows. You may recognise some of the additions from the earlier things-flying-around-the-screen example in the graphics section:

switch(event.type)
{
    case ALLEGRO_EVENT_TIMER:
        if(key[ALLEGRO_KEY_ESCAPE])
            done = true;

        x += dx;
        y += dy;

        if(x < 0)
        {
            x *= -1;
            dx *= -1;
        }
        if(x > 640)
        {
            x -= (x - 640) * 2;
            dx *= -1;
        }
        if(y < 0)
        {
            y *= -1;
            dy *= -1;
        }
        if(y > 480)
        {
            y -= (y - 480) * 2;
            dy *= -1;
        }

        dx *= 0.9;
        dy *= 0.9;

        for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
            key[i] &= ~KEY_SEEN;

        redraw = true;
        break;

    case ALLEGRO_EVENT_MOUSE_AXES:
        dx += event.mouse.dx * 0.1;
        dy += event.mouse.dy * 0.1;
        al_set_mouse_xy(disp, 320, 240);
        break;

    case ALLEGRO_EVENT_KEY_DOWN:
        key[event.keyboard.keycode] = KEY_SEEN | KEY_DOWN;
        break;
    case ALLEGRO_EVENT_KEY_UP:
        key[event.keyboard.keycode] &= ~KEY_DOWN;
        break;

    case ALLEGRO_EVENT_DISPLAY_CLOSE:
        done = true;
        break;
}
Compile and run. You should see one smooth mover of a box - but also that your cursor vanishes immediately upon running it (regardless of whether it's within your program's window), and that the only way of getting it back is to quit it.

How does it work, Jim?
We'll quickly go over what's happening here (acknowledging that at this point, there's a good chance you already know):

al_grab_mouse(disp);
Earlier, we mentioned 'grabbing' the mouse. This confines it to the window; if we hadn't done this, the mouse would be able to escape if we moved it too far in one direction. Note that in a production game, you may want to provide an obvious way for the user to ungrab the mouse, as this can be perceived as annoying.

x += dx;
y += dy;

if(x < 0)
{
    x *= -1;
    dx *= -1;
}

// ...

dx *= 0.9;
dy *= 0.9;
Our game logic now moves the box around according to the dx and dy values. The various if statements bounce the box off the sides - same as we had by the end of the graphics section. Lastly, dx and dy slowly decrease over time; this makes the box feel 'floaty'. (try lowering the multiplier from 0.9 and observe the box stopping more abruptly.)

And, to finish:

case ALLEGRO_EVENT_MOUSE_AXES:
    dx += event.mouse.dx * 0.1;
    dy += event.mouse.dy * 0.1;
    al_set_mouse_xy(disp, 320, 240);
    break;
Here's where the box obtains its velocity. We have to continuously call al_set_mouse_xy() to re-center the position of the mouse in the window, or the mouse will eventually hit the edge - meaning we'll see no difference in movement. (try changing the event.mouse.dx and .dy multipliers and observe the box accelerating more quickly.)

That's all for input, though we haven't covered joysticks as not everybody has one on hand (and definitely not because the wiki authors can't be arsed) - however, if you've worked with the mouse axes as we've done above, there isn't much more you'll need to learn.

Next up, we'll be giving your game some a m b i e n c e.

Some thoughts have a certain sound, that being equivalent to a form. Through sound and motion, you will be able to paralyze nerves, shatter bones, set fires, suffocate an enemy or burst his organs. We will kill until no Harkonnen breathes Arrakeen air. — Paul Atreides

Luckily, sound in Allegro 5 is markedly simpler than what this Paul bloke is on about. If you just want to load a sample and play it, your life will be easy. If you want to put the fear of God into your players by creating an all-encompassing orchestral soundscape, juggling lots of samples and music, your life will be a bit more complicated.

We'll start with the easy life.

Setting things up
Firstly, we'll need to link against the audio and audio codecs addons.

As before, Visual Studio users should enable these addons through the GUI. The rest of you will want to update your compile-and-run commands:

gcc hello.c -o hello $(pkg-config allegro-5 allegro_font-5 allegro_primitives-5 allegro_audio-5 allegro_acodec-5 --libs --cflags)
./hello
Once again, we're going to scale our code back so that it's distraction-free - so save any bizarre experimentations you may have done in the input section, because we're going back to a relatively clean slate. Grab the following code:
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_primitives_addon(), "primitives");

    must_init(al_install_audio(), "audio");
    must_init(al_init_acodec_addon(), "audio codecs");
    must_init(al_reserve_samples(16), "reserve samples");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 640/2, 480/2, ALLEGRO_ALIGN_CENTER, "Silence");

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
Compile and run; you'll agree that it produces no sound yet. Before we get to that, let's go over the ground work:

#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
You'll probably be getting used to including the header files for the addons we're using by now, so here we are. Likewise, we've initialized them before starting our game loop:

must_init(al_install_audio(), "audio");
must_init(al_init_acodec_addon(), "audio codecs");
must_init(al_reserve_samples(16), "reserve samples");
The only thing of note here is the call to al_reserve_samples. For the moment, all you need to know is that this tells Allegro to expect that we might play as many as 16 sounds at once. This might sound excessive, but you haven't seen (or heard) what's coming next.

Load sample, play sample
You'll need a sound to play, which should obviously be this elephant. It's WavSource's finest.

Download it and put it in your program's directory as elephant.wav. You can then load it into your program with al_load_sample. Add this to your init code:

ALLEGRO_SAMPLE* elephant = al_load_sample("elephant.wav");
must_init(elephant, "elephant");
Like the rest of stuff we've created or loaded, you'll want to destroy it when the program ends - al_destroy_sample will take care of this. Put this above the rest of your shutdown code:

al_destroy_sample(elephant);
We're going to make the sample play every time the E key is pressed. Get your towels ready. At the moment, our program behaves as it did before we tamed the keyboard in the previous section: every key quits. As before, we'll stop that from happening, and 'Esc' will be the kill switch.

So, change the ALLEGRO_EVENT_KEY_DOWN case as follows:

case ALLEGRO_EVENT_KEY_DOWN:
    if(event.keyboard.keycode == ALLEGRO_KEY_E)
        al_play_sample(elephant, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    if(event.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
        done = true;
    break;

// keep this case as it is:
case ALLEGRO_EVENT_DISPLAY_CLOSE:
    done = true;
    break;
Also very important: update your call to al_draw_text.

al_draw_text(font, al_map_rgb(255, 255, 255), 640/2, 480/2, ALLEGRO_ALIGN_CENTER, "Knock knock, it's Nelly");
Compile and run. Press the E key. Listen to what you've created. Additionally, for a rapid-fire experience, swap ALLEGRO_EVENT_KEY_DOWN for ALLEGRO_EVENT_KEY_CHAR.

Sound engineering primer
al_play_sample is what's doing the work here. The parameters we've given it might look a bit cryptic, so let's explain it:

al_play_sample(
    elephant,              // the sample to play
    1.0,                   // gain ('volume')
    0.0,                   // pan ('balance')
    1.0,                   // speed
    ALLEGRO_PLAYMODE_ONCE, // play mode
    NULL                   // sample id
);
Gain: how loudly to play the sample. 1.0 means the sample will be played at its original power, 0.0 means it'll be silent, and anything above 1.0 will amplify the sample. Use this to destroy your users' eardrums without consent, if that's your thing. Also, this isn't technically the same as 'volume'; we won't go into why, but by all means read up on it.
Pan: your in-car stereo probably calls this 'balance' - yet trivially, this setting pans the sample between your left and right speakers. 0.0 is centered, -1.0 is fully to the left, and 1.0 is fully to the right.
Speed: yes, you can make the elephant sound like a mouse with a trumpet if you so choose.
Play mode: if you like, you can set this to loop the sample - see the docs. With our current setup, this means the sample will never stop playing. Consider yourself warned.
Sample ID: you can use these to change the sample's parameters whilst playing it. We won't be doing this here - but if you want to investigate, have a look at al_lock_sample_id.
Before we move on, try messing around with all of these (including the sample ID if you're a big nerd).

Here's a recap:
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_primitives_addon(), "primitives");

    must_init(al_install_audio(), "audio");
    must_init(al_init_acodec_addon(), "audio codecs");
    must_init(al_reserve_samples(16), "reserve samples");

    ALLEGRO_SAMPLE* elephant = al_load_sample("elephant.wav");
    must_init(elephant, "elephant");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                if(event.keyboard.keycode == ALLEGRO_KEY_E)
                    al_play_sample(elephant, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                if(event.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                    done = true;
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 640/2, 480/2, ALLEGRO_ALIGN_CENTER, "Knock knock, it's Nelly");

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_sample(elephant);
    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
Streams
Note: those of you who don't need convincing that streams are useful and cool should just skip ahead to the code. This section is mainly education on why we use them.

Why bother streaming?
When we called al_load_sample, we loaded elephant.wav into memory in its entirety and kept it there. Most game sound effects aren't too long - probably a few seconds at most - so, provided you don't have too many, it's often more than reasonable to load absolutely all of them into memory when your program starts, and leave them there until it quits.

With this in mind: how do we handle longer pieces - specifically music? Your average 3:30 pop track, when encoded as a 320kbps MP3, weighs in at 8.4MB. On today's computers, where even the cheapest laptop can bring 4GB RAM to the table, keeping this one track in memory wouldn't be too bad. Right?

Well: even if your game did only need to play this one piece of music, we haven't considered how much space it'll occupy once it's decoded. So, what does this mean for our program?

Most audio formats - MP3 included - are heavily compressed to take up less storage space.
When playing back an MP3, it needs to be decoded - temporarily removing the compression.
So, for snappy playback, files read into ALLEGRO_SAMPLEs are thus stored decoded and uncompressed in memory. If they weren't, we'd need to decode them every time we wanted to play them, which would be slow.
If you've ever converted an MP3 to WAV, you'll probably have noted the crazy increase in size; this is because WAVs are generally uncompressed, unlike MP3s.
We can therefore assume that the size of the decoded, uncompressed audio data, as stored in memory, is also going to be big.
So, when loading your 3:30 track into an ALLEGRO_SAMPLE, Allegro will actually be allocating something more like 37MB of RAM. Scale this up to multiple tracks, and you're easily into the hundreds of megabytes; safe to say that things aren't looking so fresh now.

If only there was an easy way to seamlessly load in a bit of the music at a time, decode it, play it, and then move onto the next bit? That way, we'd only have to store a small part of the track in memory at any given time! Great? Great. Streaming audio lets you do this.

Using streams
To have Allegro take care of this whole rigmarole for you, al_load_audio_stream is your starting point. This returns a pointer to an ALLEGRO_AUDIO_STREAM. Note that this is a totally separate thing from an ALLEGRO_SAMPLE, as they store data very differently.

But alas, where would we be without some beautiful music to play? When assembling this tutorial, we considered plenty of amusingly terrible royalty-free MP3s to force upon you - but, sadly, none quite fitted the bill. This is due in no small part to Allegro not actually supporting MP3 out of the box - however, at the time of writing, implementation is ongoing.

*cough*

Instead, we'll use the far superior Opus format. As a demo, its website provides a montage of various music; download it and move it next to your program as music.opus.

At long last, it's time to actually write some code again. Add this to your init code:

ALLEGRO_AUDIO_STREAM* music = al_load_audio_stream("music.opus", 2, 2048);
must_init(music, "music");
al_set_audio_stream_playmode(music, ALLEGRO_PLAYMODE_LOOP);
al_load_audio_stream demands more info from you than al_load_sample. The latter parameters (2, 2048) refer to the stream's buffers: the memory areas where the music will be stored as it is streamed. For more information, see the docs.

You might recall the play modes from earlier. Here, we've used al_set_audio_stream_playmode to specify that the music loops, because silence is for the weak.

As per usual, you'll need to destroy it once you're done with it. Add this at the top of your shutdown code:

al_destroy_audio_stream(music);
Compile and run. You should notice absolutely nothing is playing. Bamboozled again!

Jak's first words
Streams are set to automatically play when they're created, but unlike samples played with al_play_sample, the sound they produce isn't sent anywhere by default.

Luckily and unbeknownst to you, Allegro has been maintaining two other audio-related types behind your back: voices and mixers. Mixers in particular can be used for some very useful audio trickery - and though we won't get into their functionality here, we'd recommend reading up on them before creating a full-blown game.

For now, all you need to know is that you should attach the stream to a mixer. Add this to your init code:

al_attach_audio_stream_to_mixer(music, al_get_default_mixer());
Compile and run. You'll hopefully be greeted with an eclectic variety of music - and yes, can play elephant noises over it.

Try:

Making the music sound like it is played by either chipmunks or giants.
Disorienting yourself by swapping the stream's panning between -1.0 and 1.0 on every frame.
Diving into The Mod Archive and making your program play some beautiful tracker music. (Allegro can play most traditional tracker formats out of the box!)
Here's your recap:
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    ALLEGRO_DISPLAY* disp = al_create_display(640, 480);
    must_init(disp, "display");

    ALLEGRO_FONT* font = al_create_builtin_font();
    must_init(font, "font");

    must_init(al_init_primitives_addon(), "primitives");

    must_init(al_install_audio(), "audio");
    must_init(al_init_acodec_addon(), "audio codecs");
    must_init(al_reserve_samples(16), "reserve samples");

    ALLEGRO_SAMPLE* elephant = al_load_sample("elephant.wav");
    must_init(elephant, "elephant");

    ALLEGRO_AUDIO_STREAM* music = al_load_audio_stream("music.opus", 2, 2048);
    must_init(music, "music");
    al_set_audio_stream_playmode(music, ALLEGRO_PLAYMODE_LOOP);
    al_attach_audio_stream_to_mixer(music, al_get_default_mixer());

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);
    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // game logic goes here.
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                if(event.keyboard.keycode == ALLEGRO_KEY_E)
                    al_play_sample(elephant, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                if(event.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                    done = true;
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(font, al_map_rgb(255, 255, 255), 640/2, 480/2, ALLEGRO_ALIGN_CENTER, "Knock knock, it's Nelly");

            al_flip_display();

            redraw = false;
        }
    }

    al_destroy_audio_stream(music);
    al_destroy_sample(elephant);
    al_destroy_font(font);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
Once again, we've Covered A Lot Of Ground And Yet Barely Scratched The Surface™ - though especially in the case of Allegro's audio, it's worth digging deeper and finding out how things work under the hood, so please go right ahead. That said, the configuration we have here is fine for simpler games.

And on the subject of simple games... shall we make one?
The hour is late. The skies grow dark; the people grow restless. Brother pitted against brother. A nation at war. The rise of a hero. Also, you'll be programming a game now.

It's pew pew time


To be precise, you'll be making a space shooter: this is good for a first game, because the movement of the objects - spaceships, aliens, bullets et al - can be pretty simple to program.

We'll be making a game that's relatively easy to build on. So - if you want to make it ludicrously complex once we've finished - you can go right ahead, provided you've not flipped your desk by then.

Pong and Tetris are also good newbie-programmer games for the same reasons (provided you're not planning on a battle royale).

Achtung!
TLDR: this part of the tutorial boils down to repeatedly adding some code to the bottom of a file, then reading our discussion of that code. Skip ahead if you don't care why.

Just so you're aware, things are about to kick up a gear. We're going to be using everything we've learnt so far, in addition to a fair amount of new stuff.

Previously, we've talked through the process of building up our programs, examining the obstacles as we go. However, this time, we'll be ending up with just shy of 1,000 lines of code.

With that much code, asking you to add a line here and there would be a long, difficult-to-debug process. So, to keep things simple, we're instead going to be talking through the program top-to-bottom, explaining each section as we go.

How we'll do this
Make a new game.c file. As we progress, copy-and-paste each block of code from the View source dropdowns to the bottom of your file. Then, read our walkthrough of that code.

Let's get started. First: the fun stuff.

Assets
Here's some assorted space-related imagery. Curiously, it's all packed into one image; more on that shortly. Download and save it in the same directory as game.c, making sure it's named spritesheet.png.

Next up, some sound effects that absolutely, definitely have never been used in any game before. Again, save them in the same directory, making sure they're named as shown:

shot.flac
explode1.flac
explode2.flac
You'll notice that these are FLAC files. Generally, FLAC is a good format for short samples of the pew-pew or kaboom persuasion, because they're smaller (but of the same quality) as WAVs. There's info aplenty on their website if you're interested in why.

If you want to listen to those sound effects now, VLC Player will do the trick.

Headers
Time for some code. Here's our first copy-paste of the day:
The hour is late. The skies grow dark; the people grow restless. Brother pitted against brother. A nation at war. The rise of a hero. Also, you'll be programming a game now.

It's pew pew time


To be precise, you'll be making a space shooter: this is good for a first game, because the movement of the objects - spaceships, aliens, bullets et al - can be pretty simple to program.

We'll be making a game that's relatively easy to build on. So - if you want to make it ludicrously complex once we've finished - you can go right ahead, provided you've not flipped your desk by then.

Pong and Tetris are also good newbie-programmer games for the same reasons (provided you're not planning on a battle royale).

Achtung!
TLDR: this part of the tutorial boils down to repeatedly adding some code to the bottom of a file, then reading our discussion of that code. Skip ahead if you don't care why.

Just so you're aware, things are about to kick up a gear. We're going to be using everything we've learnt so far, in addition to a fair amount of new stuff.

Previously, we've talked through the process of building up our programs, examining the obstacles as we go. However, this time, we'll be ending up with just shy of 1,000 lines of code.

With that much code, asking you to add a line here and there would be a long, difficult-to-debug process. So, to keep things simple, we're instead going to be talking through the program top-to-bottom, explaining each section as we go.

How we'll do this
Make a new game.c file. As we progress, copy-and-paste each block of code from the View source dropdowns to the bottom of your file. Then, read our walkthrough of that code.

Let's get started. First: the fun stuff.

Assets
Here's some assorted space-related imagery. Curiously, it's all packed into one image; more on that shortly. Download and save it in the same directory as game.c, making sure it's named spritesheet.png.

Next up, some sound effects that absolutely, definitely have never been used in any game before. Again, save them in the same directory, making sure they're named as shown:

shot.flac
explode1.flac
explode2.flac
You'll notice that these are FLAC files. Generally, FLAC is a good format for short samples of the pew-pew or kaboom persuasion, because they're smaller (but of the same quality) as WAVs. There's info aplenty on their website if you're interested in why.

If you want to listen to those sound effects now, VLC Player will do the trick.

Headers
Time for some code. Here's our first copy-paste of the day:

View source
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_image.h>
We'll be using every addon we've come across so far:

font: for displaying the player's score, and showing a humiliating 'game over' when they fail.
primitives: always useful to have, but we're only going to use it to draw some stars.
audio and acodec: for the aforementioned pew-pew sounds.
image: we've already got an image to load, so we'll need this.
Visual Studio users will want to enable those addons now. For everyone else, we'll run through the gcc command later on; there's a lot more to be done before things get compiled!

General stuff
Time for some global variables and helper functions:

View source
long frames;
long score;

void must_init(bool test, const char *description)
{
    if(test) return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int between(int lo, int hi)
{
    return lo + (rand() % (hi - lo));
}

float between_f(float lo, float hi)
{
    return lo + ((float)rand() / (float)RAND_MAX) * (hi - lo);
}

bool collide(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2)
{
    if(ax1 > bx2) return false;
    if(ax2 < bx1) return false;
    if(ay1 > by2) return false;
    if(ay2 < by1) return false;

    return true;
}
Other than the usual must_init(), this is where things start getting interesting.

Ubiquitous variables
long frames;
long score;
The player has a score, but we're also interested in the number of frames we've rendered so far. More on this later.

Randomness
int between(int lo, int hi)
{
    return lo + (rand() % (hi - lo));
}

float between_f(float lo, float hi)
{
    return lo + ((float)rand() / (float)RAND_MAX) * (hi - lo);
}
We've added a cheeky couple of functions here to generate random numbers within a range (lo and hi).

As you may be aware, most games rely on a degree of randomness. Ours will be no different.

Collision detection
Apologies in advance for what you're about to read.

bool collide(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2)
{
    if(ax1 > bx2) return false;
    if(ax2 < bx1) return false;
    if(ay1 > by2) return false;
    if(ay2 < by1) return false;

    return true;
}
If you've gone anywhere near games development before, you'll likely know well of the nightmare that is collision detection.

In simple terms, this is how we know whether the things in our game - the player, the enemies, the bullets - have hit each other. If we didn't do this, nobody would be able to kill anybody else. How awful!

There are plenty of ways to do collision detection, but in the interests of not driving you completely mad, we're going with the simplest method: bounding boxes.

How does this work, you ask? Well, imagine we want to check whether two objects - A and B - are hitting each other. We give each object a box, and then - in collide() - we do a nifty bit of math to check whether the boxes overlap:



In the example on the left, collide would return false; on the right, it'd return true.

For the moment, we'll leave it at that. Bottom line: collide() returns true when things overlap.

Display stuff
Let's add some code to set up and use an ALLEGRO_DISPLAY:

View source
#define BUFFER_W 320
#define BUFFER_H 240

#define DISP_SCALE 3
#define DISP_W (BUFFER_W * DISP_SCALE)
#define DISP_H (BUFFER_H * DISP_SCALE)

ALLEGRO_DISPLAY* disp;
ALLEGRO_BITMAP* buffer;

void disp_init()
{
    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);

    disp = al_create_display(DISP_W, DISP_H);
    must_init(disp, "display");

    buffer = al_create_bitmap(BUFFER_W, BUFFER_H);
    must_init(buffer, "bitmap buffer");
}

void disp_deinit()
{
    al_destroy_bitmap(buffer);
    al_destroy_display(disp);
}

void disp_pre_draw()
{
    al_set_target_bitmap(buffer);
}

void disp_post_draw()
{
    al_set_target_backbuffer(disp);
    al_draw_scaled_bitmap(buffer, 0, 0, BUFFER_W, BUFFER_H, 0, 0, DISP_W, DISP_H, 0);

    al_flip_display();
}
Back near the beginning of this tutorial, we mentioned that our program's window is pretty small - especially if you're using a retina display - and that we'd sort this out later.

We've finally dealt with this problem in the above code. It's now possible to scale up the display - giving us a nice pixelated look.

If you're interested, there's an in-depth discussion of this on the Resolution Independence article.

How it works
We start by defining some kooky-lookin' constants:

#define BUFFER_W 320
#define BUFFER_H 240

#define DISP_SCALE 3
#define DISP_W (BUFFER_W * DISP_SCALE)
#define DISP_H (BUFFER_H * DISP_SCALE)
The BUFFER we're referring to here has a relatively small size: 320x240. Regardless of the size of the player's screen, this is the size of the playfield we want to present to them:



Next, we define our DISPlay's size as a multiple of BUFFER_W and BUFFER_H. We then initialize both the display and the buffer in our disp_init() function:

ALLEGRO_DISPLAY* disp;
ALLEGRO_BITMAP* buffer;

void disp_init()
{
    disp = al_create_display(DISP_W, DISP_H);
    must_init(disp, "display");

    buffer = al_create_bitmap(BUFFER_W, BUFFER_H);
    must_init(buffer, "bitmap buffer");
}

void disp_deinit()
{
    al_destroy_bitmap(buffer);
    al_destroy_display(disp);
}
The last time we created an ALLEGRO_BITMAP, we used the image addon. This time, not so! We've just gone ahead and created one with nothing in particular on it. Yet.

And, like the lawful neutrals we are, we've also added a display_deinit() ('display deinitialize') function to destroy these before the program ends.

Now comes the kicker:

void disp_pre_draw()
{
    al_set_target_bitmap(buffer);
}

void disp_post_draw()
{
    al_set_target_backbuffer(disp);
    al_draw_scaled_bitmap(buffer, 0, 0, BUFFER_W, BUFFER_H, 0, 0, DISP_W, DISP_H, 0);

    al_flip_display();
}
We're going to call these functions before and after we draw all of our game's graphics. Here's what's going on:

al_set_target_bitmap() tells Allegro that we want to draw to our buffer rather than to the screen.
Yes, this is something you can do.
Later on, al_set_target_backbuffer() tells Allegro that we want to draw to the screen again.
We then use al_draw_scaled_bitmap() to scale up our small buffer to fill the screen.
We then al_flip_display() as per usual.
Show me!
But of course. We've set our DISP_SCALE to 3, meaning our 320x240 buffer will be scaled up - in all of its chunky, pixelated glory - to fill a 960x720 window:



Why do we need buffer?
The simple answer is: you can't draw a bitmap to itself.

If we could do that, we could create an ALLEGRO_DISPLAY of any size we liked, draw our playfield in the top-left corner, then scale-up the display's backbuffer onto itself.

Unfortunately, this isn't possible, and as a result, you've had to sit through this explanation. Sad!

Keyboard stuff
View source
#define KEY_SEEN     1
#define KEY_DOWN     2
unsigned char key[ALLEGRO_KEY_MAX];

void keyboard_init()
{
    memset(key, 0, sizeof(key));
}

void keyboard_update(ALLEGRO_EVENT* event)
{
    switch(event->type)
    {
        case ALLEGRO_EVENT_TIMER:
            for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
                key[i] &= ~KEY_SEEN;
            break;
        case ALLEGRO_EVENT_KEY_DOWN:
            key[event->keyboard.keycode] = KEY_SEEN | KEY_DOWN;
            break;
        case ALLEGRO_EVENT_KEY_UP:
            key[event->keyboard.keycode] &= ~KEY_DOWN;
            break;
    }
}
A relief for us both, as there's basically nothing new here:

We've used the 'right way' of doing keyboard input, as discussed earlier.
We'll be calling keyboard_update() once per game logic loop to make sure the keys are updated.
Come out, ye sprites!
Remember that spritesheet.png you downloaded? Time to put it to good use. Be warned, this is a big'un:

View source
#define SHIP_W 12
#define SHIP_H 13

#define SHIP_SHOT_W 2
#define SHIP_SHOT_H 9

#define LIFE_W 6
#define LIFE_H 6

const int ALIEN_W[] = {14, 13, 45};
const int ALIEN_H[] = { 9, 10, 27};

#define ALIEN_BUG_W      ALIEN_W[0]
#define ALIEN_BUG_H      ALIEN_H[0]
#define ALIEN_ARROW_W    ALIEN_W[1]
#define ALIEN_ARROW_H    ALIEN_H[1]
#define ALIEN_THICCBOI_W ALIEN_W[2]
#define ALIEN_THICCBOI_H ALIEN_H[2]

#define ALIEN_SHOT_W 4
#define ALIEN_SHOT_H 4

#define EXPLOSION_FRAMES 4
#define SPARKS_FRAMES    3


typedef struct SPRITES
{
    ALLEGRO_BITMAP* _sheet;

    ALLEGRO_BITMAP* ship;
    ALLEGRO_BITMAP* ship_shot[2];
    ALLEGRO_BITMAP* life;

    ALLEGRO_BITMAP* alien[3];
    ALLEGRO_BITMAP* alien_shot;

    ALLEGRO_BITMAP* explosion[EXPLOSION_FRAMES];
    ALLEGRO_BITMAP* sparks[SPARKS_FRAMES];

    ALLEGRO_BITMAP* powerup[4];
} SPRITES;
SPRITES sprites;

ALLEGRO_BITMAP* sprite_grab(int x, int y, int w, int h)
{
    ALLEGRO_BITMAP* sprite = al_create_sub_bitmap(sprites._sheet, x, y, w, h);
    must_init(sprite, "sprite grab");
    return sprite;
}

void sprites_init()
{
    sprites._sheet = al_load_bitmap("spritesheet.png");
    must_init(sprites._sheet, "spritesheet");

    sprites.ship = sprite_grab(0, 0, SHIP_W, SHIP_H);

    sprites.ship_shot[0] = sprite_grab(13, 0, SHIP_SHOT_W, SHIP_SHOT_H);
    sprites.ship_shot[1] = sprite_grab(16, 0, SHIP_SHOT_W, SHIP_SHOT_H);

    sprites.life = sprite_grab(0, 14, LIFE_W, LIFE_H);

    sprites.alien[0] = sprite_grab(19, 0, ALIEN_BUG_W, ALIEN_BUG_H);
    sprites.alien[1] = sprite_grab(19, 10, ALIEN_ARROW_W, ALIEN_ARROW_H);
    sprites.alien[2] = sprite_grab(0, 21, ALIEN_THICCBOI_W, ALIEN_THICCBOI_H);

    sprites.alien_shot = sprite_grab(13, 10, ALIEN_SHOT_W, ALIEN_SHOT_H);

    sprites.explosion[0] = sprite_grab(33, 10, 9, 9);
    sprites.explosion[1] = sprite_grab(43, 9, 11, 11);
    sprites.explosion[2] = sprite_grab(46, 21, 17, 18);
    sprites.explosion[3] = sprite_grab(46, 40, 17, 17);

    sprites.sparks[0] = sprite_grab(34, 0, 10, 8);
    sprites.sparks[1] = sprite_grab(45, 0, 7, 8);
    sprites.sparks[2] = sprite_grab(54, 0, 9, 8);

    sprites.powerup[0] = sprite_grab(0, 49, 9, 12);
    sprites.powerup[1] = sprite_grab(10, 49, 9, 12);
    sprites.powerup[2] = sprite_grab(20, 49, 9, 12);
    sprites.powerup[3] = sprite_grab(30, 49, 9, 12);
}

void sprites_deinit()
{
    al_destroy_bitmap(sprites.ship);

    al_destroy_bitmap(sprites.ship_shot[0]);
    al_destroy_bitmap(sprites.ship_shot[1]);

    al_destroy_bitmap(sprites.life);

    al_destroy_bitmap(sprites.alien[0]);
    al_destroy_bitmap(sprites.alien[1]);
    al_destroy_bitmap(sprites.alien[2]);

    al_destroy_bitmap(sprites.alien_shot);

    al_destroy_bitmap(sprites.explosion[0]);
    al_destroy_bitmap(sprites.explosion[1]);
    al_destroy_bitmap(sprites.explosion[2]);
    al_destroy_bitmap(sprites.explosion[3]);

    al_destroy_bitmap(sprites.sparks[0]);
    al_destroy_bitmap(sprites.sparks[1]);
    al_destroy_bitmap(sprites.sparks[2]);

    al_destroy_bitmap(sprites.powerup[0]);
    al_destroy_bitmap(sprites.powerup[1]);
    al_destroy_bitmap(sprites.powerup[2]);
    al_destroy_bitmap(sprites.powerup[3]);

    al_destroy_bitmap(sprites._sheet);
}
For those unaware, sprites are small bitmaps that are often loaded from a spritesheet - a larger bitmap that has lots of smaller bitmaps - sub-bitmaps, if you will - packed into it. Hence, our spritesheet.png.

The vast majority of graphics drawn by older consoles - not least the NES and Sega Genesis - are sprites. And, believe it or not, using spritesheets is still far more efficient than loading in graphics from separate image files - even in the Fortnite age.

Again, we could go into a huge amount of discussion about this - but we're going to leave it there. At the time of writing, there aren't any proper tutorials on this wiki regarding spritesheets - but hopefully that'll change soon.

Anyway, that explanation aside, the above isn't as complicated as you might think:

All of the ALLEGRO_BITMAPs we need to load are shoved into struct SPRITES.

At the start of our program, we'll call sprites_init(). This first loads sprites._sheet.

It then repeatedly calls sprite_grab(), which dices up sprites._sheet, pulling the individual sprites into their separate bitmaps. For example:

sprites.explosion[0] = sprite_grab(33, 10, 9, 9);
Here, we're grabbing sprites.explosion[0] from our spritesheet.
33,10 are the coordinates of the explosion sprite's top-left pixel, and its size is 9x9.
You can check this by opening spritesheet.png in an image editor and drawing a box from 33,10 to 42,19.
There's a sprites_deinit() function to destroy all of the bitmaps when the program ends too.

Audio stuff
We don't have much to do here other than load (and later destroy) the sound effects:

View source
ALLEGRO_SAMPLE* sample_shot;
ALLEGRO_SAMPLE* sample_explode[2];

void audio_init()
{
    al_install_audio();
    al_init_acodec_addon();
    al_reserve_samples(128);

    sample_shot = al_load_sample("shot.flac");
    must_init(sample_shot, "shot sample");

    sample_explode[0] = al_load_sample("explode1.flac");
    must_init(sample_explode[0], "explode[0] sample");
    sample_explode[1] = al_load_sample("explode2.flac");
    must_init(sample_explode[1], "explode[1] sample");
}

void audio_deinit()
{
    al_destroy_sample(sample_shot);
    al_destroy_sample(sample_explode[0]);
    al_destroy_sample(sample_explode[1]);
}
You might be seeing a pattern emerge now: we define a bunch of variables, maybe add some constants, write an init function (and sometimes a deinit too), and then anything else we might need to call while we're playing the game.

That said, none of the code we've added so far has actually drawn anything to the screen! This is frankly ridiculous and must be remedied.

Effects, FX, and explosion-related stuff
View source
typedef struct FX
{
    int x, y;
    int frame;
    bool spark;
    bool used;
} FX;

#define FX_N 128
FX fx[FX_N];

void fx_init()
{
    for(int i = 0; i < FX_N; i++)
        fx[i].used = false;
}

void fx_add(bool spark, int x, int y)
{
    if(!spark)
        al_play_sample(sample_explode[between(0, 2)], 0.75, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);

    for(int i = 0; i < FX_N; i++)
    {
        if(fx[i].used)
            continue;

        fx[i].x = x;
        fx[i].y = y;
        fx[i].frame = 0;
        fx[i].spark = spark;
        fx[i].used = true;
        return;
    }
}

void fx_update()
{
    for(int i = 0; i < FX_N; i++)
    {
        if(!fx[i].used)
            continue;

        fx[i].frame++;

        if((!fx[i].spark && (fx[i].frame == (EXPLOSION_FRAMES * 2)))
        || ( fx[i].spark && (fx[i].frame == (SPARKS_FRAMES * 2)))
        )
            fx[i].used = false;
    }
}

void fx_draw()
{
    for(int i = 0; i < FX_N; i++)
    {
        if(!fx[i].used)
            continue;

        int frame_display = fx[i].frame / 2;
        ALLEGRO_BITMAP* bmp =
            fx[i].spark
            ? sprites.sparks[frame_display]
            : sprites.explosion[frame_display]
        ;

        int x = fx[i].x - (al_get_bitmap_width(bmp) / 2);
        int y = fx[i].y - (al_get_bitmap_height(bmp) / 2);
        al_draw_bitmap(bmp, x, y, 0);
    }
}
As Adam Sandler once quipped in a poor Israeli accent, it is time to make the bang boom. We begin by defining a struct that stores everything we could need to know about our bangs/booms:

typedef struct FX
{
    int x, y;
    int frame;
    bool spark;
    bool used;
} FX;

#define FX_N 128
FX fx[FX_N];
We've got 128 of these bad bois ready to go in our fx array. In fx_init(), we then mark all of them as not used:

void fx_init()
{
    for(int i = 0; i < FX_N; i++)
        fx[i].used = false;
}
That's all well and good, but what if you do want explosions on screen?

Spawning the effects
void fx_add(bool spark, int x, int y)
{
    if(!spark)
        al_play_sample(sample_explode[between(0, 2)], 0.75, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);

    for(int i = 0; i < FX_N; i++)
    {
        if(fx[i].used)
            continue;

        fx[i].x = x;
        fx[i].y = y;
        fx[i].frame = 0;
        fx[i].spark = spark;
        fx[i].used = true;
        return;
    }
}
Firstly, we should talk about spark. We want to show two types of effects: sparks and explosions. Sparks are smaller and appear when shots hit their target; explosions are bigger and indicate that something has actually blown up.

We've already got sparks and explosions loaded into our sprites struct, ready to be animated:


Fig. 12a: the terrible graphics you'll shortly be subjected to.
Frames for the sparks are at the top, frames for explosions are below.

So, in fx_add(), we're looping through the fx array until we find one that isn't used. Once we do, we set it up with the given coordinates, and whether it's to be a spark or not.

In the case of explosions, we also take the opportunity to play either explode1.flac or explode2.flac.

Cycling through our frames
void fx_update()
{
    for(int i = 0; i < FX_N; i++)
    {
        if(!fx[i].used)
            continue;

        fx[i].frame++;

        if((!fx[i].spark && (fx[i].frame == (EXPLOSION_FRAMES * 2)))
        || ( fx[i].spark && (fx[i].frame == (SPARKS_FRAMES * 2)))
        )
            fx[i].used = false;
    }
}
fx_update() is to run every frame, and makes sure that the frame variables of used effects are incremented. Once the effect has run its course, it is returned to being un-used.

Note that we defined EXPLOSION_FRAMES and SPARKS_FRAMES back when we dealt with our sprites - and on that subject...

Drawing them
void fx_draw()
{
    for(int i = 0; i < FX_N; i++)
    {
        if(!fx[i].used)
            continue;

        int frame_display = fx[i].frame / 2;
        ALLEGRO_BITMAP* bmp =
            fx[i].spark
            ? sprites.sparks[frame_display]
            : sprites.explosion[frame_display]
        ;

        int x = fx[i].x - (al_get_bitmap_width(bmp) / 2);
        int y = fx[i].y - (al_get_bitmap_height(bmp) / 2);
        al_draw_bitmap(bmp, x, y, 0);
    }
}
fx_draw() loops through the fx array yet again - but this time, with the intent of drawing used effects to the screen.

Firstly - if you happened to wonder why, in fx_update(), we doubled the number of frames of explosions and sparks - here's your answer:

int frame_display = fx[i].frame / 2;
We're actually cutting frame in half. Why? Well, this is purely out of laziness; otherwise, we'd have to have twice as many frames in our spritesheet for our effects. I'm afraid that's all there is to it: your wiki authors are lazy.

We could draw the 3 or 4 frames we have without the /2, but the effect would disappear pretty quickly. So, there you have it: this is the programming equivalent of polyfiller.

Next, we pick the ALLEGRO_BITMAP to draw (depending on spark and frame), and finally get to the business of calling al_draw_bitmap():

ALLEGRO_BITMAP* bmp =
    fx[i].spark
    ? sprites.sparks[frame_display]
    : sprites.explosion[frame_display]
;

int x = fx[i].x - (al_get_bitmap_width(bmp) / 2);
int y = fx[i].y - (al_get_bitmap_height(bmp) / 2);
al_draw_bitmap(bmp, x, y, 0);
You'll notice that we're centering the bitmap on x and y here; this is because the size of the effect's bitmap varies depending on the frame, so it's easier to just say x and y are the center of the effect.

We mentioned earlier that a pattern was emerging with our code. From this point on, that pattern is going to get even more rigid.

For the rest of the objects in the game, we're going to be doing very similar things to what we've just done:

Define a struct, like FX.
Instantiate a big array - like our 128 FX structs above.
Write an init function, which sets everything up for the start of the game.
Write an add function, which finds a space in the array for a new object.
Write an update function to be called once per frame, updating every object we've added.
Write a draw function to draw all of the objects we've added.
Confused? Pretend you're not! Let's continue.

Pew-pew actualization


Time to add some code for shots, because space shooters involve shooting.

View source
typedef struct SHOT
{
    int x, y, dx, dy;
    int frame;
    bool ship;
    bool used;
} SHOT;

#define SHOTS_N 128
SHOT shots[SHOTS_N];

void shots_init()
{
    for(int i = 0; i < SHOTS_N; i++)
        shots[i].used = false;
}

bool shots_add(bool ship, bool straight, int x, int y)
{
    al_play_sample(
        sample_shot,
        0.3,
        0,
        ship ? 1.0 : between_f(1.5, 1.6),
        ALLEGRO_PLAYMODE_ONCE,
        NULL
    );

    for(int i = 0; i < SHOTS_N; i++)
    {
        if(shots[i].used)
            continue;

        shots[i].ship = ship;

        if(ship)
        {
            shots[i].x = x - (SHIP_SHOT_W / 2);
            shots[i].y = y;
        }
        else // alien
        {
            shots[i].x = x - (ALIEN_SHOT_W / 2);
            shots[i].y = y - (ALIEN_SHOT_H / 2);

            if(straight)
            {
                shots[i].dx = 0;
                shots[i].dy = 2;
            }
            else
            {

                shots[i].dx = between(-2, 2);
                shots[i].dy = between(-2, 2);
            }

            // if the shot has no speed, don't bother
            if(!shots[i].dx && !shots[i].dy)
                return true;

            shots[i].frame = 0;
        }

        shots[i].frame = 0;
        shots[i].used = true;

        return true;
    }
    return false;
}

void shots_update()
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        if(shots[i].ship)
        {
            shots[i].y -= 5;

            if(shots[i].y < -SHIP_SHOT_H)
            {
                shots[i].used = false;
                continue;
            }
        }
        else // alien
        {
            shots[i].x += shots[i].dx;
            shots[i].y += shots[i].dy;

            if((shots[i].x < -ALIEN_SHOT_W)
            || (shots[i].x > BUFFER_W)
            || (shots[i].y < -ALIEN_SHOT_H)
            || (shots[i].y > BUFFER_H)
            ) {
                shots[i].used = false;
                continue;
            }
        }

        shots[i].frame++;
    }
}

bool shots_collide(bool ship, int x, int y, int w, int h)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        // don't collide with one's own shots
        if(shots[i].ship == ship)
            continue;

        int sw, sh;
        if(ship)
        {
            sw = ALIEN_SHOT_W;
            sh = ALIEN_SHOT_H;
        }
        else
        {
            sw = SHIP_SHOT_W;
            sh = SHIP_SHOT_H;
        }

        if(collide(x, y, x+w, y+h, shots[i].x, shots[i].y, shots[i].x+sw, shots[i].y+sh))
        {
            fx_add(true, shots[i].x + (sw / 2), shots[i].y + (sh / 2));
            shots[i].used = false;
            return true;
        }
    }

    return false;
}

void shots_draw()
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        int frame_display = (shots[i].frame / 2) % 2;

        if(shots[i].ship)
            al_draw_bitmap(sprites.ship_shot[frame_display], shots[i].x, shots[i].y, 0);
        else // alien
        {
            ALLEGRO_COLOR tint =
                frame_display
                ? al_map_rgb_f(1, 1, 1)
                : al_map_rgb_f(0.5, 0.5, 0.5)
            ;
            al_draw_tinted_bitmap(sprites.alien_shot, tint, shots[i].x, shots[i].y, 0);
        }
    }
}
We'll start with a quick look at our struct SHOT. It's pretty similar to struct FX:

typedef struct SHOT
{
    int x, y, dx, dy;
    int frame;
    bool ship;
    bool used;
} SHOT;

#define SHOTS_N 128
SHOT shots[SHOTS_N];
...although there are a few additions, and no spark:

You might remember the dx / dy idiom from earlier in the tutorial, when we bounced assorted things around the screen; these variables hold the velocity of the shot.
If ship is true, the player's ship fired this shot. Otherwise, it belonged to an alien.
Next up, some choice cuts from shots_add(), which is predictably called when the player or an alien wants to shoot:

bool shots_add(bool ship, bool straight, int x, int y)
{
    al_play_sample(
        sample_shot,
        0.3,
        0,
        ship ? 1.0 : between_f(1.5, 1.6),
        ALLEGRO_PLAYMODE_ONCE,
        NULL
    );

    // ...
shot.flac is played in all its bloopy glory here, but is tweaked depending on the context: alien shots crank up the speed of the sample, making them sound higher-pitched.

What's that straight function argument, I hear you cry? Well, as you'll see later on, we want some of our aliens to shoot straight ahead, while others are capable of sending shots anywhere. Its value makes no difference to player shots, which always fly straight ahead.

While positioning the shot, we therefore use this to set its dx and dy:

if(straight)
{
    shots[i].dx = 0;
    shots[i].dy = 2;
}
else
{

    shots[i].dx = between(-2, 2);
    shots[i].dy = between(-2, 2);
}
There's a small chance that - with these calls to between() - we'll create a shot with dx = 0 and dy = 0. In this case, we just give up:

// if the shot has no speed, don't bother
if(!shots[i].dx && !shots[i].dy)
    return true;
...and that's it for notable stuff in shots_add().

Onto shots_update() - what happens to a live shot on every frame? Well, that depends whether it's the player's or not:

if(shots[i].ship)
{
    shots[i].y -= 5;

    if(shots[i].y < -SHIP_SHOT_H)
    {
        shots[i].used = false;
        continue;
    }
}
Those of an eagle-eyed persuasion will have noticed that, back in shots_add(), we didn't bother setting dx and dy for shots from the player's ship; this is because they always move at the same speed (upwards at 5 pixels per frame).

Once shots are completely out-of-view, they're removed from play. As player shots only travel upwards, this is a bit easier to detect than with alien shots, which we'll look at next:

else // alien
{
    shots[i].x += shots[i].dx;
    shots[i].y += shots[i].dy;

    if((shots[i].x < -ALIEN_SHOT_W)
    || (shots[i].x > BUFFER_W)
    || (shots[i].y < -ALIEN_SHOT_H)
    || (shots[i].y > BUFFER_H)
    ) {
        shots[i].used = false;
        continue;
    }
}
Nothing surprising in how these are moved, then: we add the shot's velocity to its position. Likewise, because they can move in any direction, there's more < and >ing to be done, so to speak.

Clash of the pew-pew titans
Next, we need a way of checking whether any shot has hit something. You'll recall the fun we had with collide() earlier on - time to give it a go:

bool shots_collide(bool ship, int x, int y, int w, int h)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        // don't collide with one's own shots
        if(shots[i].ship == ship)
            continue;

        int sw, sh;
        if(ship)
        {
            sw = ALIEN_SHOT_W;
            sh = ALIEN_SHOT_H;
        }
        else
        {
            sw = SHIP_SHOT_W;
            sh = SHIP_SHOT_H;
        }

        if(collide(x, y, x+w, y+h, shots[i].x, shots[i].y, shots[i].x+sw, shots[i].y+sh))
        {
            fx_add(true, shots[i].x + (sw / 2), shots[i].y + (sh / 2));
            shots[i].used = false;
            return true;
        }
    }

    return false;
}
Despite our earlier protestations, this function isn't the most terrible of the bunch:

The x, y, w and h arguments refer to the box around the object we're checking for collision with any shots.
First, we make sure the player's shots don't collide with their own ship (and vice versa for aliens).
Then we run collide (after figuring out the size of the box around this shot).
If collide returns true, we've got stuff to do:
A call to our old friend fx_add to make some sparks.
Removal of the shot from play.
A return true, so that whatever called shots_collide() knows some damage has been done.
You'll see shots_collide() called twice later on. 10 points for each correct guess as to where.

A quick draw
Lastly we have shots_draw(), which is mostly trivial at this point: it just draws the bitmap for every active shot. There is one thing to note when drawing alien shots, though:

ALLEGRO_COLOR tint =
    frame_display
    ? al_map_rgb_f(1, 1, 1)
    : al_map_rgb_f(0.5, 0.5, 0.5)
;
al_draw_tinted_bitmap(sprites.alien_shot, tint, shots[i].x, shots[i].y, 0);
For the player's shots, we use the frame variable to choose a bitmap (either sprites.ship_shot[0] or [1]). In the case of aliens, though, there's only one: sprites.alien_shot.

To give this some pizzazz, then, we flash it in and out with al_draw_tinted_bitmap.

As we cover more and more of the same patterns here, we hope you'll forgive the increased pace; we anticipate that readers' desks are beginning to be flipped at this point. Remember to grab a coffee / beer at some point. Deodorant is good too.

Otherwise, let's push on. Next up, we give the protagonist some well-needed attention.

Ready Player 1
View source
#define SHIP_SPEED 3
#define SHIP_MAX_X (BUFFER_W - SHIP_W)
#define SHIP_MAX_Y (BUFFER_H - SHIP_H)

typedef struct SHIP
{
    int x, y;
    int shot_timer;
    int lives;
    int respawn_timer;
    int invincible_timer;
} SHIP;
SHIP ship;

void ship_init()
{
    ship.x = (BUFFER_W / 2) - (SHIP_W / 2);
    ship.y = (BUFFER_H / 2) - (SHIP_H / 2);
    ship.shot_timer = 0;
    ship.lives = 3;
    ship.respawn_timer = 0;
    ship.invincible_timer = 120;
}

void ship_update()
{
    if(ship.lives < 0)
        return;

    if(ship.respawn_timer)
    {
        ship.respawn_timer--;
        return;
    }

    if(key[ALLEGRO_KEY_LEFT])
        ship.x -= SHIP_SPEED;
    if(key[ALLEGRO_KEY_RIGHT])
        ship.x += SHIP_SPEED;
    if(key[ALLEGRO_KEY_UP])
        ship.y -= SHIP_SPEED;
    if(key[ALLEGRO_KEY_DOWN])
        ship.y += SHIP_SPEED;

    if(ship.x < 0)
        ship.x = 0;
    if(ship.y < 0)
        ship.y = 0;

    if(ship.x > SHIP_MAX_X)
        ship.x = SHIP_MAX_X;
    if(ship.y > SHIP_MAX_Y)
        ship.y = SHIP_MAX_Y;

    if(ship.invincible_timer)
        ship.invincible_timer--;
    else
    {
        if(shots_collide(true, ship.x, ship.y, SHIP_W, SHIP_H))
        {
            int x = ship.x + (SHIP_W / 2);
            int y = ship.y + (SHIP_H / 2);
            fx_add(false, x, y);
            fx_add(false, x+4, y+2);
            fx_add(false, x-2, y-4);
            fx_add(false, x+1, y-5);

            ship.lives--;
            ship.respawn_timer = 90;
            ship.invincible_timer = 180;
        }
    }

    if(ship.shot_timer)
        ship.shot_timer--;
    else if(key[ALLEGRO_KEY_X])
    {
        int x = ship.x + (SHIP_W / 2);
        if(shots_add(true, false, x, ship.y))
            ship.shot_timer = 5;
    }
}

void ship_draw()
{
    if(ship.lives < 0)
        return;
    if(ship.respawn_timer)
        return;
    if(((ship.invincible_timer / 2) % 3) == 1)
        return;

    al_draw_bitmap(sprites.ship, ship.x, ship.y, 0);
}
The player is different from our FX and SHOTs, because there's only one SHIP - so no looping needed. Let's have a look at how things start out:

typedef struct SHIP
{
    int x, y;
    int shot_timer;
    int lives;
    int respawn_timer;
    int invincible_timer;
} SHIP;
SHIP ship;

void ship_init()
{
    ship.x = (BUFFER_W / 2) - (SHIP_W / 2);
    ship.y = (BUFFER_H / 2) - (SHIP_H / 2);
    ship.shot_timer = 0;
    ship.lives = 3;
    ship.respawn_timer = 0;
    ship.invincible_timer = 120;
}
So, they get 3 lives, are centred on the screen, and are invincible - at least for a couple of seconds. These variables might be relatively self-explanatory at this point, but we'll see how they work shortly.

Now let's head onto ship_update():

void ship_update()
{
    if(ship.lives < 0)
        return;

    // ...
A frosty reception. Necessary, though, unless we're planning on the player living forever.

Life ain't fair, though - so if the player has totally run out of lives, there's no ship_update() to do. Likewise, if they've just been blown up, they might be waiting to respawn, constituting another early return:

if(ship.respawn_timer)
{
    ship.respawn_timer--;
    return;
}
Next, we move the ship around according to the keys pressed:

    if(key[ALLEGRO_KEY_LEFT])
        ship.x -= SHIP_SPEED;
    if(key[ALLEGRO_KEY_RIGHT])
        ship.x += SHIP_SPEED;
    if(key[ALLEGRO_KEY_UP])
        ship.y -= SHIP_SPEED;
    if(key[ALLEGRO_KEY_DOWN])
        ship.y += SHIP_SPEED;

    if(ship.x < 0)
        ship.x = 0;
    if(ship.y < 0)
        ship.y = 0;

    if(ship.x > SHIP_MAX_X)
        ship.x = SHIP_MAX_X;
    if(ship.y > SHIP_MAX_Y)
        ship.y = SHIP_MAX_Y;
There's some hemming-in of the player's movements going on here, because we don't want them flying out of the playfield. That's because it'd make it too easy for them to avoid what comes next:

if(ship.invincible_timer)
    ship.invincible_timer--;
else
{
    if(shots_collide(true, ship.x, ship.y, SHIP_W, SHIP_H))
    {
        int x = ship.x + (SHIP_W / 2);
        int y = ship.y + (SHIP_H / 2);
        fx_add(false, x, y);
        fx_add(false, x+4, y+2);
        fx_add(false, x-2, y-4);
        fx_add(false, x+1, y-5);

        ship.lives--;
        ship.respawn_timer = 90;
        ship.invincible_timer = 180;
    }
}
At this point - if they've not got some invincibility to spare - we're checking whether the player is dodging the aliens' barrage successfully by making our first call to shots_collide(). If that comes back positive, it's bad news:

fx_add() gets spammed with new explosions.
ship.lives-- probably speaks for itself.
respawn_timer and invincible_timer are set, to give the player some breathing space.
However, if they were lucky enough to dodge every alien shot currently on the field, they'll be able to fire some shots of their own:

if(ship.shot_timer)
    ship.shot_timer--;
else if(key[ALLEGRO_KEY_X])
{
    int x = ship.x + (SHIP_W / 2);
    if(shots_add(true, false, x, ship.y))
        ship.shot_timer = 5;
}
We use shot_timer to space out the shots a bit; having one appear on every single frame would be a tad excessive. On the other hand, if we're ready to shoot, the X key will trigger it, with shots_add() doing most of the heavy lifting.

Believe it or not, that's almost all there is to say here. All that's left is to draw the ship itself:

void ship_draw()
{
    if(ship.lives < 0)
        return;
    if(ship.respawn_timer)
        return;
    if(((ship.invincible_timer / 2) % 3) == 1)
        return;

    al_draw_bitmap(sprites.ship, ship.x, ship.y, 0);
}
No real feat of engineering, other than to say that the ship obviously isn't drawn when there's a game over (or it's just been blown up), and that it characteristically blinks when invincible:

if(((ship.invincible_timer / 2) % 3) == 1)
This unwieldy equation evaluates to "don't show the ship on the 2nd and 3rd frame in every 6 frames", which happens to be a good balance for a blinking effect.

The villains appear


We're going to implement those aliens now. If you looked at spritesheet.png under a magnifying glass, you'll have seen the 3 distinct types above - and while they all behave pretty similarly, it's the differences between them that bulk out the code here. So, be warned, this is the largest of the sections.

View source
typedef enum ALIEN_TYPE
{
    ALIEN_TYPE_BUG = 0,
    ALIEN_TYPE_ARROW,
    ALIEN_TYPE_THICCBOI,
    ALIEN_TYPE_N
} ALIEN_TYPE;

typedef struct ALIEN
{
    int x, y;
    ALIEN_TYPE type;
    int shot_timer;
    int blink;
    int life;
    bool used;
} ALIEN;

#define ALIENS_N 16
ALIEN aliens[ALIENS_N];

void aliens_init()
{
    for(int i = 0; i < ALIENS_N; i++)
        aliens[i].used = false;
}

void aliens_update()
{
    int new_quota =
        (frames % 120)
        ? 0
        : between(2, 4)
    ;
    int new_x = between(10, BUFFER_W-50);

    for(int i = 0; i < ALIENS_N; i++)
    {
        if(!aliens[i].used)
        {
            // if this alien is unused, should it spawn?
            if(new_quota > 0)
            {
                new_x += between(40, 80);
                if(new_x > (BUFFER_W - 60))
                    new_x -= (BUFFER_W - 60);

                aliens[i].x = new_x;

                aliens[i].y = between(-40, -30);
                aliens[i].type = between(0, ALIEN_TYPE_N);
                aliens[i].shot_timer = between(1, 99);
                aliens[i].blink = 0;
                aliens[i].used = true;

                switch(aliens[i].type)
                {
                    case ALIEN_TYPE_BUG:
                        aliens[i].life = 4;
                        break;
                    case ALIEN_TYPE_ARROW:
                        aliens[i].life = 2;
                        break;
                    case ALIEN_TYPE_THICCBOI:
                        aliens[i].life = 12;
                        break;
                }

                new_quota--;
            }
            continue;
        }

        switch(aliens[i].type)
        {
            case ALIEN_TYPE_BUG:
                if(frames % 2)
                    aliens[i].y++;
                break;

            case ALIEN_TYPE_ARROW:
                aliens[i].y++;
                break;

            case ALIEN_TYPE_THICCBOI:
                if(!(frames % 4))
                    aliens[i].y++;
                break;
        }

        if(aliens[i].y >= BUFFER_H)
        {
            aliens[i].used = false;
            continue;
        }

        if(aliens[i].blink)
            aliens[i].blink--;

        if(shots_collide(false, aliens[i].x, aliens[i].y, ALIEN_W[aliens[i].type], ALIEN_H[aliens[i].type]))
        {
            aliens[i].life--;
            aliens[i].blink = 4;
        }

        int cx = aliens[i].x + (ALIEN_W[aliens[i].type] / 2);
        int cy = aliens[i].y + (ALIEN_H[aliens[i].type] / 2);

        if(aliens[i].life <= 0)
        {
            fx_add(false, cx, cy);

            switch(aliens[i].type)
            {
                case ALIEN_TYPE_BUG:
                    score += 200;
                    break;

                case ALIEN_TYPE_ARROW:
                    score += 150;
                    break;

                case ALIEN_TYPE_THICCBOI:
                    score += 800;
                    fx_add(false, cx-10, cy-4);
                    fx_add(false, cx+4, cy+10);
                    fx_add(false, cx+8, cy+8);
                    break;
            }

            aliens[i].used = false;
            continue;
        }

        aliens[i].shot_timer--;
        if(aliens[i].shot_timer == 0)
        {
            switch(aliens[i].type)
            {
                case ALIEN_TYPE_BUG:
                    shots_add(false, false, cx, cy);
                    aliens[i].shot_timer = 150;
                    break;
                case ALIEN_TYPE_ARROW:
                    shots_add(false, true, cx, aliens[i].y);
                    aliens[i].shot_timer = 80;
                    break;
                case ALIEN_TYPE_THICCBOI:
                    shots_add(false, true, cx-5, cy);
                    shots_add(false, true, cx+5, cy);
                    shots_add(false, true, cx-5, cy + 8);
                    shots_add(false, true, cx+5, cy + 8);
                    aliens[i].shot_timer = 200;
                    break;
            }
        }
    }
}

void aliens_draw()
{
    for(int i = 0; i < ALIENS_N; i++)
    {
        if(!aliens[i].used)
            continue;
        if(aliens[i].blink > 2)
            continue;

        al_draw_bitmap(sprites.alien[aliens[i].type], aliens[i].x, aliens[i].y, 0);
    }
}
This time, we've had something else to define before our struct: the three types we mentioned.

typedef enum ALIEN_TYPE
{
    ALIEN_TYPE_BUG = 0,
    ALIEN_TYPE_ARROW,
    ALIEN_TYPE_THICCBOI,
    ALIEN_TYPE_N
} ALIEN_TYPE;

typedef struct ALIEN
{
    int x, y;
    ALIEN_TYPE type;
    int shot_timer;
    int blink;
    int life;
    bool used;
} ALIEN;

#define ALIENS_N 16
ALIEN aliens[ALIENS_N];
Lots of familiar variables here, but with some fun additions: type, blink and life.

life is the number of hits the alien can take before it explodes, and blink's purpose will become clear shortly - though you can probably make an educated guess.

Filling the quota
In aliens_update(), there's some odd stuff going on right off the bat:

void aliens_update()
{
    int new_quota =
        (frames % 120)
        ? 0
        : between(2, 4)
    ;
    int new_x = between(10, BUFFER_W-50);

    // ...
This is part of the mechanism for adding aliens to the playfield. Remember that global frames variable we declared years ago? Well, this is one of its uses: every 120 frames, we're saying we want a fresh batch of aliens to appear.

So, if it's time, new_quota will be set, along with that mysterious new_x attribute. Either way, we now set off looping through the aliens array.

for(int i = 0; i < ALIENS_N; i++)
    {
        if(!aliens[i].used)
        {
            // if this alien is unused, should it spawn?
            if(new_quota > 0)
            {
                new_x += between(40, 80);
                if(new_x > (BUFFER_W - 60))
                    new_x -= (BUFFER_W - 60);

                aliens[i].x = new_x;

                aliens[i].y = between(-40, -30);
                aliens[i].type = between(0, ALIEN_TYPE_N);
                aliens[i].shot_timer = between(1, 99);
                aliens[i].blink = 0;
                aliens[i].used = true;

                switch(aliens[i].type)
                {
                    case ALIEN_TYPE_BUG:
                        aliens[i].life = 4;
                        break;
                    case ALIEN_TYPE_ARROW:
                        aliens[i].life = 2;
                        break;
                    case ALIEN_TYPE_THICCBOI:
                        aliens[i].life = 12;
                        break;
                }

                new_quota--;
            }
            continue;
        }

        // ...
A bit more happening than the usual if(used) continue then eh? Here, if we come across an unused alien - one that normally wouldn't be updated - we're taking the opportunity to spawn it onto the playfield.

The spawned alien's x is then set, and new_x is nudged by a random amount towards the edge of the screen. Once it goes past a certain point, it's pushed back towards the left, like some kind of ephemeral typewriter.

All this does is ensure an even spread of aliens across the top of the screen. We'd prefer that two aliens didn't arrive on top of each other, because this could look a bit silly (or confusing) to the player.

All other fields of struct ALIEN are then set - other than life, whose initial value depends on the alien's type; we want it such that bigger, slower-moving aliens can take more of a walloping from the player.

With that, our new_quota drops by 1, and we continue looping.

They live!
As for the aliens that are already alive at this point, it's time for an update. Firstly, how fast should they move?

switch(aliens[i].type)
{
    case ALIEN_TYPE_BUG:
        if(frames % 2)
            aliens[i].y++;
        break;

    case ALIEN_TYPE_ARROW:
        aliens[i].y++;
        break;

    case ALIEN_TYPE_THICCBOI:
        if(!(frames % 4))
            aliens[i].y++;
        break;
}
We're using frames here to dictate how fast each type of alien moves. ARROWs are fastest and move down a pixel every frame; BUGs and THICCBOIs move every second and fourth frame respectively.

if(shots_collide(false, aliens[i].x, aliens[i].y, ALIEN_W[aliens[i].type], ALIEN_H[aliens[i].type]))
{
    aliens[i].life--;
    aliens[i].blink = 4;
}
Later, we've got our obligatory call to shots_collide(). If the alien is hit, it (perhaps sadly) doesn't explode immediately, but its life does decrease. blink is also set (which, again, we'll explain later).

We then need to consider whether said alien might be out of luck:

if(aliens[i].life <= 0)
{
    fx_add(false, cx, cy);

    switch(aliens[i].type)
    {
        case ALIEN_TYPE_BUG:
            score += 200;
            break;

        case ALIEN_TYPE_ARROW:
            score += 150;
            break;

        case ALIEN_TYPE_THICCBOI:
            score += 800;
            fx_add(false, cx-10, cy-4);
            fx_add(false, cx+4, cy+10);
            fx_add(false, cx+8, cy+8);
            break;
    }

    aliens[i].used = false;
    continue;
}
If this is indeed the case, type is called upon once again; it's finally time to add to the score! The number of points added depends on the alien's type, as does the number of explosions produced: most aliens produce a meager single explosion, while THICCBOIs add an extra 3.

On the other hand - if this alien is to live to fight another day - it may well want to fight now. Time to add some shots:

aliens[i].shot_timer--;
if(aliens[i].shot_timer == 0)
{
    switch(aliens[i].type)
    {
        case ALIEN_TYPE_BUG:
            shots_add(false, false, cx, cy);
            aliens[i].shot_timer = 150;
            break;
        case ALIEN_TYPE_ARROW:
            shots_add(false, true, cx, aliens[i].y);
            aliens[i].shot_timer = 80;
            break;
        case ALIEN_TYPE_THICCBOI:
            shots_add(false, true, cx-5, cy);
            shots_add(false, true, cx+5, cy);
            shots_add(false, true, cx-5, cy + 8);
            shots_add(false, true, cx+5, cy + 8);
            aliens[i].shot_timer = 200;
            break;
    }
}
More type-dependent stuff here, both for the number of shots fired, and the amount of time before the next batch.

With that, the aliens are up-to-speed. Compared to that, aliens_draw() is pretty minimal:

void aliens_draw()
{
    for(int i = 0; i < ALIENS_N; i++)
    {
        if(!aliens[i].used)
            continue;
        if(aliens[i].blink > 2)
            continue;

        al_draw_bitmap(sprites.alien[aliens[i].type], aliens[i].x, aliens[i].y, 0);
    }
}
However, we finally see blink come into its own here. Because it's set to 4 when an alien is hit, it flickers the alien out for a couple of frames, which should do the trick as a further indicator to the player that they were on target.

Most of the difficult stuff is out of the way now. If you're still reading, you deserve a medal. Or how about some stars?

Shiny stuff


View source
typedef struct STAR
{
    float y;
    float speed;
} STAR;

#define STARS_N ((BUFFER_W / 2) - 1)
STAR stars[STARS_N];

void stars_init()
{
    for(int i = 0; i < STARS_N; i++)
    {
        stars[i].y = between_f(0, BUFFER_H);
        stars[i].speed = between_f(0.1, 1);
    }
}

void stars_update()
{
    for(int i = 0; i < STARS_N; i++)
    {
        stars[i].y += stars[i].speed;
        if(stars[i].y >= BUFFER_H)
        {
            stars[i].y = 0;
            stars[i].speed = between_f(0.1, 1);
        }
    }
}

void stars_draw()
{
    float star_x = 1.5;
    for(int i = 0; i < STARS_N; i++)
    {
        float l = stars[i].speed * 0.8;
        al_draw_pixel(star_x, stars[i].y, al_map_rgb_f(l,l,l));
        star_x += 2;
    }
}
Here's our first bit of polish. Compared with the behemothic structs we've seen so far, stars are simple:

typedef struct STAR
{
    float y;
    float speed;
} STAR;

#define STARS_N ((BUFFER_W / 2) - 1)
STAR stars[STARS_N];
There's no used this time, because all of the stars are permanently displayed. What a treat.

Note the odd definition of STARS_N here: this means there's one star for almost every other horizontal pixel on the playfield.

So, in stars_init(), we scatter the stars across the Y-axis randomly:

void stars_init()
{
    for(int i = 0; i < STARS_N; i++)
    {
        stars[i].y = between_f(0, 240);
        stars[i].speed = between_f(0.1, 1);
    }
}
stars_update() then (perhaps predictably) adds speed to y on every frame. If a star goes out of view, it's nudged back to the top and given a different (but still random) speed:

void stars_update()
{
    for(int i = 0; i < STARS_N; i++)
    {
        stars[i].y += stars[i].speed;
        if(stars[i].y >= BUFFER_H)
        {
            stars[i].y = 0;
            stars[i].speed = between_f(0.1, 1);
        }
    }
}
And, to finish:

void stars_draw()
{
    float star_x = 1;
    for(int i = 0; i < STARS_N; i++)
    {
        float l = stars[i].speed * 0.8;
        al_draw_pixel(star_x, stars[i].y, al_map_rgb_f(l,l,l));
        star_x += 2;
    }
}
This is why we defined STARS_N as we did: in order to get a nice, evenly-distributed set of stars on the screen, we draw one on every other pixel on the X-axis. Cool? No? Okay.

Heads up


Y'all heard of a HUD? This is where we display info to the player on their progress - like their score and remaining lives.

View source
ALLEGRO_FONT* font;
long score_display;

void hud_init()
{
    font = al_create_builtin_font();
    must_init(font, "font");

    score_display = 0;
}

void hud_deinit()
{
    al_destroy_font(font);
}

void hud_update()
{
    if(frames % 2)
        return;

    for(long i = 5; i > 0; i--)
    {
        long diff = 1 << i;
        if(score_display <= (score - diff))
            score_display += diff;
    }
}

void hud_draw()
{
    al_draw_textf(
        font,
        al_map_rgb_f(1,1,1),
        1, 1,
        0,
        "%06ld",
        score_display
    );

    int spacing = LIFE_W + 1;
    for(int i = 0; i < ship.lives; i++)
        al_draw_bitmap(sprites.life, 1 + (i * spacing), 10, 0);

    if(ship.lives < 0)
        al_draw_text(
            font,
            al_map_rgb_f(1,1,1),
            BUFFER_W / 2, BUFFER_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "G A M E  O V E R"
        );
}
Before we display anything of this variety, we've got some setup to do. Firstly, we haven't created a font yet; secondly, how about animating the score a bit?

ALLEGRO_FONT* font;
long score_display;

void hud_init()
{
    font = al_create_builtin_font();
    must_init(font, "font");

    score_display = 0;
}

void hud_deinit()
{
    al_destroy_font(font);
}
No surprises here. Next, let's see how that score_display works:

void hud_update()
{
    if(frames % 2)
        return;

    for(long i = 5; i > 0; i--)
    {
        long diff = 1 << i;
        if(score_display <= (score - diff))
            score_display += diff;
    }
}
What's happening here is that we're gradually increasing score_display until it matches score. However, as with many other things in our game, we're only going to do this every other frame - lest it look frantically fast.

As for how it's increased: there's some bit-shifting trickery at work here. In short, if score_display is a long way behind score, it increases faster. As for how, read the following if you're interested - but, if we're being honest, this is more code-flagellation than important knowledge.

The C neckbeards amount you may know that 1 << i is a computationally cheap way of calculating 2i. In the for loop above, we are checking whether score_display is at least 2i behind score (where i starts at 5 and decreases to 1), and - if this is true - we add 2i to score_display. This happens to give us a nicely adaptive 'rolling' score animation for the numbers we're dealing with.

At long last, we've got everything in place to draw the HUD. Let's examine each piece of hud_draw in turn:

void hud_draw()
{
    al_draw_textf(
        font,
        al_map_rgb_f(1,1,1),
        1, 1,
        0,
        "%06ld",
        score_display
    );

    // ...
First, we draw the score in the upper-left corner. The %06ld format ensures we have lots of leading zeroes - 6 seems to be a good number.

int spacing = LIFE_W + 1;
for(int i = 0; i < ship.lives; i++)
    al_draw_bitmap(sprites.life, 1 + (i * spacing), 10, 0);
Next, the player's remaining lives - one tiny ship sprite for each.

if(ship.lives < 0)
    al_draw_text(
        font,
        al_map_rgb_f(1,1,1),
        BUFFER_W / 2, BUFFER_H / 2,
        ALLEGRO_ALIGN_CENTER,
        "G A M E  O V E R"
    );
Finishing as we started (on a grave note), we let the player know if they're out of lives.

We've now got everything in place. All that remains is to put it all together...

Finale
View source
int main()
{
    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    disp_init();

    audio_init();

    must_init(al_init_image_addon(), "image");
    sprites_init();

    hud_init();

    must_init(al_init_primitives_addon(), "primitives");

    must_init(al_install_audio(), "audio");
    must_init(al_init_acodec_addon(), "audio codecs");
    must_init(al_reserve_samples(16), "reserve samples");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    keyboard_init();
    fx_init();
    shots_init();
    ship_init();
    aliens_init();
    stars_init();

    frames = 0;
    score = 0;

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);

    while(1)
    {
        al_wait_for_event(queue, &event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                fx_update();
                shots_update();
                stars_update();
                ship_update();
                aliens_update();
                hud_update();

                if(key[ALLEGRO_KEY_ESCAPE])
                    done = true;

                redraw = true;
                frames++;
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        keyboard_update(&event);

        if(redraw && al_is_event_queue_empty(queue))
        {
            disp_pre_draw();
            al_clear_to_color(al_map_rgb(0,0,0));

            stars_draw();
            aliens_draw();
            shots_draw();
            fx_draw();
            ship_draw();

            hud_draw();

            disp_post_draw();
            redraw = false;
        }
    }

    sprites_deinit();
    hud_deinit();
    audio_deinit();
    disp_deinit();
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
The crazy thing about our main function is that there's barely anything to say about it. It's just a standard Allegro event loop - of which you've seen plenty in this tutorial - but with all of our hard work from above slotted into it.

Compile & run
Visual Studio users should already be good to go (if they were paying attention earlier).

For everyone else, here's your final compile-and-run command:

gcc game.c -o game $(pkg-config allegro-5 allegro_font-5 allegro_primitives-5 allegro_audio-5 allegro_acodec-5 allegro_image-5 --libs --cflags)
./game
At long last - providing everything's in place (or should we say 'in paste') - you should be greeted with a functional game.



If it doesn't compile, try grabbing a complete copy of the source.

For those who've forgotten the controls amidst the sea of code:

Arrow keys to move.
X to shoot.
Esc to quit.
You want more?
Seriously!? Okay, well while we imagine you'll have already staggered off to the bar by this point, there's a ton of stuff that can be improved with what we've already done. To name a few:

First off, everything's black & white! Add some color; edit the spritesheet, tint what's already there, or make the stars random colors.
Add some music. As we mentioned back in the sound section, The Mod Archive has tons of ol'skool music that Allegro will happily play.
Add high score functionality; find a way for the program to remember the best score it's seen after it restarts.
At the moment, the player can fly into aliens and nothing happens. Use collide() to check for this, and blow up both the player and the alien in question.
Make more aliens (and perhaps stronger aliens) appear as time goes on, so the game gets progressively harder.
When the player's ship (and THICCBOI aliens) explode, fx_add() plays the same sounds multiple times. This is inefficient; figure out how we can avoid this. There are a few ways to do it.
The same problem occurs when THICCBOI aliens shoot, as they spawn 4 shots at a time. Try applying a similar fix there.
Once you've done that, our call to al_reserve_samples() can be given a significantly smaller number.
By following the instructions on Resolution Independence article, make the game fullscreen, and adaptively scale-up the graphics to fill the entire display (rather than having a window with DISP_SCALE locked at 3).
Split up that absolutely huge game.c file. If you've not dabbled in the art of using multiple .c files, this Stack Overflow question is a good place to start.
Add an optional second player with separate controls and score.
And with yet another barrage of information, we draw the a close. We're honoured that you've stuck with us until now. We're not quite done yet though...

Well done for getting this far. But now, the bad news: reading only this tutorial won't be enough!

Learning more
Firstly, we'd recommend messing around with the code you assembled in this tutorial (far more than you've been urged to do already); try to make it your own. Things learnt by experience aren't easily forgotten!

This wiki also has several more in-depth tutorials & guides. Give the ones that interest you a read.

Additionally, Allegro's example programs are a great resource for learning how to use the library, as they tend to each focus on one detail and give you a working example in a straightforward way. As with this tutorial, you should absolutely mess around with their code, seeing what else you can make them do.

Don't overexert yourself
Start small. For goodness sake, start small! Don't aim to create a complete game at first; begin with the parts that make up a game, like making things move, responding to user input, etc. just like we've done in this tutorial. You'll note the huge amount of code that went into making even a simple space shooter!

So, moving forward: the games you go on to create should be simple, but they don't necessarily have to be clones of Pong or Tetris (though implementing either of those games is another fantastic exercise for beginners). Otherwise, try to think of a fun game mechanic and implement that - and when the core gameplay is done, only then should you focus your attention on the details and polishing.

A common mistake is to try to create an RPG (or worse, an MMORPG) as your first serious attempt at a game. Don't do this! We've seen countless examples of novice programmers buckling under the weight of these genres in the forums. Massive projects are often just too hard to take on by yourself without a good degree of experience; the newbie's eyes are too often bigger than his stomach, and even if you've got the motivation to keep going when the sheer scale of your project becomes apparent, you could end up rehashing your game again and again until you land yourself in development hell. If you don't believe us, ask Phil Fish.

Inspiration
This is a big issue when writing games. Trivially, if you can't think of something to write, then you can't write it. At first you'll probably either come up with nothing, or you'll have so many complex and colorful ideas that you'll struggle to commit them to paper - yet alone consider how you might implement them.

If you can't think of anything - relax, drink some water, go for a walk (yes you, heave yourself out of your mother's basement and up into the outside world). Don't demand that you come up with the next Super Mario Bros here and now. Heck, maybe even re-read this tutorial; use the example programs as a base, add new things to them and personalise them more. You'll get a better idea of what can and cannot be done.

Look at commercial games, too - while you play, consider how each mechanic might be implemented. Even better, think about how they could be improved! Don't assume it's completely out of reach; as you gain experience, you'll be able to see different ways of doing things. Remember, the authors wrote it somehow; it must be possible. Even without a Nintendo-sized studio to hand.

If your ideas are too many and complex, the above point still stands: the more games you write, the better you'll become at writing them. Just start simple and get a working game early on, then build upon what you've got. Try implementing bits of the gameplay you've imagined, and see whether they're enjoyable; even better, refine them as you go, and get feedback from people you know. You don't have to treat your original ideas as sacred, and it'll normally become apparent pretty quickly when a mechanic is boring or confusing when you've got a second pair of eyes.

Bon voyage
Last of all, never forget the F word: fun. Games are supposed to be fun; that is, generally speaking, their purpose. You'll find it very difficult to write a fun game if you're not enjoying writing it.

Good luck!
- Your friendly neighbourhood wiki writers
