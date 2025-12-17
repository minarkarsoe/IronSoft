using System.Runtime.InteropServices;
using System.Text;

class Program
{
    // Import the C++ function
    [DllImport("KeypadLibrary.dll", CallingConvention = CallingConvention.Cdecl)]
    public static extern void OldPhonePad(string input, StringBuilder output, int maxOutputSize);

    // Wrapper to make it look like the C# method
    public static string OldPhonePadWrapper(string input)
    {
        StringBuilder sb = new StringBuilder(1024); // Allocate buffer
        OldPhonePad(input, sb, sb.Capacity);
        return sb.ToString();
    }

    static void Main(string[] args)
    {
        Console.WriteLine("=== OldPhonePad Interactive Mode (C++ Backend) ===");
        Console.WriteLine("Type a number sequence and press Enter (must end with # to send).");
        Console.WriteLine("Type 'exit' or leave empty to quit.");

        try
        {
            while (true)
            {
                Console.Write("> ");
                string input = Console.ReadLine();

                if (string.IsNullOrWhiteSpace(input) || input.ToLower() == "exit")
                    break;

                string output = OldPhonePadWrapper(input);
                Console.WriteLine($"Output: {output}");
            }
        }
        catch (DllNotFoundException)
        {
            Console.ForegroundColor = ConsoleColor.Red;
            Console.WriteLine("Error: KeypadLibrary.dll not found. Please build the C++ project.");
            Console.ResetColor();
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Error: {ex.Message}");
        }
    }
}