#!/usr/bin/env bash

mkdir "Day$1"
cd "Day$1"

# All these files are the same between all the different days
cp ../Day1/Makefile .
cp ../Day1/.gitignore .

# These files just need to exist and to be filled with the actual data
touch SampleInput.txt
touch PuzzleInput.txt

# Template c++ code to get started.
printf '%s\n' '
#if 1
#define INPUT_FILE "./SampleInput.txt"
#else
#define INPUT_FILE "./PuzzleInput.txt"
#endif

void partOne()
{
}

void partTwo()
{
}

int main()
{
    partOne();
    partTwo();
    return 0;
}
' >> Main.cpp

