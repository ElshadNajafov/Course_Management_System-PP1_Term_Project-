#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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

static int containsCaseInsensitive(const char *haystack, const char *needle) {
    if (haystack == NULL || needle == NULL || needle[0] == '\0') {
        return 0;
    }

    size_t hayLen = strlen(haystack);
    size_t needleLen = strlen(needle);

    if (needleLen > hayLen) {
        return 0;
    }

    for (size_t i = 0; i <= hayLen - needleLen; i++) {
        size_t j = 0;
        while (j < needleLen) {
            char a = (char)tolower((unsigned char)haystack[i + j]);
            char b = (char)tolower((unsigned char)needle[j]);
            if (a != b) {
                break;
            }
            j++;
        }
        if (j == needleLen) {
            return 1;
        }
    }

    return 0;
}

void searchCoursesSingleAttribute(const Course *courses, int count) {
    if (courses == NULL || count == 0) {
        printf("No courses available to search.\n");
        return;
    }

    printf("\n=== Search Courses by Single Attribute ===\n");
    printf("  1. Course Code\n");
    printf("  2. Course Title\n");
    printf("  3. Credits\n");
    printf("  4. Enrolled Students\n");
    printf("  5. Instructor First Name\n");
    printf("  6. Instructor Last Name\n");
    printf("  7. Instructor Email\n");
    printf("  8. Semester\n");
    printf("  9. Course Type\n");
    printf("  0. Cancel\n");

    int choice = getIntInRange("Select field to search (0-9): ", 0, 9);
    if (choice == 0) {
        printf("Search cancelled.\n");
        return;
    }

    char textQuery[TITLE_LEN];
    int intQuery = 0;
    int matches = 0;

    // Collect the search value for the chosen field
    if (choice == 1) {
        getNonEmptyString("Enter course code to search: ", textQuery, CODE_LEN);
    } else if (choice == 2) {
        getNonEmptyString("Enter title keyword to search: ", textQuery, TITLE_LEN);
    } else if (choice == 3) {
        intQuery = getIntInRange("Enter credits to search (1-10): ", 1, 10);
    } else if (choice == 4) {
        intQuery = getIntInRange("Enter enrolled students count to search (0-1000): ", 0, 1000);
    } else if (choice == 5) {
        getNonEmptyString("Enter instructor first name to search: ", textQuery, NAME_LEN);
    } else if (choice == 6) {
        getNonEmptyString("Enter instructor last name to search: ", textQuery, NAME_LEN);
    } else if (choice == 7) {
        getNonEmptyString("Enter instructor email to search: ", textQuery, EMAIL_LEN);
    } else if (choice == 8) {
        printf("Select Semester:\n  1. Fall\n  2. Spring\n  3. Summer\n");
        intQuery = getIntInRange("Semester choice (1-3): ", 1, 3);
    } else if (choice == 9) {
        printf("Select Course Type:\n  1. Core\n  2. Elective\n  3. Lab\n");
        intQuery = getIntInRange("Type choice (1-3): ", 1, 3);
    }

    printf("\n--- Search Results ---\n");
    for (int i = 0; i < count; i++) {
        const Course *c = &courses[i];
        int isMatch = 0;

        switch (choice) {
            case 1:
                isMatch = containsCaseInsensitive(c->courseCode, textQuery);
                break;
            case 2:
                isMatch = containsCaseInsensitive(c->title, textQuery);
                break;
            case 3:
                isMatch = (c->credits == intQuery);
                break;
            case 4:
                isMatch = (c->enrolledStudents == intQuery);
                break;
            case 5:
                isMatch = containsCaseInsensitive(c->instructor.firstName, textQuery);
                break;
            case 6:
                isMatch = containsCaseInsensitive(c->instructor.lastName, textQuery);
                break;
            case 7:
                isMatch = containsCaseInsensitive(c->instructor.email, textQuery);
                break;
            case 8:
                isMatch = ((int)c->semester == intQuery);
                break;
            case 9:
                isMatch = ((int)c->type == intQuery);
                break;
            default:
                break;
        }

        if (isMatch) {
            printCourse(c);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No matching courses found.\n");
    } else {
        printf("Total matching courses found: %d\n", matches);
    }
}

// Holds active filter criteria. 1 means that filter is enabled
typedef struct {
    int useCode;
    char code[CODE_LEN];

    int useTitle;
    char title[TITLE_LEN];

    int useMinCredits;
    int minCredits;

    int useMinEnrolled;
    int minEnrolled;

    int useFirstName;
    char firstName[NAME_LEN];

    int useLastName;
    char lastName[NAME_LEN];

    int useEmail;
    char email[EMAIL_LEN];

    int useSemester;
    Semester semester;

    int useType;
    CourseType type;
} CourseFilter;

// Resets all filter criteria to inactive
static void resetFilter(CourseFilter *filter) {
    filter->useCode = 0;
    filter->code[0] = '\0';

    filter->useTitle = 0;
    filter->title[0] = '\0';

    filter->useMinCredits = 0;
    filter->minCredits = 0;

    filter->useMinEnrolled = 0;
    filter->minEnrolled = 0;

    filter->useFirstName = 0;
    filter->firstName[0] = '\0';

    filter->useLastName = 0;
    filter->lastName[0] = '\0';

    filter->useEmail = 0;
    filter->email[0] = '\0';

    filter->useSemester = 0;
    filter->semester = SEMESTER_FALL;

    filter->useType = 0;
    filter->type = TYPE_CORE;
}

// Returns 1 if `c` satisfies every active filter in `filter`, or 0 otherwise
static int courseMatchesFilter(const Course *c, const CourseFilter *filter) {
    if (filter->useCode && !containsCaseInsensitive(c->courseCode, filter->code)) {
        return 0;
    }
    if (filter->useTitle && !containsCaseInsensitive(c->title, filter->title)) {
        return 0;
    }
    if (filter->useMinCredits && c->credits < filter->minCredits) {
        return 0;
    }
    if (filter->useMinEnrolled && c->enrolledStudents < filter->minEnrolled) {
        return 0;
    }
    if (filter->useFirstName && !containsCaseInsensitive(c->instructor.firstName, filter->firstName)) {
        return 0;
    }
    if (filter->useLastName && !containsCaseInsensitive(c->instructor.lastName, filter->lastName)) {
        return 0;
    }
    if (filter->useEmail && !containsCaseInsensitive(c->instructor.email, filter->email)) {
        return 0;
    }
    if (filter->useSemester && c->semester != filter->semester) {
        return 0;
    }
    if (filter->useType && c->type != filter->type) {
        return 0;
    }
    return 1;
}

// Counts the number of filter criteria that are currently enabled
static int countActiveFilters(const CourseFilter *filter) {
    int active = 0;
    if (filter->useCode) active++;
    if (filter->useTitle) active++;
    if (filter->useMinCredits) active++;
    if (filter->useMinEnrolled) active++;
    if (filter->useFirstName) active++;
    if (filter->useLastName) active++;
    if (filter->useEmail) active++;
    if (filter->useSemester) active++;
    if (filter->useType) active++;
    return active;
}

void filterCoursesMultiAttribute(const Course *courses, int count) {
    if (courses == NULL || count == 0) {
        printf("No courses available to filter.\n");
        return;
    }

    CourseFilter filter;
    resetFilter(&filter);

    while (1) {
        printf("\n=== Multi-Attribute Filter Builder (Active filters: %d) ===\n",
               countActiveFilters(&filter));
        printf("  1. %s Course Code\n", filter.useCode ? "[ON] " : "[OFF]");
        printf("  2. %s Course Title\n", filter.useTitle ? "[ON] " : "[OFF]");
        printf("  3. %s Minimum Credits\n", filter.useMinCredits ? "[ON] " : "[OFF]");
        printf("  4. %s Minimum Enrolled Students\n", filter.useMinEnrolled ? "[ON] " : "[OFF]");
        printf("  5. %s Instructor First Name\n", filter.useFirstName ? "[ON] " : "[OFF]");
        printf("  6. %s Instructor Last Name\n", filter.useLastName ? "[ON] " : "[OFF]");
        printf("  7. %s Instructor Email\n", filter.useEmail ? "[ON] " : "[OFF]");
        printf("  8. %s Semester\n", filter.useSemester ? "[ON] " : "[OFF]");
        printf("  9. %s Course Type\n", filter.useType ? "[ON] " : "[OFF]");
        printf(" 10. Reset All Filters\n");
        printf(" 11. Run Filter Now\n");
        printf("  0. Cancel\n");

        int choice = getIntInRange("Select option (0-11): ", 0, 11);

        if (choice == 0) {
            printf("Filter cancelled.\n");
            return;
        } else if (choice == 1) {
            getNonEmptyString("Filter course code containing: ", filter.code, CODE_LEN);
            filter.useCode = 1;
        } else if (choice == 2) {
            getNonEmptyString("Filter title containing: ", filter.title, TITLE_LEN);
            filter.useTitle = 1;
        } else if (choice == 3) {
            filter.minCredits = getIntInRange("Minimum credits (1-10): ", 1, 10);
            filter.useMinCredits = 1;
        } else if (choice == 4) {
            filter.minEnrolled = getIntInRange("Minimum enrolled students (0-1000): ", 0, 1000);
            filter.useMinEnrolled = 1;
        } else if (choice == 5) {
            getNonEmptyString("Filter instructor first name containing: ", filter.firstName, NAME_LEN);
            filter.useFirstName = 1;
        } else if (choice == 6) {
            getNonEmptyString("Filter instructor last name containing: ", filter.lastName, NAME_LEN);
            filter.useLastName = 1;
        } else if (choice == 7) {
            getNonEmptyString("Filter instructor email containing: ", filter.email, EMAIL_LEN);
            filter.useEmail = 1;
        } else if (choice == 8) {
            printf("Select Semester:\n  1. Fall\n  2. Spring\n  3. Summer\n");
            filter.semester = (Semester)getIntInRange("Choice (1-3): ", 1, 3);
            filter.useSemester = 1;
        } else if (choice == 9) {
            printf("Select Course Type:\n  1. Core\n  2. Elective\n  3. Lab\n");
            filter.type = (CourseType)getIntInRange("Choice (1-3): ", 1, 3);
            filter.useType = 1;
        } else if (choice == 10) {
            resetFilter(&filter);
            printf("All filters cleared.\n");
        } else if (choice == 11) {
            int matches = 0;
            printf("\n--- Filtered Results ---\n");
            for (int i = 0; i < count; i++) {
                if (courseMatchesFilter(&courses[i], &filter)) {
                    printCourse(&courses[i]);
                    matches++;
                }
            }
            if (matches == 0) {
                printf("No courses matched your filter criteria.\n");
            } else {
                printf("Total matching courses: %d\n", matches);
            }
            return;
        }
    }
}