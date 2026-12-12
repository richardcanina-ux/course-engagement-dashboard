#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;
// The holy variables. Touch if you want to change amount of days and/or activities recorded.
const int days = 7;
const int activities = 5;
int systemThreshold = 30;
// All of the function prototypes.
int showMenu();
void resetTimeTracker(int studyLog[][activities], int days);
void recordDailyTasks(int studyLog[][activities], int days);
void calculateActivitySums(const int studyLog[][activities], int days, int* activityTotal);
int sumSingleDay(const int* dayPointer, int activityCount);
int evaluateDayScore(int totalMin, int threshold);
const char* getPerformanceTag(int score);
const char* getActivityName(int taskID);
void showWeeklyReport(int studyLog[][activities], int days);
void showActivityAnalytics(const int* activityTotal, int activities, int absoluteTotal);
int indexOfMaxScore(const int minutes[][activities], int days);
int indexOfMinScore(const int minutes[][activities], int days);
void BestAndWorstDay(const int studyLog[][activities], int days, int systemThreshold);
void simulateExtraTime(const int studyLog[][activities], int days, int systemThreshold);
int readIntInRange(const char* prompt, int min, int max);

int main()
{
// The holy 2D array.
    int studyLog[days][activities];

    int userChoice;
// Clears memory.
    resetTimeTracker(studyLog, days);
// Displays menu, records choice, and based on what choice is, runs a specific function.
    do{
        userChoice = showMenu();

        if (userChoice == 1){
            recordDailyTasks(studyLog, days);
        }
        else if (userChoice == 2){
            showWeeklyReport(studyLog, days);
        }
        else if (userChoice == 3){
            int activityTotal[activities] = {0};
            calculateActivitySums(studyLog, days, activityTotal);
            int absoluteTotal = 0;
            for (int num = 0; num < activities; num++){
               absoluteTotal += activityTotal[num];
            }
            showActivityAnalytics(activityTotal, activities, absoluteTotal);
        }
        else if (userChoice == 4){
            cout << "\n== Change Engagement Threshold ==\n";
            systemThreshold = readIntInRange("Total amount of minutes you want to spend each day studying: ", 1, 1000);
            systemThreshold = systemThreshold / 4;
            if (systemThreshold < 1) systemThreshold = 1;
        }
        else if (userChoice == 5){
            BestAndWorstDay(studyLog, days, systemThreshold);
        }
        else if (userChoice == 6){
            simulateExtraTime(studyLog, days, systemThreshold);
        }
        else if (userChoice == 7){
            cout << "System shutting down. Have a nice day!";
        }
    } while (userChoice != 7);

    return 0;
}
// Displaying Menu options.
int showMenu(){
    int choice;
    cout << "\n=== Academic Performance System ===\n";
    cout << "1. Input daily study metrics\n";
    cout << "2. View daily performance report\n";
    cout << "3. View aggregated task analytics\n";
    cout << "4. Change engagement thresholds\n";
    cout << "5. Show best and worst days\n";
    cout << "6. Simulate increased practice time\n";
    cout << "7. Exit system\n";
    choice = readIntInRange("Enter choice: ", 1, 7);
    return choice;
}
// Code for program to know which activity to record when user inputs metrics(option 1).
const char* getActivityName(int taskID){
    if (taskID == 0) return "English";
    if (taskID == 1) return "Math";
    if (taskID == 2) return "History";
    if (taskID == 3) return "Science";
    if (taskID == 4) return "IDH";
    return "unknown task";
}
// Reset 2D array and all data to clear memory.
void resetTimeTracker(int studyLog[][activities], int days){
    for (int day = 0; day < days; day++){
        for (int activity = 0; activity < activities; activity++){
            studyLog[day][activity] = 0;
        }
    }
}
// Code for menu option 1. Enters activities for each day and the amount of minutes spent on them.
void recordDailyTasks(int studyLog[][activities], int days){
    for (int day = 0; day < days; day++){
        cout << "\nLogging data for day " << day + 1 << endl;
        for (int activity = 0; activity < activities; activity++){
            int loggedMinutes;
            cout << "Minutes spent on " << getActivityName(activity) << ": ";
            loggedMinutes = readIntInRange("", 0, 1000);
            studyLog[day][activity] = loggedMinutes;
        }
    }

}
// Code for menu option 2. Gets the total amount of time wasted in a day and saves it in memory by dereferencing it.
int sumSingleDay(const int* dayPointer, int activityCount){
    int totalMin = 0;
    for (int num = 0; num < activityCount; num++){
        totalMin += *(dayPointer + num);

    }
    return totalMin;
}
//Code for menu option 2. Get total amount of score based on how many minutes were entered in the day.
//Every 1/4 of the user input threshold minutes is equal to +1 score.
int evaluateDayScore(int totalMin, int threshold){
    if (threshold < 1) threshold = 1;
    int performanceScore = 0;
    for (int tempThreshold = threshold; totalMin >= tempThreshold; tempThreshold += threshold){
        performanceScore += 1;
    }
    return performanceScore;
}
// Code for menu option 2. Based on the score of evaluateDayScore, it returns a performance tag to display how good the score is.
const char* getPerformanceTag(int score){
    if (score == 0){
        return "Very lazy";
    } else if (score == 1){
        return "Needs improvement";
    } else if (score == 2){
        return "Adequate";
    } else if (score == 3){
        return "Pretty good";
    } else {
        return "Excellent";
    }
}
// Code for menu option 2. Displays the total time entered, performance score, and status of each day based on how active the user was.
void showWeeklyReport(int studyLog[days][activities], int days){
    cout << "\n=== Daily Performance Report ===" << endl;
    for (int day = 0; day < days; day++ ){
        int daySum = sumSingleDay(studyLog[day], activities);
        int performanceScore = evaluateDayScore(daySum, systemThreshold);

        cout << "Day " << (day + 1) << " Metrics -> "
        << "Total Time: " << daySum << " mins | "
        << "Weighted Score: " << performanceScore << " | "
        << "Status: " << getPerformanceTag(performanceScore) << "\n";
        }
}
// Code for option 3. Calculates the total amount of time spent on each activity and stores it into a 1D array.
void calculateActivitySums(const int studyLog[][activities], int days, int* activityTotal){
    for (int activity = 0; activity < activities; activity++) {
    activityTotal[activity] = 0;
        for (int day = 0; day < days; day++) {
        activityTotal[activity] += studyLog[day][activity];
        }
    }
}
// Code for menu option 3. Displays the amount of time spent on each activity over the days as well as the total time of spent on all of them.
// It also display the percentage of time that each activity took from the total time spent.
void showActivityAnalytics(const int* activityTotal, int activities, int absoluteTotal){
    cout << "\n=== Aggregated Task Analytics ===\n";
    if (absoluteTotal == 0) {
    cout << "No metrics available. Please input data first.\n";
    return;
    }
    double bestRatio = -1.0;
    int bestRatioIndex = 0;
    for (int num = 0; num < activities; num++) {
    double ratio = (activityTotal[num] * 100.0) / absoluteTotal;
    if (ratio > bestRatio){
        bestRatio = ratio;
        bestRatioIndex = num;
    }
    cout << getActivityName(num) << " Total: " << activityTotal[num] << " mins ("
    << fixed << setprecision(1) << ratio << "%)\n";
}
cout << "Total Study Investment: " << absoluteTotal << " mins\n";
cout << "\nPrimary Study Subject: " << getActivityName(bestRatioIndex) << ", Total: " << activityTotal[bestRatioIndex] << " mins ("
    << fixed << setprecision(1) << bestRatio << "%)\n";
}
//Code for option 5. Calculates the index for the day that has the highest score and returns it.
int indexOfMaxScore(const int studyLog[][activities], int days){
    int bestDay = 0;
    int bestTime = -1;
    for (int day = 0; day < days; day++){
        int daySum = sumSingleDay(studyLog[day], activities);
        if (daySum > bestTime){
            bestTime = daySum;
            bestDay = day;
        }
    }
    return bestDay;
}
//Code for option 5. Calculates the index for the day that has the lowest score and returns it.
int indexOfMinScore(const int studyLog[][activities], int days){
    int worstDay = 0;
    int worstTime = numeric_limits<int>::max();
    for (int day = 0; day < days; day++){
        int daySum = sumSingleDay(studyLog[day], activities);
        if (daySum < worstTime){
            worstTime = daySum;
            worstDay = day;
        }
    }
    return worstDay;
}
//Code for option 5. Calculates the best and worst days based on scores. Then, it prints out the time, score, and performance label for those days.
void BestAndWorstDay(const int studyLog[][activities], int days, int systemThreshold){
    cout << "\n== Best and Worst Days ==\n";
    int best = indexOfMaxScore(studyLog, days);
    int worst = indexOfMinScore(studyLog, days);

    int bestTime = sumSingleDay(studyLog[best], activities);
    int worstTime = sumSingleDay(studyLog[worst], activities);
    int bestScore = evaluateDayScore(bestTime, systemThreshold);
    int worstScore = evaluateDayScore(worstTime, systemThreshold);

    cout << "\nBest day was day " << (best + 1);
    cout << "\nTotal minutes spent: " << bestTime;
    cout << "\nScore: " << bestScore;
    cout << "\nStatus: " << getPerformanceTag(bestScore) << endl;

    cout << "\nWorst day was day " << (worst + 1);
    cout << "\nTotal minutes spent: " << worstTime;
    cout << "\nScore: " << worstScore;
    cout << "\nStatus: " << getPerformanceTag(worstScore) << endl;
}
//Code for option 6. Calculates a hypothetical situation based on the extra amount of minutes the student enters.
//It prints out the unmodified information(score and performanceLabel) and then prints out the modified information(newScore and newPerformanceLabel).
void simulateExtraTime(const int studyLog[][activities], int days, int systemThreshold){
    int extraTime;
    cout << "\n== Simulation of Extra Time ==\n";
    cout << "How much extra time do you want to add each day?";
    extraTime = readIntInRange(" Enter time in minutes: ", 1, 1000);
    for (int day = 0; day < days; day++){
    int score = evaluateDayScore(sumSingleDay(studyLog[day], activities), systemThreshold);
    const char* performanceLabel = getPerformanceTag(score);
    int newScore = evaluateDayScore(sumSingleDay(studyLog[day], activities) + extraTime, systemThreshold);
    const char* newPerformanceLabel = getPerformanceTag(newScore);

    cout << "\nDay " << (day + 1) << " Metrics -> "
        << "Weighted Score: " << score << " | "
        << "Status: " << performanceLabel << "\n";

    cout << "\nDay " << (day + 1) << " New Metrics -> "
    << "New Weighted Score: " << newScore << " | "
    << "New Status: " << newPerformanceLabel << "\n";
    }
}
// Code for input validation helper. If there is a cin error(user input a non-number value), it urges user to enter a whole number and
//allows the user to try again. If the input is an invalid number, urges user to input value between min and max, allows user to try again.
int readIntInRange(const char* prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a whole number.\n";
        } else if (value < min || value > max) {
            cout << "Enter a value between " << min << " and " << max << ".\n";
        } else {
            return value;
        }
    }
}
