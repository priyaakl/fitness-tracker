#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "activity.h"
#include "storage.h"
#include "suggest.h"

#define DB_FILE "activities.csv"

void print_menu() {
    puts("\n=== Fitness Activity Tracker ===");
    puts("1. Add activity");
    puts("2. List activities");
    puts("3. Stats");
    puts("4. Suggest next activity");
    puts("5. Suggest workout plan");   // ✅ new feature
    puts("6. Save and exit");          // ✅ shifted down
    puts("0. Exit without saving");
    printf("Choose: ");
}

void stats(const ActivityList *list) {
    if (list->size == 0) {
        puts("No activities yet.");
        return;
    }
    int total_minutes = 0;
    // count per type
    typedef struct { char type[32]; int count; int minutes; } Bucket;
    Bucket *b = NULL; int n=0, cap=0;
    for (int i = 0; i < list->size; ++i) {
        const Activity *a = &list->arr[i];
        total_minutes += a->duration_minutes;
        int idx = -1;
        for (int j = 0; j < n; ++j)
            if (strcmp(b[j].type, a->type)==0) { idx = j; break; }
        if (idx==-1) {
            if (n>=cap) { cap = cap?cap*2:8; b = realloc(b, sizeof(Bucket)*cap); }
            strncpy(b[n].type, a->type, sizeof(b[n].type)-1);
            b[n].type[sizeof(b[n].type)-1]='\0';
            b[n].count = 1;
            b[n].minutes = a->duration_minutes;
            n++;
        } else {
            b[idx].count++;
            b[idx].minutes += a->duration_minutes;
        }
    }
    printf("Total activities: %d\n", list->size);
    printf("Total minutes: %d\n", total_minutes);
    puts("By type:");
    for (int i = 0; i < n; ++i) {
        printf("  %s: %d sessions, %d minutes\n", b[i].type, b[i].count, b[i].minutes);
    }
    free(b);
}

int main() {
    ActivityList list;
    init_activity_list(&list);
    if (load_activities_csv(DB_FILE, &list) != 0) {
        printf("Warning: could not load %s (will start empty)\n", DB_FILE);
    } else {
        printf("Loaded %d activities from %s\n", list.size, DB_FILE);
    }

    while (1) {
        print_menu();
        int choice;
        if (scanf("%d", &choice) != 1) {
            // flush
            int c;
            while ((c = getchar()) != '\n' && c!=EOF);
            continue;
        }
        int c;
        while ((c = getchar()) != '\n' && c!=EOF); // consume leftover

        if (choice == 1) {
            char name[128];
            char type[64];
            int duration;
            printf("Activity name: ");
            if (!fgets(name, sizeof(name), stdin)) continue;
            name[strcspn(name, "\n")] = '\0';
            printf("Duration (minutes): ");
            if (scanf("%d", &duration) != 1) {
                while ((c = getchar()) != '\n' && c!=EOF);
                continue;
            }
            while ((c = getchar()) != '\n' && c!=EOF);
            printf("Type (e.g. Cardio, Strength, Yoga): ");
            if (!fgets(type, sizeof(type), stdin)) continue;
            type[strcspn(type, "\n")] = '\0';
            Activity a = create_activity(name, duration, type);
            add_activity(&list, a);
            puts("Activity added.");
        }
        else if (choice == 2) {
            print_all_activities(&list);
        }
        else if (choice == 3) {
            stats(&list);
        }
        else if (choice == 4) {
            char *suggest = suggest_next_activity_type(&list);
            if (suggest) {
                printf("Suggested next activity type: %s\n", suggest);
                free(suggest);
            } else {
                puts("No suggestion available (no activities logged).");
            }
        }
        else if (choice == 5) {
            suggest_workout_plan(&list);   // ✅ new feature call
        }
        else if (choice == 6) {             // ✅ save and exit now at 6
            if (save_activities_csv(DB_FILE, &list) == 0) {
                printf("Saved %d activities to %s. Exiting.\n", list.size, DB_FILE);
            } else {
                printf("Failed to save to %s\n", DB_FILE);
            }
            break;
        }
        else if (choice == 0) {
            puts("Exiting without saving.");
            break;
        }
        else {
            puts("Invalid choice.");
        }
    }

    free_activity_list(&list);
    return 0;
}