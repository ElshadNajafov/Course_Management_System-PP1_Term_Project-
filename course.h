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

#endif