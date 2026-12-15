#ifndef STORAGE_H
#define STORAGE_H
#include <stdio.h>
#include "course.h"
#define DEFAULT_DATA_FILE "courses.db"

void readLine(char *buffer, int size);

// Prompts the user for an integer within [min, max] and rejects non-numeric or out-of-range inputs until a valid integer is entered.
int getIntInRange(const char *prompt, int min, int max);

// Prompts the user for a non-empty string and stores it in buffer.
void getNonEmptyString(const char *prompt, char *buffer, int size);

// Helper functions to convert enum values to readable strings.
const char *semesterToString(Semester sem);
const char *courseTypeToString(CourseType type);

// Saves an array of `count` courses to `filename`.
int saveCoursesToFile(const char *filename, const Course *courses, int count);

// Loads courses from `filename` into a dynamically allocated array. Sets `*outCourses`, `*outCount`, and `*outCapacity`.
int loadCoursesFromFile(const char *filename, Course **outCourses, int *outCount, int *outCapacity);

#endif