#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_BLOCKS 10
#define MAX_PROCESSES 10

int memory[MAX_BLOCKS];
int original_memory[MAX_BLOCKS];
int process[MAX_PROCESSES];
int allocation[MAX_PROCESSES];

int block_count = 0;
int process_count = 0;

int
get_input(void)
{
    char buf[16];
    gets(buf, sizeof(buf));
    return atoi(buf);
}

void
input_memory(void)
{
    int i;

    printf("\nEnter number of memory blocks (1-10): ");
    block_count = get_input();

    if (block_count < 1 || block_count > MAX_BLOCKS) {
        printf("Invalid number of blocks!\n");
        block_count = 0;
        return;
    }

    for (i = 0; i < block_count; i++) {
        printf("Enter size of Block %d: ", i + 1);
        memory[i] = get_input();

        if (memory[i] <= 0) {
            printf("Invalid block size!\n");
            block_count = 0;
            return;
        }

        original_memory[i] = memory[i];
    }

    printf("\nMemory blocks added successfully!\n");
}

void
input_processes(void)
{
    int i;

    printf("\nEnter number of processes (1-10): ");
    process_count = get_input();

    if (process_count < 1 || process_count > MAX_PROCESSES) {
        printf("Invalid number of processes!\n");
        process_count = 0;
        return;
    }

    for (i = 0; i < process_count; i++) {
        printf("Enter size of Process %d: ", i + 1);
        process[i] = get_input();

        if (process[i] <= 0) {
            printf("Invalid process size!\n");
            process_count = 0;
            return;
        }
    }

    printf("\nProcesses added successfully!\n");
}

void
reset_memory(void)
{
    int i;

    for (i = 0; i < block_count; i++)
        memory[i] = original_memory[i];

    for (i = 0; i < process_count; i++)
        allocation[i] = -1;
}

void
display_results(void)
{
    int i;

    printf("\n========== ALLOCATION RESULTS ==========\n");

    printf("\nProcess\tSize\tMemory Block\n");

    for (i = 0; i < process_count; i++) {
        if (allocation[i] != -1) {
            printf("P%d\t%d\tBlock %d\n",
                   i + 1, process[i], allocation[i] + 1);
        } else {
            printf("P%d\t%d\tNot Allocated\n",
                   i + 1, process[i]);
        }
    }

    printf("\n========== REMAINING MEMORY ==========\n");

    for (i = 0; i < block_count; i++) {
        printf("Block %d: %d KB remaining\n",
               i + 1, memory[i]);
    }
}

void
first_fit(void)
{
    int i, j;

    reset_memory();

    for (i = 0; i < process_count; i++) {
        for (j = 0; j < block_count; j++) {
            if (memory[j] >= process[i]) {
                allocation[i] = j;
                memory[j] -= process[i];
                break;
            }
        }
    }

    printf("\nFirst Fit Allocation Completed!\n");
    display_results();
}

void
best_fit(void)
{
    int i, j;
    int best;

    reset_memory();

    for (i = 0; i < process_count; i++) {
        best = -1;

        for (j = 0; j < block_count; j++) {
            if (memory[j] >= process[i]) {
                if (best == -1 || memory[j] < memory[best])
                    best = j;
            }
        }

        if (best != -1) {
            allocation[i] = best;
            memory[best] -= process[i];
        }
    }

    printf("\nBest Fit Allocation Completed!\n");
    display_results();
}

void
worst_fit(void)
{
    int i, j;
    int worst;

    reset_memory();

    for (i = 0; i < process_count; i++) {
        worst = -1;

        for (j = 0; j < block_count; j++) {
            if (memory[j] >= process[i]) {
                if (worst == -1 || memory[j] > memory[worst])
                    worst = j;
            }
        }

        if (worst != -1) {
            allocation[i] = worst;
            memory[worst] -= process[i];
        }
    }

    printf("\nWorst Fit Allocation Completed!\n");
    display_results();
}

int
main(void)
{
    int choice;

    while (1) {
        printf("\n========================================\n");
        printf("              MODULE 3\n");
        printf("     MEMORY ALLOCATION MANAGEMENT\n");
        printf("========================================\n");

        printf("1. Enter Memory Blocks\n");
        printf("2. Enter Processes\n");
        printf("3. First Fit Allocation\n");
        printf("4. Best Fit Allocation\n");
        printf("5. Worst Fit Allocation\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        choice = get_input();

        if (choice == 1) {
            input_memory();
        } else if (choice == 2) {
            input_processes();
        } else if (choice == 3) {
            if (block_count == 0 || process_count == 0)
                printf("\nEnter memory blocks and processes first!\n");
            else
                first_fit();
        } else if (choice == 4) {
            if (block_count == 0 || process_count == 0)
                printf("\nEnter memory blocks and processes first!\n");
            else
                best_fit();
        } else if (choice == 5) {
            if (block_count == 0 || process_count == 0)
                printf("\nEnter memory blocks and processes first!\n");
            else
                worst_fit();
        } else if (choice == 6) {
            printf("\nExiting Memory Allocation Management...\n");
            exit(0);
        } else {
            printf("\nInvalid choice! Try again.\n");
        }
    }
}
