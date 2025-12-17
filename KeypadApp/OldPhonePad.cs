using System;
using System.Text;

public class PhonePad
{
    public static string OldPhonePad(string input)
    {
        if (string.IsNullOrEmpty(input)) return "";

        StringBuilder output = new StringBuilder();
        // Mapping: 0=Space, 2-9=Letters. 1 is usually empty or special chars, treating as nothing for now based on example.
        // Index 0 is '0', Index 2 is '2' etc.
        string[] keypad = {
            " ",    // 0
            "&'(",  // 1 (Assumption based on image, though not explicitly used in examples)
            "ABC",  // 2
            "DEF",  // 3
            "GHI",  // 4
            "JKL",  // 5
            "MNO",  // 6
            "PQRS", // 7
            "TUV",  // 8
            "WXYZ"  // 9
        };

        char? currentButton = null;
        int pressCount = 0;

        foreach (char c in input)
        {
            if (c == '#')
            {
                // Send button - End of input
                CommitChar(output, keypad, currentButton, pressCount);
                break;
            }
            else if (c == '*')
            {
                // Backspace
                // First commit any pending character
                CommitChar(output, keypad, currentButton, pressCount);
                currentButton = null;
                pressCount = 0;

                // Then remove the last valid character from output if exists
                if (output.Length > 0)
                {
                    output.Length--;
                }
            }
            else if (c == ' ')
            {
                // Pause - Commit current character
                CommitChar(output, keypad, currentButton, pressCount);
                currentButton = null;
                pressCount = 0;
            }
            else if (char.IsDigit(c))
            {
                if (currentButton == c)
                {
                    // Same button pressed again
                    pressCount++;
                }
                else
                {
                    // Different button pressed - Commit previous and start new
                    CommitChar(output, keypad, currentButton, pressCount);
                    currentButton = c;
                    pressCount = 1;
                }
            }
        }

        return output.ToString();
    }

    private static void CommitChar(StringBuilder output, string[] keypad, char? button, int count)
    {
        if (button == null || count == 0) return;

        int digit = button.Value - '0';
        if (digit >= 0 && digit <= 9)
        {
            string letters = keypad[digit];
            if (letters.Length > 0)
            {
                // Cycle through letters (e.g. 1 press = index 0, 4 presses = index 3, 5 presses = index 0)
                int index = (count - 1) % letters.Length;
                output.Append(letters[index]);
            }
        }
    }
}
