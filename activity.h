#ifndef ACTIVITY_H
#define ACTIVITY_H

#include <time.h>

#define MAX_NAME_LEN 64
#define MAX_TYPE_LEN 32

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int duration_minutes;
    char type[MAX_TYPE_LEN];
    time_t timestamp; // epoch seconds
} Activity;

typedef struct {
    Activity *arr;
    int size;
    int capacity;
    int next_id;
} ActivityList;

void init_activity_list(ActivityList *list);
void free_activity_list(ActivityList *list);
Activity create_activity(const char *name, int duration, const char *type);
void add_activity(ActivityList *list, Activity a);
Activity *get_activity_by_id(ActivityList *list, int id);
void print_activity(const Activity *a);
void print_all_activities(const ActivityList *list);

#endif