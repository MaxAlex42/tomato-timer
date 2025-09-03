#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <argp.h>
#include <string.h>

/* 
 * Defining constants for classic pomodor times
 * 25 minutes = 15 000 seconds for the focus time
 * 5 minutes = 300 seconds for the small breaks
 * 30 minutes = 1800 seconds for the large breaks
 */
#define FOCUS_INTERVAL 15000
#define SMALL_BREAK_INTERVAL 300
#define LARGE_BREAK_INTERVAL 1800
#define FOCUS_STATE "FOCUS"
#define BREAK_STATE "BREAK"

void print_pomodoro_time(int, char*);
void handle_run_flags(char *argv[]);
void run_focus_time(int seconds);
void run_pause_time(int seconds);
void print_run_error();
void print_help();
void print_info();

int main(int argc, char *argv[]) {

    if (argc > 0) {
        handle_run_flags(argv);
        return 0;
    }

    int pomodoro_counter = 1;
    while(true) {
        run_focus_time(FOCUS_INTERVAL);
        if (pomodoro_counter == 4) {
            run_pause_time(LARGE_BREAK_INTERVAL);
            pomodoro_counter = 1;
        } else {
            run_pause_time(SMALL_BREAK_INTERVAL);
            pomodoro_counter++;
        }
    } 
}

void run_focus_time(int seconds) {
    int i = seconds;
    for (; i >= 0; i--) {
        print_pomodoro_time(i, FOCUS_STATE);
        sleep(1);
    }
}

void run_pause_time(int seconds) {
    int i = seconds;
    for (; i >= 0; i--) {
        print_pomodoro_time(i, BREAK_STATE);
        sleep(1);
    }
}

void print_pomodoro_time(int seconds_remaining, char *state) {
    int mins = seconds_remaining / 60;
    seconds_remaining = seconds_remaining % 60;
    system("clear");
    printf("______________________________\n");
    printf("Pomodoro timer\n");
    printf("State: %s\n", state);
    printf("Remaining time: %02d:%02d\n", mins, seconds_remaining);
    printf("______________________________\n");
}

void handle_run_flags(char *argv[]) {
    if (strcmp(argv[1], "-h") == 0) {
        print_help();
    } else if (strcmp(argv[1], "-i") == 0) {
        print_info();
    } else {
        print_run_error();
    }
}

void print_help() {
    printf("Usage:\n");
    printf("./[program]\n");
    printf("./[program] -h for printing the help menu\n");
    printf("./[program] -i to print the info menu\n");
}

void print_info() {
    printf("Tomato timer\n");
    printf("This is a small C utility implementing a Pomodoro timer\n");
    printf("Standard focus interval: 25 minutes\n");
    printf("Standard small break interval: 5 minutes\n");
    printf("Standard large break interval: 30 minutes\n");
}

void print_run_error() {
    printf("Incorrect program call\n");
    printf("Use \n./[pogram] -h\n");
    printf("to print the help menu\n");
}