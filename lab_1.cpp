#include <iostream>

namespace {
    const int kLowBoundHour{0};
    const int kLowBoundMinute{0};
    const int kHighHourLimit{23};
    const int kHighMinuteLimit{59};

    const int kMorningBeginHour{5};
    const int kNoonHour{12};
    const int kEveningBeginHour{18};

    const int kSingularBound{1};
    const int kPluralStart{5};
    const int kFindLastDigit{10};
    const int kCaseChangeBegin{11};
    const int kCaseChangeEnd{20};
}  // namespace

int main() {
    int hour{};
    int minute{};
    std::cout << "Введите часы и минуты: ";
    std::cin >> hour >> minute;

    if (hour > kHighHourLimit || hour < kLowBoundHour || minute > kHighMinuteLimit || minute < kLowBoundMinute) {
        std::cout << "введены недопустимые данные\n";
        return 1;
    }

    if (hour == kLowBoundHour && minute == kLowBoundMinute) {
        std::cout << "полночь\n";
        return 0;
    }

    if (hour == kNoonHour && minute == kLowBoundMinute) {
        std::cout << "полдень\n";
        return 0;
    }

    int clock {hour};

    if (hour > kNoonHour) {
        clock = hour - kNoonHour;
    }

    std::cout << clock;

    if (clock == kSingularBound) {
        std::cout << " час";
    } else if (clock > kSingularBound && clock < kMedBound) {
        std::cout << " часа";
    } else {
        std::cout << " часов";
    }

    if (minute != kLowBoundMinute) {
        std::cout << " " << minute;

        if (minute % kFindLastDigit == kSingularBound && minute != kExceptionsStart) {
            std::cout << " минута";
        } else if ((minute % kFindLastDigit > kSingularBound && minute % kFindLastDigit < kMedBound) && !(minute > kFindLastDigit && minute < HighBound)) {
            std::cout << " минуты";
        } else {
            std::cout << " минут";
        }
    }

    if (hour >= kMorningBegin && hour < kNoonHour) {
        std::cout << " утра";
    } else if (hour >= kNoonHour && hour < kEveningBegin) {
        std::cout << " дня";
    } else if (hour >= kEveningBegin && hour <= kHighHourLimit) {
        std::cout << " вечера";
    } else {
        std::cout << " ночи";
    }

    if (minute == kLowBoundMinute) {
        std::cout << " ровно";
    }

    std::cout << std::endl;
    return 0;
}
