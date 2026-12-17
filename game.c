#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* -------------------------------------------------------------
   DEEP DELVE - A tiny turn-based dungeon crawler
   Single-file C, standard library only. Compiles to a Windows .exe.
   ------------------------------------------------------------- */

#define MAX_NAME 32
#define MAX_ROOMS 12
#define MAX_INV 8

typedef struct {
    char name[MAX_NAME];
    int hp;
    int max_hp;
    int atk;
    int gold;
    int xp;
    int level;
    int inv_count;
    int inv_potions;
} Player;

typedef struct {
    char name[MAX_NAME];
    int hp;
    int atk;
    int xp_reward;
    int gold_reward;
} Enemy;

typedef struct {
    int visited;
    int has_enemy;
    int has_item;
    int has_potion;
    Enemy enemy;
} Room;

static Player player;
static Room rooms[MAX_ROOMS];
static int room_count = 0;
static int current_room = 0;

static int rand_range(int min, int max) {
    return min + (rand() % (max - min + 1));
}

static void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void pause_game(void) {
    printf("\nPress Enter to continue...");
    clear_input();
}

static void player_init(void) {
    strcpy(player.name, "Hero");
    player.hp = 30;
    player.max_hp = 30;
    player.atk = 5;
    player.gold = 0;
    player.xp = 0;
    player.level = 1;
    player.inv_count = 0;
    player.inv_potions = 2;
}

static void generate_dungeon(void) {
    const char *enemy_names[] = {"Goblin", "Skeleton", "Slime", "Orc", "Bat"};
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].visited = 0;
        rooms[i].has_enemy = rand_range(0, 1);
        rooms[i].has_item = rand_range(0, 1);
        rooms[i].has_potion = rand_range(0, 1);
        if (rooms[i].has_enemy) {
            int e = rand_range(0, 4);
            strcpy(rooms[i].enemy.name, enemy_names[e]);
            rooms[i].enemy.hp = 10 + (player.level * 5) + rand_range(0, 10);
            rooms[i].enemy.atk = 3 + player.level + rand_range(0, 4);
            rooms[i].enemy.xp_reward = 15 + rand_range(0, 15);
            rooms[i].enemy.gold_reward = 5 + rand_range(0, 10);
        }
    }
    rooms[0].has_enemy = 0; /* starting room is safe */
    rooms[0].visited = 1;
    room_count = MAX_ROOMS;
    current_room = 0;
}

static void show_status(void) {
    printf("\n=== %s ===\n", player.name);
    printf("Level: %d  |  HP: %d/%d  |  ATK: %d\n", player.level, player.hp, player.max_hp, player.atk);
    printf("XP: %d  |  Gold: %d  |  Potions: %d\n", player.xp, player.gold, player.inv_potions);
    printf("Room: %d/%d\n", current_room + 1, room_count);
}

static void gain_xp(int amount) {
    player.xp += amount;
    printf("You gained %d XP!\n", amount);
    while (player.xp >= player.level * 20) {
        player.xp -= player.level * 20;
        player.level++;
        player.max_hp += 10;
        player.hp = player.max_hp;
        player.atk += 2;
        printf("*** LEVEL UP! You are now level %d! ***\n", player.level);
        printf("HP restored to %d, ATK increased to %d.\n", player.max_hp, player.atk);
    }
}

static void combat(Enemy *e) {
    int choice;
    printf("\n--- A wild %s appears! (HP %d, ATK %d) ---\n", e->name, e->hp, e->atk);
    while (e->hp > 0 && player.hp > 0) {
        printf("\n%s HP: %d | %s HP: %d\n", player.name, player.hp, e->name, e->hp);
        printf("1) Attack\n2) Use Potion (Heal 15)\n3) Run\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            clear_input();
            continue;
        }
        clear_input();

        if (choice == 1) {
            int dmg = rand_range(player.atk - 2, player.atk + 3);
            if (dmg < 1) dmg = 1;
            e->hp -= dmg;
            printf("You hit the %s for %d damage!\n", e->name, dmg);
        } else if (choice == 2) {
            if (player.inv_potions > 0) {
                player.inv_potions--;
                player.hp += 15;
                if (player.hp > player.max_hp) player.hp = player.max_hp;
                printf("You drank a potion and healed to %d HP.\n", player.hp);
            } else {
                printf("No potions left!\n");
            }
        } else if (choice == 3) {
            if (rand_range(0, 1)) {
                printf("You escaped safely.\n");
                return;
            } else {
                printf("You failed to escape!\n");
            }
        } else {
            printf("Invalid choice.\n");
            continue;
        }

        if (e->hp > 0) {
            int edmg = rand_range(e->atk - 2, e->atk + 2);
            if (edmg < 1) edmg = 1;
            player.hp -= edmg;
            printf("The %s hits you for %d damage!\n", e->name, edmg);
        }
    }

    if (player.hp <= 0) {
        printf("\nYou have been defeated by the %s...\n", e->name);
        return;
    }

    printf("\nYou defeated the %s!\n", e->name);
    gain_xp(e->xp_reward);
    player.gold += e->gold_reward;
    printf("You found %d gold.\n", e->gold_reward);
}

static void explore_room(void) {
    Room *r = &rooms[current_room];
    r->visited = 1;

    printf("\nYou enter Room %d.\n", current_room + 1);

    if (r->has_enemy) {
        combat(&r->enemy);
        r->has_enemy = 0;
        if (player.hp <= 0) return;
    }

    if (r->has_potion) {
        printf("You found a health potion!\n");
        player.inv_potions++;
        r->has_potion = 0;
    }

    if (r->has_item) {
        int found = rand_range(0, 2);
        if (found == 0) {
            player.atk += 2;
            printf("You found a sharp sword! ATK +2 (now %d).\n", player.atk);
        } else {
            player.max_hp += 5;
            player.hp += 5;
            printf("You found ancient armor! Max HP +5 (now %d).\n", player.max_hp);
        }
        r->has_item = 0;
    }

    if (!r->has_enemy && !r->has_potion && !r->has_item) {
        printf("The room is quiet. Nothing of interest here.\n");
    }
}

static void move_player(void) {
    int dir;
    printf("\nMove to which room? (1-%d): ", room_count);
    if (scanf("%d", &dir) != 1) {
        clear_input();
        printf("Invalid input.\n");
        return;
    }
    clear_input();
    dir -= 1;
    if (dir < 0 || dir >= room_count) {
        printf("That room does not exist.\n");
        return;
    }
    current_room = dir;
}

static void rest(void) {
    if (player.hp >= player.max_hp) {
        printf("You are already at full health.\n");
        return;
    }
    int heal = player.max_hp / 2;
    if (heal < 5) heal = 5;
    player.hp += heal;
    if (player.hp > player.max_hp) player.hp = player.max_hp;
    printf("You rest and recover %d HP. Now %d/%d.\n", heal, player.hp, player.max_hp);
}

static void show_map(void) {
    int i;
    printf("\nDungeon Map:\n");
    for (i = 0; i < room_count; i++) {
        if (i == current_room) printf("[You] ");
        else if (rooms[i].visited) printf("[%d] ", i + 1);
        else printf("[?] ");
        if ((i + 1) % 4 == 0) printf("\n");
    }
    printf("\n");
}

static void show_help(void) {
    printf("\nCommands:\n");
    printf("  m   - Move to another room\n");
    printf("  e   - Explore current room (fight/loot)\n");
    printf("  r   - Rest and recover HP\n");
    printf("  s   - Show status\n");
    printf("  p   - Show dungeon map\n");
    printf("  h   - Show this help\n");
    printf("  q   - Quit game\n");
}

int main(void) {
    char cmd[16];
    srand((unsigned int)time(NULL));

    printf("========================================\n");
    printf("       W E L C O M E  T O  D E E P\n");
    printf("           D E L V E\n");
    printf("========================================\n");
    printf("A turn-based dungeon crawler.\n");
    printf("Survive the dungeon, gain levels, and\n");
    printf("collect as much gold as you can.\n\n");

    player_init();
    generate_dungeon();

    while (player.hp > 0) {
        show_status();
        printf("\nCommand (h for help): ");
        if (scanf("%15s", cmd) != 1) {
            clear_input;
            break;
        }
        clear_input();

        if (strcmp(cmd, "h") == 0 || strcmp(cmd, "help") == 0) {
            show_help();
        } else if (strcmp(cmd, "s") == 0 || strcmp(cmd, "status") == 0) {
            show_status();
        } else if (strcmp(cmd, "p") == 0 || strcmp(cmd, "map") == 0) {
            show_map();
        } else if (strcmp(cmd, "e") == 0 || strcmp(cmd, "explore") == 0) {
            explore_room();
        } else if (strcmp(cmd, "m") == 0 || strcmp(cmd, "move") == 0) {
            move_player();
        } else if (strcmp(cmd, "r") == 0 || strcmp(cmd, "rest") == 0) {
            rest();
        } else if (strcmp(cmd, "q") == 0 || strcmp(cmd, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Unknown command. Type 'h' for help.\n");
        }
    }

    if (player.hp <= 0) {
        printf("\n=== GAME OVER ===\n");
        printf("Final score: %d gold, level %d.\n", player.gold, player.level);
    }

    printf("\nFinal Gold: %d  |  Final Level: %d\n", player.gold, player.level);
    printf("Thanks for playing Deep Delve!\n");
    return 0;
}
