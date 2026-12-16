#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "course.h"
#include "storage.h"

int findCourseIndexByCode(const Course *courses, int count, const char *code) {
    if (courses == NULL || code == NULL) {
        return -1;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(courses[i].courseCode, code) == 0) {
            return i;
        }
    }

    return -1;
}

int ensureCourseCapacity(Course **courses, int *capacity, int count) {
    if (courses == NULL || *courses == NULL || capacity == NULL) {
        return 0;
    }

    if (count < *capacity) {
        return 1;
    }

    int newCapacity = (*capacity > 0) ? (*capacity * 2) : 8;
    Course *resized = (Course *)realloc(*courses, (size_t)newCapacity * sizeof(Course));
    if (resized == NULL) {
        printf("Error: Could not allocate more memory for courses.\n");
        return 0;
    }

    *courses = resized;
    *capacity = newCapacity;
    return 1;
}

int createCourse(Course **courses, int *count, int *capacity) {
    if (courses == NULL || count == NULL || capacity == NULL) {
        return 0;
    }

    if (!ensureCourseCapacity(courses, capacity, *count)) {
        return 0;
    }

    Course newCourse;

    while (1) {
        getNonEmptyString("Enter Course Code (e.g., CS101): ", newCourse.courseCode, CODE_LEN);
        if (findCourseIndexByCode(*courses, *count, newCourse.courseCode) != -1) {
            printf("A course with code '%s' already exists. Enter a unique code.\n", newCourse.courseCode);
        } else {
            break;
        }
    }

    // Course title
    getNonEmptyString("Enter Course Title: ", newCourse.title, TITLE_LEN);

    newCourse.credits = getIntInRange("Enter Credit Hours (1-10): ", 1, 10);

    // Enrolled students
    newCourse.enrolledStudents = getIntInRange("Enter Enrolled Students (0-1000): ", 0, 1000);

    // Instructor
    getNonEmptyString("Enter Instructor First Name: ", newCourse.instructor.firstName, NAME_LEN);
    getNonEmptyString("Enter Instructor Last Name: ", newCourse.instructor.lastName, NAME_LEN);
    getNonEmptyString("Enter Instructor Email: ", newCourse.instructor.email, EMAIL_LEN);

    printf("Select Semester:\n  1. Fall\n  2. Spring\n  3. Summer\n");
    newCourse.semester = (Semester)getIntInRange("Choice (1-3): ", 1, 3);

    printf("Select Course Type:\n  1. Core\n  2. Elective\n  3. Lab\n");
    newCourse.type = (CourseType)getIntInRange("Choice (1-3): ", 1, 3);

    // Store in dynamic array
    (*courses)[*count] = newCourse;
    (*count)++;

    printf("Course '%s' added successfully.\n", newCourse.courseCode);
    return 1;
}

void showCourseCount(int count) {
    printf("Total courses stored: %d\n", count);
}

void printCourse(const Course *c) {
    if (c == NULL) {
        return;
    }

    printf("--------------------------------------------------\n");
    printf("Code:       %s\n", c->courseCode);
    printf("Title:      %s\n", c->title);
    printf("Credits:    %d\n", c->credits);
    printf("Enrolled:   %d\n", c->enrolledStudents);
    printf("Instructor: %s %s (%s)\n",
           c->instructor.firstName,
           c->instructor.lastName,
           c->instructor.email);
    printf("Semester:   %s\n", semesterToString(c->semester));
    printf("Type:       %s\n", courseTypeToString(c->type));
}

void displayAllCourses(const Course *courses, int count) {
    if (courses == NULL || count == 0) {
        printf("No courses currently stored.\n");
        return;
    }

    printf("\n=== All Stored Courses (%d) ===\n", count);
    for (int i = 0; i < count; i++) {
        printCourse(&courses[i]);
    }
    printf("--------------------------------------------------\n");
}