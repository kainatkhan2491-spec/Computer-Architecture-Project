#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define CACHE_SIZE 4

struct CacheLine {
    int valid;
    int address;
    int data;
    int inserted;
    int last_used;
};

struct CacheLine cache[CACHE_SIZE];

int mapping_mode = 1;
int replacement_mode = 1;
int timer = 0;
int hits = 0;
int misses = 0;

int
get_input(void)
{
    char buf[16];
    gets(buf, sizeof(buf));
    return atoi(buf);
}

void
initialize_cache(void)
{
    int i;

    for (i = 0; i < CACHE_SIZE; i++) {
        cache[i].valid = 0;
        cache[i].address = 0;
        cache[i].data = 0;
        cache[i].inserted = 0;
        cache[i].last_used = 0;
    }

    hits = 0;
    misses = 0;
    timer = 0;
}

int
find_cache_line(int address)
{
    int i;

    if (mapping_mode == 1) {
        i = address % CACHE_SIZE;

        if (cache[i].valid && cache[i].address == address)
            return i;

        return -1;
    }

    for (i = 0; i < CACHE_SIZE; i++) {
        if (cache[i].valid && cache[i].address == address)
            return i;
    }

    return -1;
}

int
select_cache_line(int address)
{
    int i;
    int selected = 0;

    if (mapping_mode == 1)
        return address % CACHE_SIZE;

    for (i = 0; i < CACHE_SIZE; i++) {
        if (!cache[i].valid)
            return i;
    }

    for (i = 1; i < CACHE_SIZE; i++) {
        if (replacement_mode == 1) {
            if (cache[i].inserted < cache[selected].inserted)
                selected = i;
        } else {
            if (cache[i].last_used < cache[selected].last_used)
                selected = i;
        }
    }

    return selected;
}

void
cache_read_write(void)
{
    int operation;
    int address;
    int value;
    int index;

    printf("\n1. Read Data\n");
    printf("2. Write Data\n");
    printf("Enter operation: ");
    operation = get_input();

    if (operation != 1 && operation != 2) {
        printf("Invalid operation!\n");
        return;
    }

    printf("Enter memory address: ");
    address = get_input();

    if (address < 0) {
        printf("Invalid address!\n");
        return;
    }

    timer++;
    index = find_cache_line(address);

    if (index >= 0) {
        hits++;
        cache[index].last_used = timer;
        printf("\nCache HIT!\n");

        if (operation == 1) {
            printf("Data found: %d\n", cache[index].data);
        } else {
            printf("Enter new data: ");
            value = get_input();
            cache[index].data = value;
            printf("Data written successfully!\n");
        }

        return;
    }

    misses++;
    printf("\nCache MISS!\n");

    if (operation == 2) {
        printf("Enter data to write: ");
        value = get_input();
    } else {
        value = address * 10;
    }

    index = select_cache_line(address);

    cache[index].valid = 1;
    cache[index].address = address;
    cache[index].data = value;
    cache[index].inserted = timer;
    cache[index].last_used = timer;

    if (operation == 1)
        printf("Data loaded from main memory: %d\n", value);
    else
        printf("Data written into cache successfully!\n");
}

void
cache_mapping(void)
{
    int choice;

    printf("\n========== CACHE MAPPING ==========\n");
    printf("1. Direct Mapping\n");
    printf("2. Fully Associative Mapping\n");
    printf("Enter choice: ");

    choice = get_input();

    if (choice == 1 || choice == 2) {
        mapping_mode = choice;
        initialize_cache();
        printf("Mapping mode changed successfully!\n");
        printf("Cache has been cleared.\n");
    } else {
        printf("Invalid choice!\n");
    }
}

void
cache_replacement(void)
{
    int choice;

    printf("\n========== CACHE REPLACEMENT ==========\n");
    printf("1. FIFO Replacement\n");
    printf("2. LRU Replacement\n");
    printf("Enter choice: ");

    choice = get_input();

    if (choice == 1 || choice == 2) {
        replacement_mode = choice;
        initialize_cache();
        printf("Replacement policy changed successfully!\n");
        printf("Cache has been cleared.\n");
    } else {
        printf("Invalid choice!\n");
    }
}

void
view_cache_status(void)
{
    int i;

    printf("\n========== CACHE STATUS ==========\n");

    for (i = 0; i < CACHE_SIZE; i++) {
        printf("\nCache Line %d:\n", i);

        if (cache[i].valid) {
            printf("Address: %d\n", cache[i].address);
            printf("Data: %d\n", cache[i].data);
        } else {
            printf("Empty\n");
        }
    }

    printf("\nTotal Hits: %d\n", hits);
    printf("Total Misses: %d\n", misses);
}

int
main(void)
{
    int choice;

    initialize_cache();

    while (1) {
        printf("\n========================================\n");
        printf("              MODULE 2\n");
        printf("       CACHE MEMORY MANAGEMENT\n");
        printf("========================================\n");
        printf("1. Cache Read/Write\n");
        printf("2. Cache Mapping\n");
        printf("3. Cache Replacement\n");
        printf("4. View Cache Status\n");
        printf("5. Exit\n");
        printf("\nEnter your choice: ");

        choice = get_input();

        if (choice == 1) {
            cache_read_write();
        } else if (choice == 2) {
            cache_mapping();
        } else if (choice == 3) {
            cache_replacement();
        } else if (choice == 4) {
            view_cache_status();
        } else if (choice == 5) {
            printf("\nExiting Cache Memory Management...\n");
            exit(0);
        } else {
            printf("\nInvalid choice! Try again.\n");
        }
    }
}
