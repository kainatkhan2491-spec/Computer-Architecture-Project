
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX 10

struct Process {
    int pid;
    int burst;
    int priority;
    int remaining;
    int state;
};

struct Process p[MAX];

int count = 0;

int getNumber(char *message) {
    char buf[16];
    int n = 0;

    printf("%s", message);
    gets(buf, sizeof(buf));

    while (buf[n] >= '0' && buf[n] <= '9') {
        n++;
    }

    buf[n] = '\0';
    return atoi(buf);
}

void addProcesses() {
    count = getNumber("Enter number of processes (1-10): ");

    if (count < 1 || count > MAX) {
        printf("Invalid number of processes!\n");
        count = 0;
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nProcess P%d\n", i + 1);

        p[i].pid = i + 1;
        p[i].burst = getNumber("Burst Time: ");
        p[i].priority = getNumber("Priority: ");
        p[i].remaining = p[i].burst;
        p[i].state = 1;

        if (p[i].burst <= 0) {
            printf("Invalid burst time!\n");
            count = 0;
            return;
        }
    }

    printf("\nProcesses added successfully!\n");
}

void priorityScheduling() {
    if (count == 0) {
        printf("Please add processes first!\n");
        return;
    }

    int order[MAX];

    for (int i = 0; i < count; i++)
        order[i] = i;

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (p[order[i]].priority > p[order[j]].priority) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    int time = 0;

    printf("\n===== PRIORITY SCHEDULING =====\n");
    printf("Lower priority number = Higher priority\n\n");

    printf("PID\tBurst\tPriority\tWaiting\tTurnaround\n");

    for (int i = 0; i < count; i++) {
        int k = order[i];

        printf("P%d\t%d\t%d\t\t%d\t%d\n",
               p[k].pid, p[k].burst, p[k].priority,
               time, time + p[k].burst);

        time += p[k].burst;
    }
}

void roundRobin() {
    if (count == 0) {
        printf("Please add processes first!\n");
        return;
    }

    int quantum = getNumber("Enter Time Quantum: ");

    if (quantum <= 0) {
        printf("Invalid time quantum!\n");
        return;
    }

    int remaining[MAX];
    int waiting[MAX];
    int turnaround[MAX];

    for (int i = 0; i < count; i++) {
        remaining[i] = p[i].burst;
        waiting[i] = 0;
        turnaround[i] = 0;
    }

    int time = 0;
    int completed = 0;

    printf("\n===== ROUND ROBIN SCHEDULING =====\n");
    printf("Execution Order: ");

    while (completed < count) {
        for (int i = 0; i < count; i++) {
            if (remaining[i] > 0) {
                printf("P%d ", p[i].pid);

                if (remaining[i] > quantum) {
                    time += quantum;
                    remaining[i] -= quantum;
                } else {
                    time += remaining[i];
                    remaining[i] = 0;
                    turnaround[i] = time;
                    waiting[i] = time - p[i].burst;
                    completed++;
                }
            }
        }
    }

    printf("\n\nPID\tBurst\tWaiting\tTurnaround\n");

    for (int i = 0; i < count; i++) {
        printf("P%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].burst,
               waiting[i], turnaround[i]);
    }
}

void processControl() {
    if (count == 0) {
        printf("Please add processes first!\n");
        return;
    }

    printf("\n===== PROCESS CONTROL =====\n");
    printf("1. View Processes\n");
    printf("2. Suspend Process\n");
    printf("3. Resume Process\n");
    printf("4. Terminate Process\n");

    int choice = getNumber("Enter choice: ");

    if (choice == 1) {
        printf("\nPID\tBurst\tState\n");

        for (int i = 0; i < count; i++) {
            printf("P%d\t%d\t%s\n",
                   p[i].pid, p[i].burst,
                   p[i].state == 1 ? "Ready" :
                   p[i].state == 2 ? "Suspended" : "Terminated");
        }
        return;
    }

    if (choice < 2 || choice > 4) {
        printf("Invalid choice!\n");
        return;
    }

    int id = getNumber("Enter Process ID: ");

    if (id < 1 || id > count) {
        printf("Process not found!\n");
        return;
    }

    int i = id - 1;

    if (choice == 2 && p[i].state == 1) {
        p[i].state = 2;
        printf("Process suspended successfully!\n");
    } else if (choice == 3 && p[i].state == 2) {
        p[i].state = 1;
        printf("Process resumed successfully!\n");
    } else if (choice == 4 && p[i].state != 3) {
        p[i].state = 3;
        printf("Process terminated successfully!\n");
    } else {
        printf("Operation not possible for current process state!\n");
    }
}

int main(void) {
    int choice;

    while (1) {
        printf("\n================================\n");
        printf("       MODULE 1\n");
        printf("    CPU SCHEDULING MANAGEMENT\n");
        printf("================================\n");
        printf("1. Add Processes\n");
        printf("2. Priority Scheduling\n");
        printf("3. Round Robin Scheduling\n");
        printf("4. Process Control\n");
        printf("5. Exit\n");

        choice = getNumber("Enter your choice: ");

        if (choice == 1)
            addProcesses();
        else if (choice == 2)
            priorityScheduling();
        else if (choice == 3)
            roundRobin();
        else if (choice == 4)
            processControl();
        else if (choice == 5) {
            printf("Exiting CPU Scheduling Manager...\n");
            exit(0);
        } else
            printf("Invalid choice!\n");
    }
}
