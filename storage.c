#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int save_activities_csv(const char *filename, const ActivityList *list) {
    FILE *f = fopen(filename, "w");
    if (!f) return -1;
    // header
    fprintf(f, "id,name,duration,type,timestamp\n");
    for (int i = 0; i < list->size; ++i) {
        const Activity *a = &list->arr[i];
        // simple CSV escaping: replace double quotes
        char name[256], type[128];
        // naive safe copy (assuming input shorter)
        snprintf(name, sizeof(name), "%s", a->name);
        snprintf(type, sizeof(type), "%s", a->type);
        fprintf(f, "%d,\"%s\",%d,\"%s\",%ld\n", a->id, name, a->duration_minutes, type, (long)a->timestamp);
    }
    fclose(f);
    return 0;
}

static char *trim_quotes(char *s) {
    size_t n = strlen(s);
    if (n >= 2 && s[0] == '"' && s[n-1] == '"') {
        s[n-1] = '\0';
        return s + 1;
    }
    return s;
}

int load_activities_csv(const char *filename, ActivityList *list) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        if (errno == ENOENT) return 0; // no file yet is ok
        return -1;
    }
    char line[1024];
    // skip header
    if (!fgets(line, sizeof(line), f)) {
        fclose(f);
        return 0;
    }
    while (fgets(line, sizeof(line), f)) {
        // parse: id,"name",duration,"type",timestamp
        // we'll use strtok; handle quoted fields roughly
        char *p = line;
        char *token;

        // id
        token = strsep(&p, ",");
        if (!token) continue;
        int id = atoi(token);

        // name (may be quoted)
        token = strsep(&p, ",");
        if (!token) continue;
        char *name = trim_quotes(token);

        // duration
        token = strsep(&p, ",");
        if (!token) continue;
        int duration = atoi(token);

        // type
        token = strsep(&p, ",");
        if (!token) continue;
        char *type = trim_quotes(token);

        // timestamp (rest)
        token = strsep(&p, "\n");
        if (!token) continue;
        long ts = atol(token);

        Activity a = create_activity(name, duration, type);
        a.timestamp = (time_t)ts;
        a.id = id;

        // ensure next_id stays above loaded ids
        if (id >= list->next_id) list->next_id = id + 1;

        add_activity(list, a);
    }
    fclose(f);
    return 0;
}