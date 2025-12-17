#include "pch.h"
#include <string>
#include <iostream>

extern "C"
{
    // Maps 0-9 to characters. Using same mapping as before.
    const char* KEYPAD[] = {
        " ",    // 0
        "&'(",  // 1
        "ABC",  // 2
        "DEF",  // 3
        "GHI",  // 4
        "JKL",  // 5
        "MNO",  // 6
        "PQRS", // 7
        "TUV",  // 8
        "WXYZ"  // 9
    };

    __declspec(dllexport) void OldPhonePad(const char* input, char* output, int maxOutputSize)
    {
        if (input == nullptr || output == nullptr) return;

        std::string result = "";
        std::string inputStr(input);
        
        // VALIDATION: Check for invalid characters
        for (char c : inputStr)
        {
            // Allow: Digits (0-9), Send (#), Backspace (*), Valid Space ( )
            // Note: User requested "only allow 0-9 and #", but logic requires * and space.
            if (!isdigit(c) && c != '#' && c != '*' && c != ' ')
            {
                // Invalid character detected
                std::string errorMsg = "ERROR: Invalid Input";
                size_t errLen = errorMsg.length();
                if (errLen >= maxOutputSize) errLen = maxOutputSize - 1;
                for (size_t i = 0; i < errLen; i++) output[i] = errorMsg[i];
                output[errLen] = '\0';
                return;
            }
        }

        char currentButton = 0;
        int pressCount = 0;

        for (char c : inputStr)
        {
            if (c == '#')
            {
                // Send - commit and break
                if (currentButton != 0)
                {
                    int digit = currentButton - '0';
                    std::string letters = KEYPAD[digit];
                    if (!letters.empty())
                    {
                         int index = (pressCount - 1) % letters.length();
                         result += letters[index];
                    }
                }
                break;
            }
            else if (c == '*')
            {
                // Backspace
                // First, commit any pending char
                if (currentButton != 0)
                {
                     int digit = currentButton - '0';
                     std::string letters = KEYPAD[digit];
                     if (!letters.empty())
                     {
                          int index = (pressCount - 1) % letters.length();
                          result += letters[index];
                     }
                     currentButton = 0;
                     pressCount = 0;
                }

                // Remove last char from result
                if (!result.empty())
                {
                    result.pop_back();
                }
            }
            else if (c == ' ')
            {
                // Pause - commit current
                if (currentButton != 0)
                {
                     int digit = currentButton - '0';
                     std::string letters = KEYPAD[digit];
                     if (!letters.empty())
                     {
                          int index = (pressCount - 1) % letters.length();
                          result += letters[index];
                     }
                     currentButton = 0;
                     pressCount = 0;
                }
            }
            else if (isdigit(c))
            {
                if (c == currentButton)
                {
                    pressCount++;
                }
                else
                {
                    // Commit previous
                    if (currentButton != 0)
                    {
                         int digit = currentButton - '0';
                         std::string letters = KEYPAD[digit];
                         if (!letters.empty())
                         {
                              int index = (pressCount - 1) % letters.length();
                              result += letters[index];
                         }
                    }
                    currentButton = c;
                    pressCount = 1;
                }
            }
        }

        // Copy result to output buffer safely
        // strncpy_s is safer, but using standard copy for simplicity with maxOutputSize
        size_t len = result.length();
        if (len >= maxOutputSize) len = maxOutputSize - 1;
        
        for (size_t i = 0; i < len; i++) {
            output[i] = result[i];
        }
        output[len] = '\0'; // Null terminate
    }
}
