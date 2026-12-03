#include <fstream>
#include <string>
#include <iostream>

#if 0
#define INPUT_FILE "./SampleInput.txt"
#else
#define INPUT_FILE "./PuzzleInput.txt"
#endif

enum class Waypoint
{
    Red,            // 0
    Orange,         // 1
    Yellow,         // 2
    Green,          // 3
    Blue,           // 4
    Violet,         // 5
};

Waypoint charToWaypoint(char c)
{
    switch(c) {
        case 'r': return Waypoint::Red;
        case 'o': return Waypoint::Orange;
        case 'y': return Waypoint::Yellow;
        case 'g': return Waypoint::Green;
        case 'b': return Waypoint::Blue;
        case 'v': return Waypoint::Violet;
    }

    throw std::runtime_error("Invalid char");
}

size_t distanceToNextWaypoint(Waypoint current, Waypoint target)
{
    int currentValue = static_cast<int>(current);
    int targetValue = static_cast<int>(target);

    if (current == target) {
        return 6;
    } else if (targetValue > currentValue) {
        return targetValue - currentValue;
    } else {
        return (6 - currentValue) + targetValue;
    }
}

size_t getDistanceOfProgram(const std::string& program)
{
    Waypoint current = Waypoint::Red;
    size_t distance = 0;
    for (char c : program) {
        Waypoint target = charToWaypoint(c);
        distance += distanceToNextWaypoint(current, target);
        current = target;
    }
    return distance;
}

void partOne()
{
    std::fstream file(INPUT_FILE, std::ios::in);
    if (!file.is_open()) {
        std::cerr << "ERROR: Failed to open input file" << std::endl;
        return;
    }

    std::string line;
    while (getline(file, line)) {
        size_t distance = getDistanceOfProgram(line);
        std::cout << "[PART ONE] " << line << " -> " << distance << std::endl;
    }
}

void partTwo()
{
    std::fstream file(INPUT_FILE, std::ios::in);
    if (!file.is_open()) {
        std::cerr << "ERROR: Failed to open input file" << std::endl;
        return;
    }

    std::string line;
    while (getline(file, line)) {
        std::string newProgram;
        std::string lineCpy = line;
        Waypoint current = Waypoint::Red;

        while (newProgram.length() < line.length()) {

            size_t largestDistance = 0;
            char largestTarget;
            size_t largestIdx;

            for (size_t i = 0; i < lineCpy.length(); ++i) {
                char c = lineCpy[i];
                Waypoint target = charToWaypoint(c);
                size_t distance = distanceToNextWaypoint(current, target);
                if (distance >= largestDistance) {
                    largestDistance = distance;
                    largestTarget = c;
                    largestIdx = i;
                }
            }

            newProgram += largestTarget;
            current = charToWaypoint(largestTarget);
            lineCpy.erase(lineCpy.begin() + largestIdx);
        }

        std::cout << "[PART TWO] " << line << " -> " << newProgram << std::endl;
        size_t newProgramDistance = getDistanceOfProgram(newProgram);
        std::cout << "[PART TWO]     - Distance = " << newProgramDistance << std::endl;
    }
}

int main() 
{
    partOne();
    partTwo();
    return 0;
}
