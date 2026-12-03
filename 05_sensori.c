#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CODE_LENGTH 30
#define MAX_READINGS 10

typedef struct Sensor { 
    char code[CODE_LENGTH]; 
    float readings[MAX_READINGS]; 
    int count; 
    struct Sensor *next; 
} Sensor;

typedef struct { 
    Sensor *head; 
} MonitoringSystem;

int add_sensor(MonitoringSystem *system, const char *code) {
    /* TODO */
    return 0;
}
int add_reading(MonitoringSystem *system, const char *code, float value) {
    /* TODO */
    return 0;
}
Sensor *highest_average(const MonitoringSystem *system) {
    /* TODO */
    return NULL;
}
void destroy_system(MonitoringSystem *system) {
    /* TODO */
}
int main(void) {
    MonitoringSystem system;
    Sensor *best;
    system.head = NULL;
    if (!add_sensor(&system,"A") || !add_sensor(&system,"B") || !add_sensor(&system,"C")) { destroy_system(&system); return 1; }
    add_reading(&system,"A",-5.0f); add_reading(&system,"A",-3.0f);
    add_reading(&system,"B",-2.0f); add_reading(&system,"B",-4.0f);
    best = highest_average(&system);
    if (best != NULL) printf("Sensore con media maggiore: %s\n",best->code);
    destroy_system(&system);
    printf("Lista vuota: %d\n",system.head == NULL);
    return 0;
}
