#include <stdio.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

void displayDate(Date d) {
    printf("%02d/%02d/%04d\n", d.day, d.month, d.year);
}

int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

void advanceDay(Date *d) {
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 
                         31, 31, 30, 31, 30, 31};

    if (isLeapYear(d->year)) {
        daysInMonth[2] = 29;
    } else {
        daysInMonth[2] = 28;
    }

    d->day++;
    if (d->day > daysInMonth[d->month]) {
        d->day = 1;
        d->month++;
        if (d->month > 12) {
            d->month = 1;
            d->year++;
        }
    }
}

int main() {
    Date today = {15, 8, 2025};

    printf("Today: ");
    displayDate(today);

    advanceDay(&today);
    printf("Next Day: ");
    displayDate(today);

    return 0;
}
