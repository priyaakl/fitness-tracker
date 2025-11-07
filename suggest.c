#include "suggest.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>

typedef struct {
    char type[32];
    int count;
    time_t last_ts;
} TypeStat;

static int find_type(TypeStat *stats, int n, const char *type) {
    for (int i = 0; i < n; ++i)
        if (strcmp(stats[i].type, type) == 0)
            return i;
    return -1;
}

char *suggest_next_activity_type(const ActivityList *list) {
    if (list->size == 0)
        return NULL;

    // Analyze frequency of each activity type
    TypeStat *stats = NULL;
    int n = 0, cap = 0;

    for (int i = 0; i < list->size; ++i) {
        const Activity *a = &list->arr[i];
        int idx = find_type(stats, n, a->type);
        if (idx == -1) {
            if (n >= cap) {
                cap = cap ? cap * 2 : 8;
                stats = realloc(stats, sizeof(TypeStat) * cap);
            }
            strncpy(stats[n].type, a->type, sizeof(stats[n].type) - 1);
            stats[n].type[sizeof(stats[n].type) - 1] = '\0';
            stats[n].count = 1;
            stats[n].last_ts = a->timestamp;
            n++;
        } else {
            stats[idx].count++;
            if (a->timestamp > stats[idx].last_ts)
                stats[idx].last_ts = a->timestamp;
        }
    }

    // Find the most recent and most frequent types
    int mostRecent = 0, mostFreq = 0;
    for (int i = 1; i < n; ++i) {
        if (stats[i].last_ts > stats[mostRecent].last_ts)
            mostRecent = i;
        if (stats[i].count > stats[mostFreq].count)
            mostFreq = i;
    }

    // --- Trend-based logic ---
    const char *recent = stats[mostRecent].type;
    const char *freq = stats[mostFreq].type;

    char *suggestion = malloc(128);
    if (!suggestion) return NULL;

    // If user repeats same workout type too much
    if (strcmp(recent, freq) == 0 && stats[mostFreq].count > 2) {
        snprintf(suggestion, 128,
                 "You’ve been doing a lot of %s. Try switching it up with Strength or Yoga today!",
                 freq);
    }
    // If user alternates types
    else if (n > 2) {
        snprintf(suggestion, 128,
                 "Nice balance! Continue your trend: mix %s with %s for better results.",
                 freq, recent);
    }
    // If user has mostly 1–2 types
    else {
        snprintf(suggestion, 128,
                 "Keep it up! Next session could focus on %s or add some light Cardio.",
                 recent);
    }

    free(stats);
    return suggestion;
}
void suggest_workout_plan(const ActivityList *list) {
    if (list->size == 0) {
        puts("\n💡 No history yet. Here’s a simple full-body starter plan:");
        puts("  • 10 min brisk walk or jog");
        puts("  • 15 squats");
        puts("  • 10 push-ups");
        puts("  • 20 crunches");
        puts("  • 5 min stretching");
        return;
    }

    // Count activity types
    typedef struct { char type[32]; int count; } Bucket;
    Bucket *b = NULL; int n = 0, cap = 0;

    for (int i = 0; i < list->size; ++i) {
        const Activity *a = &list->arr[i];
        int idx = -1;
        for (int j = 0; j < n; ++j)
            if (strcmp(b[j].type, a->type) == 0) { idx = j; break; }

        if (idx == -1) {
            if (n >= cap) { cap = cap ? cap * 2 : 8; b = realloc(b, sizeof(Bucket) * cap); }
            strncpy(b[n].type, a->type, sizeof(b[n].type) - 1);
            b[n].type[sizeof(b[n].type) - 1] = '\0';
            b[n].count = 1;
            n++;
        } else {
            b[idx].count++;
        }
    }

    // Find most frequent type
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (b[i].count > b[best].count)
            best = i;

    const char *fav = b[best].type;
    printf("\n📊 Based on your trends, you focus most on: %s\n", fav);

    if (strcasecmp(fav, "Cardio") == 0) {
        puts("🏃 Cardio Routine Suggestion:");
        puts("  • 15 min jog or cycling");
        puts("  • 10 min jump rope");
        puts("  • 5 min cooldown walk");
    } else if (strcasecmp(fav, "Strength") == 0) {
        puts("💪 Strength Routine Suggestion:");
        puts("  • 3×10 push-ups");
        puts("  • 3×15 squats");
        puts("  • 3×12 dumbbell rows");
        puts("  • 5 min stretch");
    } else if (strcasecmp(fav, "Yoga") == 0) {
        puts("🧘 Yoga Routine Suggestion:");
        puts("  • 5 Sun Salutations");
        puts("  • Warrior pose – 30 sec each side");
        puts("  • Tree pose – 30 sec each side");
        puts("  • 10 min meditation");
    } else {
        puts("⚡ Balanced Routine Suggestion:");
        puts("  • 10 min jog");
        puts("  • 10 squats");
        puts("  • 10 push-ups");
        puts("  • 5 min stretching");
    }

    free(b);
}