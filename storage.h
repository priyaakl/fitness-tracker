#ifndef STORAGE_H
#define STORAGE_H

#include "activity.h"

int save_activities_csv(const char *filename, const ActivityList *list);
int load_activities_csv(const char *filename, ActivityList *list);

#endif