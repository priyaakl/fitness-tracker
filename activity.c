#include "activity.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_activity_list(ActivityList *list) {
    list->size = 0;
    list->capacity = 8;
    list->arr = malloc(sizeof(Activity) * list->capacity);
    list->next_id = 1;
}

void free_activity_list(ActivityList *list) {
    free(list->arr);
    list->arr = NULL;
    list->size = 0;
    list->capacity = 0;
}

Activity create_activity(const char *name, int duration, const char *type) {
    Activity a;
    a.id = -1; // will be set when adding
    strncpy(a.name, name, MAX_NAME_LEN-1);
    a.name[MAX_NAME_LEN-1] = '\0';
    a.duration_minutes = duration;
    strncpy(a.type, type, MAX_TYPE_LEN-1);
    a.type[MAX_TYPE_LEN-1] = '\0';
    a.timestamp = time(NULL);
    return a;
}

void add_activity(ActivityList *list, Activity a) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->arr = realloc(list->arr, sizeof(Activity) * list->capacity);
    }
    a.id = list->next_id++;
    list->arr[list->size++] = a;
}

Activity *get_activity_by_id(ActivityList *list, int id) {
    for (int i = 0; i < list->size; ++i) {
        if (list->arr[i].id == id) return &list->arr[i];
    }
    return NULL;
}

void print_activity(const Activity *a) {
    char buf[64];
    struct tm *tm = localtime(&a->timestamp);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    printf("ID: %d | %s | %d min | Type: %s | %s\n", a->id, a->name, a->duration_minutes, a->type, buf);
}

void print_all_activities(const ActivityList *list) {
    if (list->size == 0) {
        puts("No activities logged yet.");
        return;
    }
    for (int i = 0; i < list->size; ++i) {
        print_activity(&list->arr[i]);
    }
}