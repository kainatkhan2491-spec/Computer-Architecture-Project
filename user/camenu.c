#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
    char buf[10];
    int choice;

    while (1) {
        printf("\n========================================\n");
        printf("       COMPUTER ARCHITECTURE PROJECT\n");
        printf("========================================\n");
        printf("\n              MODULES\n\n");
        printf("1. CPU Scheduling Management\n");
        printf("2. Cache Memory Management\n");
        printf("3. Memory Allocation Management\n");
        printf("4. Exit\n");
        printf("\nEnter your choice: ");

        gets(buf, sizeof(buf));
        choice = atoi(buf);

        if (choice == 1) {
            int pid = fork();

            if (pid == 0) {
                char *args[] = {"cpumgr", 0};
                exec("cpumgr", args);
                printf("Error: Could not open CPU Scheduling module.\n");
                exit(1);
            } else if (pid > 0) {
                wait(0);
            } else {
                printf("Fork failed!\n");
            }
        }
        else if (choice == 2) {
            int pid = fork();

            if (pid == 0) {
                char *args[] = {"cachemgr", 0};
                exec("cachemgr", args);
                printf("Error: Could not open Cache Memory module.\n");
                exit(1);
            } else if (pid > 0) {
                wait(0);
            } else {
                printf("Fork failed!\n");
            }
        }
        else if (choice == 3) {
            int pid = fork();

            if (pid == 0) {
                char *args[] = {"memmgr", 0};
                exec("memmgr", args);
                printf("Error: Could not open Memory Allocation module.\n");
                exit(1);
            } else if (pid > 0) {
                wait(0);
            } else {
                printf("Fork failed!\n");
            }
        }
        else if (choice == 4) {
            printf("\nExiting Computer Architecture Project...\n");
            exit(0);
        }
        else {
            printf("\nInvalid choice! Try again.\n");
        }
    }
}
