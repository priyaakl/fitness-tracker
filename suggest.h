#ifndef SUGGEST_H
#define SUGGEST_H

#include "activity.h"

// returns suggested type string (caller must free) or NULL if none
char *suggest_next_activity_type(const ActivityList *list);
void suggest_workout_plan(const ActivityList *list);
#endif