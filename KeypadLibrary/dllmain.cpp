// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include <iostream>
#include <vector>
#include <string>

namespace KeypadEngine
{

    // Standard phone keypad mapping (0 and 1 have no letters usually)
    const std::string KEYPAD[] = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz" };

    // Callback definition matching C#
    typedef void (*CallbackType)(const char* combination);

    void recursiveSolve(const std::string& digits, int index, std::string current, CallbackType callback)
    {
        if (index == digits.length())
        {
            callback(current.c_str());
            return;
        }

        int digit = digits[index] - '0';

        // Handle 0 or 1 keys (skip or treat as empty)
        std::string letters = KEYPAD[digit];
        if (letters.empty())
        {
            // If digit is 0 or 1, we just move to next digit without adding a letter
            recursiveSolve(digits, index + 1, current, callback);
            return;
        }

        for (char letter : letters)
        {
            recursiveSolve(digits, index + 1, current + letter, callback);
        }
    }
}

extern "C"
{
    // Return values: 0 = Success, -1 = Invalid Input (Non-digits detected)
    __declspec(dllexport) int GenerateCombinations(const char* inputDigits, KeypadEngine::CallbackType callback)
    {
        if (inputDigits == nullptr || callback == nullptr)
            return -1;

        std::string digits(inputDigits);

        // VALIDATION: Ensure string contains only numbers
        for (char c : digits)
        {
            if (c < '0' || c > '9')
                return -1; // Error: Invalid character
        }

        if (digits.empty())
            return 0; // Success but nothing to do

        KeypadEngine::recursiveSolve(digits, 0, "", callback);
        return 0; // Success
    }
}


