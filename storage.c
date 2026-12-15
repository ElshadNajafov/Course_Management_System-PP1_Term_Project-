#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void readLine(char *buffer, int size) {
    if (buffer == NULL || size <= 0) {
        return;
    }

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    char *newline = strchr(buffer, '\n');
    if (newline != NULL) {
        *newline = '\0';
    } else {
        clearInputBuffer();
    }
}

int getIntInRange(const char *prompt, int min, int max) {
    char line[128];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));

        if (line[0] == '\0') {
            printf("Invalid input. Please enter a number from %d to %d.\n", min, max);
            continue;
        }

        if (sscanf(line, " %d %c", &value, &extra) != 1) {
            printf("Invalid input. Please enter a whole number from %d to %d.\n", min, max);
            continue;
        }

        if (value < min || value > max) {
            printf("Out of range. Please enter a number from %d to %d.\n", min, max);
            continue;
        }

        return value;
    }
}

void getNonEmptyString(const char *prompt, char *buffer, int size) {
    while (1) {
        printf("%s", prompt);
        readLine(buffer, size);

        if (buffer[0] != '\0') {
            return;
        }

        printf("Input cannot be empty. Please try again.\n");
    }
}

const char *semesterToString(Semester sem) {
    switch (sem) {
        case SEMESTER_FALL:   return "Fall";
        case SEMESTER_SPRING: return "Spring";
        case SEMESTER_SUMMER: return "Summer";
        default:              return "Unknown";
    }
}

const char *courseTypeToString(CourseType type) {
    switch (type) {
        case TYPE_CORE:     return "Core";
        case TYPE_ELECTIVE: return "Elective";
        case TYPE_LAB:      return "Lab";
        default:            return "Unknown";
    }
}

int saveCoursesToFile(const char *filename, const Course *courses, int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for saving");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        const Course *c = &courses[i];
        fprintf(file, "%s|%s|%d|%d|%s|%s|%s|%d|%d\n",
                c->courseCode,
                c->title,
                c->credits,
                c->enrolledStudents,
                c->instructor.firstName,
                c->instructor.lastName,
                c->instructor.email,
                (int)c->semester,
                (int)c->type);
    }

    fclose(file);
    return 1;
}

int loadCoursesFromFile(const char *filename, Course **outCourses, int *outCount, int *outCapacity) {
    int initialCap = 8;
    Course *arr = (Course *)malloc((size_t)initialCap * sizeof(Course));
    if (arr == NULL) {
        printf("Memory allocation failed while loading courses.\n");
        return 0;
    }

    int count = 0;
    int capacity = initialCap;

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        *outCourses = arr;
        *outCount = 0;
        *outCapacity = capacity;
        return 1;
    }

    char line[512];
    while (fgets(line, sizeof(line), file) != NULL) {
        char *nl = strchr(line, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        if (line[0] == '\0') {
            continue;
        }

        if (count == capacity) {
            int newCap = capacity * 2;
            Course *resized = (Course *)realloc(arr, (size_t)newCap * sizeof(Course));
            if (resized == NULL) {
                printf("Memory reallocation failed while loading courses.\n");
                free(arr);
                fclose(file);
                return 0;
            }
            arr = resized;
            capacity = newCap;
        }

        Course temp;
        int semInt = 0;
        int typeInt = 0;

        int parsed = sscanf(line,
                            "%15[^|]|%99[^|]|%d|%d|%49[^|]|%49[^|]|%99[^|]|%d|%d",
                            temp.courseCode,
                            temp.title,
                            &temp.credits,
                            &temp.enrolledStudents,
                            temp.instructor.firstName,
                            temp.instructor.lastName,
                            temp.instructor.email,
                            &semInt,
                            &typeInt);

        if (parsed == 9) {
            temp.semester = (Semester)semInt;
            temp.type = (CourseType)typeInt;
            arr[count] = temp;
            count++;
        }
    }

    fclose(file);
    *outCourses = arr;
    *outCount = count;
    *outCapacity = capacity;
    return 1;
}