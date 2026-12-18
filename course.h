#ifndef COURSE_H
#define COURSE_H
#define CODE_LEN 16
#define TITLE_LEN 100
#define NAME_LEN 50
#define EMAIL_LEN 100

// Representing the academic semester a course is offered
typedef enum {
    SEMESTER_FALL = 1,
    SEMESTER_SPRING = 2,
    SEMESTER_SUMMER = 3
} Semester;

// Representing the category of a course
typedef enum {
    TYPE_CORE = 1,
    TYPE_ELECTIVE = 2,
    TYPE_LAB = 3
} CourseType;

typedef struct {
    char firstName[NAME_LEN];
    char lastName[NAME_LEN];
    char email[EMAIL_LEN];
} Instructor;

typedef struct {
    char courseCode[CODE_LEN];
    char title[TITLE_LEN];
    int credits;
    int enrolledStudents;
    Instructor instructor;
    Semester semester;
    CourseType type;
} Course;

// Checks if a course with course code already exists
int findCourseIndexByCode(const Course *courses, int count, const char *code);

// Ensures the dynamic array has room for at least one more course. Doubles capacity via realloc if needed
int ensureCourseCapacity(Course **courses, int *capacity, int count);

int createCourse(Course **courses, int *count, int *capacity);

// Gives the number of courses currently stored
void showCourseCount(int count);

// Prints a single course's details
void printCourse(const Course *c);

// Prints all stored courses
void displayAllCourses(const Course *courses, int count);

// Interactive search menu with all course attributes
void searchCoursesSingleAttribute(const Course *courses, int count);

// Interactive filter menu supporting course attributes and instructor attributes
void filterCoursesMultiAttribute(const Course *courses, int count);

#endif