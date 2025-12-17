# IronSoft Keypad Challenge

This project implements the **OldPhonePad** coding challenge using a hybrid **C# (Frontend)** and **C++ (Backend)** architecture for high performance and extensibility.

## Project Structure

- **KeypadApp (C#)**: A console application that provides an interactive user interface. It acts as a wrapper around the C++ library.
- **KeypadLibrary (C++)**: An unmanaged DLL that contains the core `OldPhonePad` logic. It handles string processing efficiently.

## Prerequisites

- **Visual Studio 2022** (with "Desktop development with C++" workload).
- **.NET 9.0 SDK** (or compatible version for the C# app).

## How to Build

### 1. Build the C++ Backend
1. Open `IronSoft.sln` in Visual Studio.
2. Select **Release** or **Debug** configuration (Recommend: `Debug` | `x64`).
3. Right-click the `KeypadLibrary` project in Solution Explorer.
4. Click **Rebuild**.
   - *This ensures `KeypadLibrary.dll` is compiled and linked correctly.*

### 2. Run the C# Application
1. Open a terminal in the `KeypadApp` directory.
2. Run the application:
   ```powershell
   dotnet run
   ```
   *Note: The project is configured to automatically find the DLL if built in the standard x64 output folders.*

## Usage

The application runs in **Interactive Mode**.

1. Start the app.
2. Enter a sequence of numbers ending with `#`.
   - **Examples**:
     - `33#` -> Output: `E`
     - `227*#` -> Output: `B` (Backspace functionality)
     - `4433555 555666#` -> Output: `HELLO`
3. Type `exit` to quit.

## validation Rules

To ensure data integrity, the C++ library enforces strict validation:
- **Allowed Characters**: `0`-`9`, `*` (Backspace), `#` (Send), ` ` (Space).
- **Invalid Input**: Any other character will result in an error message: `ERROR: Invalid Input`.

## Technical Details

- **Interop**: Uses `P/Invoke` to marshal strings between Managed (C#) and Unmanaged (C++) memory.
- **Memory Safety**: The C# caller allocates a managed `StringBuilder` buffer, preventing buffer overflows in the unmanaged C++ context.
- **Export Control**: Uses a Module Definition File (`.def`) to prevent C++ name mangling, ensuring stable DLL entry points.