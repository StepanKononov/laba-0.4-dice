#include <climits>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Group {
    int count;
    int sides;
    int modifier = 0;
};

int readPositive(std::istream& input) {
    int first = input.peek();
    int number;
    if (first < '1' || first > '9' || !(input >> number)) {
        throw std::invalid_argument("Ожидалось положительное число без ведущих нулей");
    }
    return number;
}

std::vector<Group> parseDice(const std::string& text) {
    std::istringstream input(text);
    std::vector<Group> groups;
    while (true) {
        Group group;
        group.count = readPositive(input);
        if (input.get() != 'd') {
            throw std::invalid_argument("После числа костей нужна буква d");
        }
        group.sides = readPositive(input);
        int next = input.peek();
        if (next == '+' || next == '-') {
            if (!(input >> group.modifier)) {
                throw std::invalid_argument("После знака нужно число");
            }
        }
        groups.push_back(group);
        if (input.eof()) {
            return groups;
        }
        if (input.get() != ',') {
            throw std::invalid_argument("Между группами нужна запятая");
        }
    }
}

std::string toString(const std::vector<Group>& groups) {
    std::string text;
    for (const Group& group : groups) {
        if (!text.empty()) {
            text += ',';
        }
        text += std::to_string(group.count) + "d" + std::to_string(group.sides);
        if (group.modifier > 0) {
            text += '+';
        }
        if (group.modifier != 0) {
            text += std::to_string(group.modifier);
        }
    }
    return text;
}

int dice(const std::vector<Group>& groups) {
    static std::mt19937 generator(std::random_device{}());
    long long sum = 0;
    for (const Group& group : groups) {
        if (group.count <= 0 || group.sides <= 0) {
            throw std::invalid_argument("Число костей и граней должно быть положительным");
        }
        std::uniform_int_distribution<int> face(1, group.sides);
        for (int i = 0; i < group.count; ++i) {
            sum += face(generator);
        }
        sum += group.modifier;
    }
    if (sum < INT_MIN || sum > INT_MAX) {
        throw std::overflow_error("Сумма не помещается в int");
    }
    return static_cast<int>(sum);
}

int dice(const std::string& text) {
    return dice(parseDice(text));
}

void showDistribution(int count, int sides) {
    const int trials = 1'000'000;
    std::vector<Group> groups = {{count, sides}};
    std::map<int, int> frequency;
    for (int i = 0; i < trials; ++i) {
        int sum = dice(groups);
        ++frequency[sum];
    }

    std::cout << toString(groups) << '\n' << std::fixed << std::setprecision(4);
    for (int sum = count; sum <= count * sides; ++sum) {
        double percent = 100.0 * frequency[sum] / trials;
        auto length = static_cast<std::size_t>(std::round(percent * 2));
        std::string bar(length, '#');
        if (length == 0 && percent > 0) {
            bar = ".";
        }
        std::cout << std::setw(2) << sum << "  " << std::setw(7) << percent << "%  " << bar << '\n';
    }
}

int main() {
    std::cout << "Введите бросок (например, 2d6+2,3d10) или нажмите Enter для графиков\n";
    std::string text;
    std::getline(std::cin, text);
    if (text.empty()) {
        std::cout << "Сумма и частота за 1 000 000 бросков (# = 0,5%, точка < 0,25%)\n";
        for (int count = 1; count <= 3; ++count) {
            showDistribution(count, 6);
            showDistribution(count, 10);
        }
        return 0;
    }

    try {
        std::cout << dice(text) << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
