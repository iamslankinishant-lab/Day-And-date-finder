#include <stdio.h>

// Returns day of week using Zeller's Congruence
int findDay(int day, int month, int year) {
    int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

    // Zeller's algorithm treats Jan/Feb as months 13/14 of previous year
    if (month < 3) {
        year -= 1;
    }

    int h = (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
    return h;
}

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

int main() {
    int day, month, year;
    const char *dayNames[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };
    const char *monthNames[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    printf("=== Day & Date Finder ===\n");
    printf("Enter date (dd mm yyyy): ");
    if (scanf("%d %d %d", &day, &month, &year) != 3) {
        printf("Invalid input format.\n");
        return 1;
    }

    // Validation
    if (month < 1 || month > 12) {
        printf("Invalid month.\n");
        return 1;
    }
    if (year < 1) {
        printf("Invalid year.\n");
        return 1;
    }
    if (day < 1 || day > daysInMonth(month, year)) {
        printf("Invalid day for the given month/year.\n");
        return 1;
    }

    int dayIndex = findDay(day, month, year);

    printf("\nDate: %02d %s %d\n", day, monthNames[month - 1], year);
    printf("Day: %s\n", dayNames[dayIndex]);
    printf("Leap Year: %s\n", isLeapYear(year) ? "Yes" : "No");

    return 0;
}