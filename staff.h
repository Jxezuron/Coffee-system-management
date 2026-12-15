#ifndef STAFF_H
#define STAFF_H

#include <string>
using namespace std;

const int MAX_SHIFTS = 100;

struct Shift {
    int id;
    string staffName;
    string role;
    string day;
    string hours;
};

void setupSchedule(Shift shifts[], int &shiftCount);
int findShiftById(Shift shifts[], int shiftCount, int id);

// Bubble Sort helpers used inside viewSchedule and searchSchedule
void sortShiftsById(Shift shifts[], int shiftCount);
void sortShiftsByName(Shift shifts[], int shiftCount);

void printShiftTable(Shift shifts[], int shiftCount);
void viewSchedule(Shift shifts[], int shiftCount);
void addShift(Shift shifts[], int &shiftCount);
void editShift(Shift shifts[], int shiftCount);
void deleteShift(Shift shifts[], int &shiftCount);
void searchSchedule(Shift shifts[], int shiftCount);

void staffMenu(Shift shifts[], int &shiftCount);

#endif
