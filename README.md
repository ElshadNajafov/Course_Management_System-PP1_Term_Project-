# Course Management System
Course Management developed in C for PP1 term project.

# Features
- **CRUD Operations:** Create, search, edit, delete course records.
- **Advanced Search & Filtering:** Individual search by any attribute or combined multiple filters.
- **Multi-Property Sorting:** Sort stored courses by any attribute.
- **Persistent Storage:** Automatically load and save course records using File I/O.
- **Command-Line Interface & Arguments:** Interactive menu.
- **Input Validation:** Protect against invalid data types, values, and duplicate course codes.

# Project Structure
- `course.h` / `course.c` — Data structures, enumerations, CRUD operations, search/filter logic, and sorting.
- `storage.h` / `storage.c` — File I/O persistence and safe user-input validation utilities.
- `main.c` — Entry point, command-line argument parsing, and interactive menu controller.

# Compilation & Usage
