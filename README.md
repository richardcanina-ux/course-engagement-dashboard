# Course Engagement Dashboard

A console app in C++ that tracks study time over a week and scores each day's engagement. It was built as the final project for COP1334 (Introduction to C++ Programming) at Miami Dade College, Summer 2026.

The student logs how many minutes they spent on each of five subjects (English, Math, History, Science, IDH) for each of 7 days. The program then works out daily totals, scores, subject breakdowns and best and worst days, and can show how extra practice time would change the results.

## Screenshots

These come from a run with a sample week of study data. The text is the program's real output. The colors and window frame were added for display, since the program prints plain text.

**Daily performance report**

![Main menu and daily performance report](screenshots/1-performance-report.png)

**Subject analytics and best and worst days**

![Time per subject, and the best and worst days](screenshots/2-analytics-best-worst.png)

**Extra practice time simulation**

![Scores before and after adding 30 minutes a day](screenshots/3-extra-time-simulation.png)

## Features

The program runs from a menu with these options:

1. **Input daily study metrics**: enter minutes per subject for each day.
2. **View daily performance report**: total minutes, weighted score and a status label for each day (from *Very lazy* to *Excellent*).
3. **View aggregated task analytics**: total minutes and share of time for each subject, and the main subject studied.
4. **Change engagement thresholds**: set a daily study goal in minutes. Each quarter of the goal is worth 1 point.
5. **Show best and worst days**: the days with the most and fewest minutes, with their scores.
6. **Simulate increased practice time**: add extra minutes to each day and compare the old and new scores.
7. **Exit**

All numeric input goes through one validation function. It rejects text that isn't a number and values outside the allowed range, then asks again.

## Concepts shown

- A fixed-size 2D array (`int studyLog[7][5]`) holds all the data, with sizes set at compile time
- Pointer arithmetic over contiguous memory (`*(dayPointer + num)` in `sumSingleDay`)
- Arrays passed to functions, with `const` for read-only access
- Code split into small single-purpose functions
- Input validation using `cin.fail()`, `cin.clear()` and `cin.ignore()`

The assignment limited the project to loops, conditionals, arrays, pointers and functions, so it uses no structs, classes or dynamic memory.

## Build and run

Any C++11 or later compiler works. With g++:

```bash
g++ -std=c++11 -o dashboard main.cpp
./dashboard
```

On Windows the second line is `dashboard.exe`.

## Project documents

- [Systems Planning and Reflection](Systems%20Planning%20and%20Reflection%20-%20Oliver%20and%20Richard.docx): stakeholders, constraints, the scoring formula, the input-checking approach, and a reflection on memory and debugging
- [Testing Doc](Testing%20Doc%20-%20Final%20Project%20-%20Oliver%20and%20Richard.docx): test cases and their results
- [Presentation](Final%20project%20presentation%20-%20Oliver%20and%20Richard.pptx): slides from the oral defense

## Authors

- Richard Canina
- Oliver Martinez
