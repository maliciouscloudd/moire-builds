#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[32];
    int hp;
    int max_hp;
    int attack;
    int gold;
    int xp;
} Enemy;

typedef struct {
    char name[32];
    int hp;
    int max_hp;
    int attack;
    int level;
    int xp;
    int gold;
    int potions;
    int goblins_defeated;
    int has_relic;
} Hero;

static Hero hero;

static int ask_number(const char *prompt, int min, int max) {
    char line[128];
    char *end;
    long value;

    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin))
            return -1;

        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
            end++;

        if (end != line && *end == '\0' && value >= min && value <= max)
            return (int)value;

        printf("Enter a number from %d to %d.\n", min, max);
    }
}

static void pause_for_enter(void) {
    char line[8];
    printf("\nPress Enter to continue...");
    (void)fgets(line, sizeof(line), stdin);
}

static void show_status(void) {
    printf("\n========== %s ==========\n", hero.name);
    printf("Level %d   HP %d/%d   Attack %d\n",
           hero.level, hero.hp, hero.max_hp, hero.attack);
    printf("XP %d/%d   Gold %d   Potions %d\n",
           hero.xp, hero.level * 20, hero.gold, hero.potions);
    printf("Goblin bounty: %d/3 goblins\n", hero.goblins_defeated);
    printf("Ancient relic: %s\n", hero.has_relic ? "found" : "not yet found");
    printf("==============================\n");
}

static void gain_xp(int amount) {
    hero.xp += amount;
    printf("You gain %d XP.\n", amount);

    while (hero.xp >= hero.level * 20) {
        hero.xp -= hero.level * 20;
        hero.level++;
        hero.max_hp += 8;
        hero.attack += 2;
        hero.hp = hero.max_hp;
        printf("\n*** LEVEL UP! You are now level %d. ***\n", hero.level);
        printf("Your maximum HP and attack increase. You feel fully restored!\n");
    }
}

static void use_potion(void) {
    int healed;

    if (hero.potions <= 0) {
        printf("You have no potions left.\n");
        return;
    }
    if (hero.hp == hero.max_hp) {
        printf("You are already at full health.\n");
        return;
    }

    hero.potions--;
    healed = 18;
    if (hero.hp + healed > hero.max_hp)
        healed = hero.max_hp - hero.hp;
    hero.hp += healed;
    printf("You drink a potion and recover %d HP. (HP %d/%d)\n",
           healed, hero.hp, hero.max_hp);
}

/* Returns 1 for victory, 0 for a successful escape, and -1 for defeat/EOF. */
static int battle(Enemy enemy, int is_boss) {
    int defending = 0;

    printf("\nA %s appears! (HP %d, Attack %d)\n",
           enemy.name, enemy.hp, enemy.attack);

    while (hero.hp > 0 && enemy.hp > 0) {
        int choice;
        int damage;

        printf("\n%s: %d/%d HP   %s: %d HP\n",
               hero.name, hero.hp, hero.max_hp, enemy.name, enemy.hp);
        printf("1) Attack   2) Defend   3) Drink potion%s\n",
               is_boss ? "" : "   4) Flee");

        choice = ask_number("> ", 1, is_boss ? 3 : 4);
        if (choice < 0)
            return -1;

        if (choice == 1) {
            damage = hero.attack + rand() % 5;
            if (rand() % 10 == 0) {
                damage *= 2;
                printf("Critical hit! ");
            }
            enemy.hp -= damage;
            printf("You strike the %s for %d damage.\n", enemy.name, damage);
        } else if (choice == 2) {
            defending = 1;
            printf("You brace yourself for the next attack.\n");
        } else if (choice == 3) {
            use_potion();
        } else {
            if (rand() % 100 < 65) {
                printf("You escape safely.\n");
                return 0;
            }
            printf("You fail to get away!\n");
        }

        if (enemy.hp <= 0)
            break;

        damage = enemy.attack + rand() % 4;
        if (defending) {
            damage = (damage + 1) / 2;
            defending = 0;
            printf("Your guard softens the blow. ");
        }
        hero.hp -= damage;
        if (hero.hp < 0)
            hero.hp = 0;
        printf("The %s hits you for %d damage. (HP %d/%
