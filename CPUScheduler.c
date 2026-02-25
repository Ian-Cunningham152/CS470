#include <stdio.h>

#define MAX 100

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int waiting_time;
    int turnaround_time;
    int completed;
} Process;

void printResults(Process p[], int n, float total_waiting, float total_turnaround) {
    printf("\n\nPID\tAT\tBT\tWT\tTAT\n");
    for(int i=0;i<n;i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
            p[i].pid,
            p[i].arrival_time,
            p[i].burst_time,
            p[i].waiting_time,
            p[i].turnaround_time);
    }

    printf("\nAverage Waiting Time: %.2f", total_waiting / n);
    printf("\nAverage Turnaround Time: %.2f\n", total_turnaround / n);
}

void calculateSJF(Process p[], int n) {
    int time = 0, completed = 0;
    float total_waiting = 0, total_turnaround = 0;

    printf("\nExecution Order:\n");

    while(completed !=n) {
        int min_index = -1;
        int min_time = 999999;

        for(int i=0;i<n;i++) {
            if (p[i].arrival_time <=time &&
                p[i].remaining_time > 0 &&
                p[i].remaining_time < min_time) {
                    min_time = p[i].remaining_time;
                    min_index = i;
                }
        }

        if(min_index != -1) {
            printf("P%d ", p[min_index].pid);
            p[min_index].remaining_time--;
            time++;

            if(p[min_index].remaining_time == 0) {
                completed++;
                p[min_index].turnaround_time = time - p[min_index].arrival_time;
                p[min_index].waiting_time = p[min_index].turnaround_time - p[min_index].burst_time;
                total_waiting += p[min_index].waiting_time;
                total_turnaround += p[min_index].turnaround_time;
            }
        } else {
            time++;
        }
    }
    printResults(p, n, total_waiting, total_turnaround);
}

void calculateRR(Process p[], int n, int quantum) {
    int time = 0, completed = 0;
    float total_waiting = 0, total_turnaround = 0;

    printf("\nExecution Order:\n");

    while(completed < n) {
        int done = 1;

        for(int i=0;i<n;i++) {
            if (p[i].remaining_time > 0 &&
                p[i].arrival_time <= time) {
                    done = 0;
                    printf("P%d ", p[i].pid);

                    if(p[i].remaining_time > quantum) {
                        time += quantum;
                        p[i].remaining_time -= quantum;
                    } else {
                        time += p[i].remaining_time;
                        p[i].remaining_time =0;
                        completed++;

                        p[i].turnaround_time = time - p[i].arrival_time;
                        p[i].turnaround_time = p[i].turnaround_time - p[i].burst_time;

                        total_waiting += p[i].waiting_time;
                        total_turnaround += p[i].turnaround_time;
                    }
                }
        }
        if(done) {
            time++;
        }
    }
    printResults(p, n, total_waiting, total_turnaround);
}

int main() {
    int n, quantum;
    Process p[MAX];
    printf("CPU Scheduling Simulator\n");
    printf("First up: Shortest Job First\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for(int i=0;i<n;i++) {
        p[i].pid = i +1;
        printf("\nProcess %d\n", i+1);
        printf("Arrival time: ");
        scanf("%d", &p[i].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &p[i].burst_time);
        p[i].remaining_time = p[i].burst_time;
        p[i].waiting_time =0;
        p[i].turnaround_time = 0;
        p[i].completed = 0;
    }
    calculateSJF(p, n);

    printf("\n\n Second up: Round Robin\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for(int i=0;i<n;i++) {
        p[i].pid = i +1;
        printf("\nProcess %d\n", i+1);
        printf("Arrival time: ");
        scanf("%d", &p[i].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &p[i].burst_time);
        p[i].remaining_time = p[i].burst_time;
        p[i].waiting_time =0;
        p[i].turnaround_time = 0;
        p[i].completed = 0;
    }
    printf("\nEnter time Quantum: ");
    scanf("%d", &quantum);
    calculateRR(p, n, quantum);
    return 0;

}