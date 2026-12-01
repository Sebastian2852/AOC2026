#include <iostream>
#include <unordered_map>
#include <vector>
#include <fstream>

#if 0
#define INPUT_FILE "./SampleInput.txt"
#else
#define INPUT_FILE "./PuzzleInput.txt"
#endif

int64_t getLargestNumber(std::unordered_map<int64_t, int64_t>& map)
{
    int64_t largestCount = 0;
    int64_t largest = 0;

    for (const auto& [ k, v ] : map) {
        if (v > largestCount) {
            largestCount = v;
            largest = k;
        }
    }

    map.erase(largest);
    return largest;
}

std::vector<int64_t> sortMap(std::unordered_map<int64_t, int64_t>& map)
{
    std::vector<int64_t> vec;
    vec.resize(map.size());
    size_t size = map.size();
    for (size_t i = 0; i < size; ++i) {
        int64_t num = getLargestNumber(map);
        vec[i] = num;
    }
    return vec;
}

int partOne()
{
    std::fstream file(INPUT_FILE, std::ios::in);
    if (!file.is_open()) {
        std::cerr << "ERROR: Failed to open input file" << std::endl;
        return 1;
    }

    std::unordered_map<int64_t, int64_t> counts;

    std::string line;
    while (getline(file, line)) {
        int64_t number = std::stoll(line);

        if (counts.contains(number)) {
            int64_t count = counts.at(number);
            count++;
            counts[number] = count;
        } else {
            counts.emplace(number, 1);
        }
    }

    std::vector<int64_t> vec = sortMap(counts);
    int64_t total = vec[0];
    for (size_t i = 1; i <= 2; ++i) {
        total = total * vec[i];
    }
    int64_t answer = total; 
    std::cout << "The solution is: " << answer << std::endl;

    return 0;
}

int partTwo()
{
    std::fstream file(INPUT_FILE, std::ios::in);
    if (!file.is_open()) {
        std::cerr << "ERROR: Failed to open input file" << std::endl;
        return 1;
    }

    std::unordered_map<int64_t, int64_t> counts;

    std::string line;
    while (getline(file, line)) {
        int64_t number = std::stoll(line);

        if (counts.contains(number)) {
            int64_t count = counts.at(number);
            count++;
            counts[number] = count;
        } else {
            counts.emplace(number, 1);
        }
    }

    std::vector<int64_t> vec = sortMap(counts);
    
    int64_t total = vec[vec.size() - 1];
    for (size_t i = vec.size() - 2; i >= vec.size() - 3; --i) {
        total = total * vec[i];
    }
    int64_t answer = total; 
    std::cout << "The solution is: " << answer << std::endl;

    return 0;

}

int main() 
{
    // return partOne();
    return partTwo();
}
