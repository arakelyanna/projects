#include <map>
#include <ctime>
#include <iomanip>
#include "calendar.h"

int months[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const char *monthNames[12] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
std::tm firstDay = {};

void printMonth(const int month, const int year) {
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
    {
        months[1] = 29;
    }
    firstDay.tm_mon = month - 1;
    firstDay.tm_year = year - 1900;
    firstDay.tm_mday = 1;
    std::cout << monthNames[month - 1] << ', ' << year << std::endl;
    std::mktime(&firstDay);
    int start = firstDay.tm_wday;

    std::cout << "M  T  W  T  F  S\n";

    for (int i = 0; i < start; i++)
    {
        std::cout << "   ";
    }
    for (int i = start + 1; i < months[month - 1]; i++)
    {
        std::cout << std::setw(2) << i << ' ';
        if ((start + i) % 7 == 0)
        {
            std::cout << '\n';
        }
    }

    std::cout << '\n';
}
void printYear(const int year) {

}