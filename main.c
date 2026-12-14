#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define COUNT 6

typedef struct {
    const char *name;
    const char *tagline;
    const char *age;
    const char *palette;
    const char *style;
    const char *personality;
    const char *story;
    const char *portrait;
} Character;

static const Character cast[COUNT] = {
    {
        "Ren Akiyama", "The moonlit greenhouse keeper", "22",
        "Sage, cream, and soft gold",
        "Oversized cardigan, pleated trousers, pressed flowers, tiny moon pin",
        "Gentle, observant, quietly funny",
        "Ren tends a rooftop garden above the city library. He names every plant, "
        "keeps a notebook of cloud shapes, and is trying to grow a blue rose.",
        "       .-''''-.       \n"
        "      /  .--.  \\      \n"
        "     |  ( o o )  |     \n"
        "     |    >     |      \n"
        "      \\  '--'  /      \n"
        "     __\\______/__     \n"
        "    /  /|    |\\  \\    \n"
        "       /|____|\\        \n"
        "        /    \\         "
    },
    {
        "Haru Mizuno", "The tiny comet of the night market", "21",
        "Coral, midnight blue, and silver",
        "Ribboned sailor jacket, flowing shorts, star earrings, high-top sneakers",
        "Energetic, generous, spectacularly bad at haggling",
        "Haru helps at his aunt's lantern stall and makes miniature paper constellations. "
        "He wants to take his handmade decorations to the summer festival.",
        "       .-''''-.       \n"
        "      /  .--.  \\      \n"
        "     |  ( ^ ^ )  |     \n"
        "     |   \\___/   |     \n"
        "      \\  '---'  /      \n"
        "     __\\______/__     \n"
        "    /  /| /\\ |\\  \\    \n"
        "       /|/  \\|\\        \n"
        "        /____\\         "
    },
    {
        "Sora Fujimoto", "A melody in a sunlit room", "24",
        "Lavender, pearl, and warm peach",
        "Lace-collar blouse, tailored vest, ribbon tie, elegant ankle boots",
        "Patient, thoughtful, a little dramatic about tea",
        "Sora is a piano tuner who can identify a song from a few notes. On weekends, "
        "he performs gentle pop arrangements at a neighborhood cafe.",
        "       .-''''-.       \n"
        "      /  .--.  \\      \n"
        "     |  ( - - )  |     \n"
        "     |    ___   |      \n"
        "      \\  '--'  /      \n"
        "     __\\______/__     \n"
        "    /  /| <> |\\  \\    \n"
        "       /|____|\\        \n"
        "        /|  |\\         "
    },
    {
        "Kaito Hoshino", "The arcade's reigning rhythm star", "20",
        "Electric teal, black, and bubblegum pink",
        "Sporty cropped jacket over a fully covered tee, pleated skort, leg warmers",
        "Playful, competitive, always cheers for beginners",
        "Kaito works at a small arcade and is training for a dance-game tournament. "
        "His lucky charm is a plush dumpling clipped to his bag.",
        "       .-''''-.       \n"
        "      /  .--.  \\      \n"
        "     |  ( > < )  |     \n"
        "     |    3     |      \n"
        "      \\  '---'  /      \n"
        "     __\\______/__     \n"
        "    /  /| ** |\\  \\    \n"
        "       /|____|\\        \n"
        "       _/  \\_          "
    },
    {
        "Yuki Tachibana", "A quiet spell in the snow", "23",
        "Ice blue, charcoal, and cranberry",
        "Long soft scarf, wool coat, knit gloves, snowflake hair clips",
        "Reserved, kind, has a surprisingly sharp wit",
        "Yuki illustrates children's books from a cabin near the mountains. His current "
        "project follows a lost snow spirit looking for its way home.",
        "       .-''''-.       \n"
        "      /  .--.  \\      \n"
        "     |  ( o o )  |     \n"
        "     |    .     |      \n"
        "      \\  '---'  /      \n"
        "     __\\______/__     \n"
        "    /  /| ~~ |\\  \\    \n"
        "       /|____|\\        \n"
        "        / || \\         "
    },
    {
        "Nico Amamiya", "The velvet-voiced little star", "25",
        "Plum, rose gold, and midnight",
        "Velvet stage jacket, satin bow, starry tights, polished boots",
        "Confident on stage, bashful when complimented",
        "Nico sings in an indie theater troupe and designs his own costumes. He hopes "
        "to write a cozy musical about a very haunted bakery.",
        "       .-''''-.       \n"
        "      /  .--.  \\      \n"
        "     |  ( * * )  |     \n"
        "     |    o     |      \n"
        "      \\  '---'  /      \n"
        "     __\\______/__     \n"
        "    /  /| >< |\\  \\    \n"
        "       /|____|\\        \n"
        "       /|    |\\        "
    }
};

static void enable_color(void) {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out != INVALID_HANDLE_VALUE && GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

static void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void pause_enter(void) {
    char line[16];
    printf("\n  Press ENTER to return to the menu...");
    (void)fgets(line, sizeof line, stdin);
}

static void header(void) {
    printf("\033[95m");
    puts("  +======================================================================+");
    puts("  |  F A N C Y   F A N T A S Y   G A L L E R Y                         |");
    puts("  |  Original anime-inspired character cards  *  All characters 20+     |");
    puts("  +======================================================================+");
    printf("\033[0m\n");
}

static void show_card(int index) {
    const Character *c = &cast[index];
    clear_screen();
    header();
    printf("\033[96m  %s\033[0m  |  Age %s\n", c->name, c->age);
    printf("  %s\n\n", c->tagline);
    printf("  \033[93m%s\033[0m\n\n", c->portrait);
    printf("  PALETTE      %s\n", c->palette);
    printf("  STYLE        %s\n", c->style);
    printf("  PERSONALITY  %s\n\n", c->personality);
    printf("  STORY\n  %s\n", c->story);
    pause_enter();
}

static void show_roster(void) {
    int i;
    clear_screen();
    header();
    puts("  MEET THE CAST\n");
    for (i = 0; i < COUNT; ++i)
        printf("  %d. %-20s  Age %s  —  %s\n",
               i + 1, cast[i].name, cast[i].age, cast[i].tagline);
    puts("\n  Each character is an original adult with their own style and story.");
    pause_enter();
}

static int get_choice(void) {
    char buffer[64];
    int choice;
    printf("\n  Choose an option: ");
    if (!fgets(buffer, sizeof buffer, stdin))
        return 0;
    if (sscanf(buffer, "%d", &choice) != 1)
        return -1;
    return choice;
}

int main(void) {
    int choice;
    enable_color();
    srand((unsigned int)time(NULL));

    for (;;) {
        clear_screen();
        header();
        puts("  A pocket-sized parade of original characters.");
        puts("  Pick a portrait to read their profile and little story.\n");
        puts("   1 - Ren Akiyama       2 - Haru Mizuno");
        puts("   3 - Sora Fujimoto     4 - Kaito Hoshino");
        puts("   5 - Yuki Tachibana    6 - Nico Amamiya");
        puts("\n   7 - Browse the full roster");
        puts("   8 - Surprise me");
        puts("   9 - About this gallery");
        puts("   0 - Exit");
        choice = get_choice();

        if (choice >= 1 && choice <= COUNT) {
            show_card(choice - 1);
        } else if (choice == 7) {
            show_roster();
        } else if (choice == 8) {
            show_card(rand() % COUNT);
        } else if (choice == 9) {
            clear_screen();
            header();
            puts("  A cozy, text-art character gallery made from scratch.");
            puts("  No external images, accounts, network access, or extra files.");
            puts("  The cast is fictional, original, and made up of adults.");
            puts("  Fashion and stories are presented in a nonsexual way.");
            pause_enter();
        } else if (choice == 0) {
            clear_screen();
            puts("\n  Thanks for visiting the gallery. Take care!\n");
            return 0;
        } else {
            puts("\n  That isn't on the menu. Pick a number from 0 to 9.");
            pause_enter();
        }
    }
}
