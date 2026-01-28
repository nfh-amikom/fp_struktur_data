#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>
#include <ctime>
#include <random>
#include <deque>

using namespace std;

// Utility Functions

void clearScreen()
{
  HANDLE                     hStdOut;
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  DWORD                      count;
  DWORD                      cellCount;
  COORD                      homeCoords = { 0, 0 };

  hStdOut = GetStdHandle( STD_OUTPUT_HANDLE );
  if (hStdOut == INVALID_HANDLE_VALUE) return;

  if (!GetConsoleScreenBufferInfo( hStdOut, &csbi )) return;
  cellCount = csbi.dwSize.X *csbi.dwSize.Y;

  if (!FillConsoleOutputCharacter(
    hStdOut,
    (TCHAR) ' ',
    cellCount,
    homeCoords,
    &count
    )) return;

  if (!FillConsoleOutputAttribute(
    hStdOut,
    csbi.wAttributes,
    cellCount,
    homeCoords,
    &count
    )) return;

  SetConsoleCursorPosition( hStdOut, homeCoords );
}

void setTextColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void setCursorPosition(int column, int line){
  COORD coord;
  coord.X = column;
  coord.Y = line;
  SetConsoleCursorPosition(GetStdHandle( STD_OUTPUT_HANDLE ), coord);
}

void showConsoleCursor(bool showFlag) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = showFlag;
    SetConsoleCursorInfo(out, &cursorInfo);
}

enum KeyInput {
    UpArrow = 72,
    DownArrow = 80,
    EnterKey = 13,
    EscKey = 27
};

enum Color {
    // --- Standard Text Colors (Foreground) ---
    Black        = 0,
    Blue         = 1,
    Green        = 2,
    Cyan         = 3,
    Red          = 4,
    Magenta      = 5,
    Brown        = 6,
    LightGray    = 7,  // Default Console Text

    // --- Bright / "Light" Text Colors ---
    DarkGray     = 8,
    LightBlue    = 9,
    LightGreen   = 10,
    LightCyan    = 11,
    LightRed     = 12,
    LightMagenta = 13,
    Yellow       = 14,
    White        = 15, // Bright White

    // Black Text on White Background (Commonly used for selected menu items)
    Selected     = 240,

    // White Text on Red Background (Good for errors)
    Error        = 79,

    // Black Text on Green Background (Good for success messages)
    Success      = 32
};

// Menus
void bubbleSortMenu();
void selectionSortMenu();
void insertionSortMenu();
void bogoSortMenu();
void sequentialSearchMenu();
void binarySearchMenu();
void stupidSearchMenu();
void stackMenu();
void queueMenu();
void singleLinkedListMenu();

// Menu-specific functions
void randomizeVector(vector<int>& vec);
void fillManuallyVector(vector<int>& vec);
void drawChart(const vector<int>& vec, int activeIdx1 = -1, int activeIdx2 = -1);

// Menu Logic

int main() {
    showConsoleCursor(false);

    // Options
    vector<string> options = {
        "Bubble Sort", "Selection Sort", "Insertion Sort", "Bogosort",
        "Sequential Search", "Binary Search", "Stupid Search",
        "Stack", "Queue", "Single Linked List"
    };

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        // Reset cursor to top instead of system("cls") to prevent flickering
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Data Structure - Visualized ---" << endl;

        for (int i = 0; i < totalOptions; i++) {
            // Add category headers visually
            if (i == 0) { setTextColor(14); cout << "\nSorting Algorithms:\n"; }
            else if (i == 4) { setTextColor(14); cout << "\nSearching Algorithms:\n"; }
            else if (i == 7) { setTextColor(14); cout << "\nData Storage Structure:\n"; }

            if (i == selected) {
                // Highlight: White Background (240 = Background White, Text Black)
                setTextColor(240);

            } else {
                setTextColor(7); // Default White text, Black background
            }

            cout << " [" << i + 1 << "] " << options[i] << "  " << endl;
        }

        // Handle Input
        int key = _getch();
        if (key == 224) { // Special key prefix (arrows)
            key = _getch();
            if (key == KeyInput::UpArrow) { // Up Arrow
                selected = (selected - 1 + totalOptions) % totalOptions;
            } else if (key == KeyInput::DownArrow) { // Down Arrow
                selected = (selected + 1) % totalOptions;
            }
        } else if (key == KeyInput::EnterKey) { // Enter Key
            clearScreen();
            setTextColor(10); // Bright Green
            switch(selected) {
                case 0: bubbleSortMenu(); break;
                case 1: selectionSortMenu(); break;
                case 2: insertionSortMenu(); break;
                case 3: bogoSortMenu(); break;
                case 4: sequentialSearchMenu(); break;
                case 5: binarySearchMenu(); break;
                case 6: stupidSearchMenu(); break;
                case 7: stackMenu(); break;
                case 8: queueMenu(); break;
                case 9: singleLinkedListMenu(); break;
                default: clearScreen(); break;
            }
            _getch();
            clearScreen();
        } else if (key == KeyInput::EscKey) { // ESC Key
            running = false;
        }
    }

    return 0;
}

void bubbleSortMenu() {
    vector<string> options = {
        "Randomize", "Fill Manually", "Set Delay (ms)", "Start", "Back"
    };

    vector<int> numbers;
    int delayMs = 200;
    bool manualMode = false;

    randomizeVector(numbers);

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Bubble Sort Menu ---" << endl;
        cout << "Current Delay: " << delayMs << "ms" << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 9);
        cout << "Current Data State:";
        drawChart(numbers);

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) randomizeVector(numbers);
            else if (selected == 1) fillManuallyVector(numbers);
            else if (selected == 2) {
                clearScreen();
                showConsoleCursor(true);
                cout << "Enter delay in milliseconds: ";
                int inputDelay;
                cin >> inputDelay;
                if(inputDelay >= 0) delayMs = inputDelay;
                showConsoleCursor(false);
            }
            else if (selected == 3) {
                manualMode = false;

                // --- STAT TRACKERS ---
                int totalSteps = 0; // Total comparisons
                int totalSwaps = 0; // Total actual swaps

                bool swapped;
                int n = numbers.size();

                do {
                    swapped = false;
                    for (int i = 0; i < n - 1; i++) {
                        totalSteps++; // Increment step for every comparison

                        if (!manualMode) {
                            if (_kbhit()) if (_getch() == 13) manualMode = true;
                        }

                        if (!manualMode) {
                            this_thread::sleep_for(chrono::milliseconds(delayMs));
                        }
                        else {
                            setTextColor(12);
                            setCursorPosition(0, 8);
                            cout << "[MANUAL MODE] Hold ENTER to advance step-by-step...";
                            while ((GetAsyncKeyState(VK_RETURN) & 0x8000) == 0) {
                                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
                                    swapped = false; i = n; break;
                                }
                                this_thread::sleep_for(chrono::milliseconds(10));
                            }
                            this_thread::sleep_for(chrono::milliseconds(delayMs));
                        }

                        clearScreen();
                        cout << (manualMode ? "--- Sorting (Manual Mode) ---" : "--- Sorting (Auto Mode) ---") << endl;
                        cout << "Steps: " << totalSteps << " | Swaps: " << totalSwaps << endl;
                        drawChart(numbers, i, i+1);

                        if (numbers[i] > numbers[i + 1]) {
                            swap(numbers[i], numbers[i + 1]);
                            swapped = true;
                            totalSwaps++; // Increment swap counter

                            clearScreen();
                            cout << (manualMode ? "--- Swapping (Manual) ---" : "--- Swapping (Auto) ---") << endl;
                            cout << "Steps: " << totalSteps << " | Swaps: " << totalSwaps << endl;
                            drawChart(numbers, i, i+1);

                            if (!manualMode) this_thread::sleep_for(chrono::milliseconds(delayMs));
                            else if ((GetAsyncKeyState(KeyInput::EnterKey) & 0x8000) != 0) this_thread::sleep_for(chrono::milliseconds(delayMs));
                        }
                    }
                    n--;
                } while (swapped);

                while (_kbhit()) _getch();

                // --- FINAL RESULTS SECTION ---
                clearScreen();
                setTextColor(10); // Green
                cout << "========================================" << endl;
                cout << "           SORTING COMPLETE             " << endl;
                cout << "========================================" << endl;
                setTextColor(7);
                cout << " Total Elements   : " << numbers.size() << endl;
                cout << " Total Comparisons: " << totalSteps << " (O(n^2) complexity)" << endl;
                cout << " Total Swaps      : " << totalSwaps << endl;
                cout << "========================================" << endl;

                drawChart(numbers);
                setTextColor(14);
                cout << "\nPress any key to return to menu...";
                _getch();
            }
            else if (selected == 4) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void randomizeVector(vector<int>& vec) {
    vec.clear();
    srand(time(0));
    // Create 15 bars with random heights between 1 and 15
    for(int i = 0; i < 15; i++) {
        vec.push_back((rand() % 15) + 1);
    }
}

void fillManuallyVector(vector<int>& vec) {
    clearScreen();
    showConsoleCursor(true);
    vec.clear();
    cout << "Enter number of elements (max 20): ";
    int count;
    cin >> count;

    // Input validation
    if (count > 20) count = 20;
    if (count < 2) count = 2;

    cout << "Enter " << count << " numbers (1-15 recommended):" << endl;
    for(int i = 0; i < count; i++) {
        int val;
        cout << "[" << i + 1 << "]: ";
        cin >> val;
        if(val > 15) val = 15;
        vec.push_back(val);
    }
}

void drawChart(const vector<int>& vec, int activeIdx1, int activeIdx2) {
    if (vec.empty()) return;

    int baseLineY = 25; // The Y row where the bottom of the bars sits
    int startX = 5;     // Left margin to center the chart slightly

    for (size_t i = 0; i < vec.size(); i++) {
        int val = vec[i];
        int xPos = startX + (i * 4); // Spacing between bars

        // Logic: activeIdx1/2 are the bars currently being compared
        int color = 240; // White Background (Standard)
        if (i == activeIdx1 || i == activeIdx2) {
            color = 224; // Yellow Background (Highlight comparison)
        }

        // Draw the vertical bar from bottom up
        for (int h = 0; h < val; h++) {
            setCursorPosition(xPos, baseLineY - h);
            if ((baseLineY - h) - h < 5) setTextColor(Color::Error);
            else setTextColor(color);
            cout << "   "; // A bar is 3 spaces wide
        }

        // Draw the number below the bar
        setTextColor(7); // Reset to default
        setCursorPosition(xPos, baseLineY + 1);
        cout << val;
    }
}

void selectionSortMenu() {
    vector<string> options = {
        "Randomize", "Fill Manually", "Set Delay (ms)", "Start", "Back"
    };

    vector<int> numbers;
    int delayMs = 200;
    bool manualMode = false;
    randomizeVector(numbers); // Reuses your existing randomize function

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Selection Sort Menu ---" << endl;
        cout << "Current Delay: " << delayMs << "ms" << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 9);
        cout << "Current Data State:";
        drawChart(numbers);

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) randomizeVector(numbers);
            else if (selected == 1) fillManuallyVector(numbers);
            else if (selected == 2) {
                clearScreen();
                showConsoleCursor(true);
                cout << "Enter delay (ms): ";
                cin >> delayMs;
                showConsoleCursor(false);
            }
            else if (selected == 3) {
                manualMode = false;
                int totalSteps = 0;
                int totalSwaps = 0;
                int n = numbers.size();

                // --- SELECTION SORT LOGIC ---
                for (int i = 0; i < n - 1; i++) {
                    int minIdx = i;
                    for (int j = i + 1; j < n; j++) {
                        totalSteps++;

                        // Handle Input / Auto-Manual Switch
                        if (!manualMode && _kbhit()) if (_getch() == 13) manualMode = true;

                        if (!manualMode) {
                            this_thread::sleep_for(chrono::milliseconds(delayMs));
                        } else {
                            setTextColor(12);
                            setCursorPosition(0, 8);
                            cout << "[MANUAL MODE] Hold ENTER to advance step-by-step...";
                            while ((GetAsyncKeyState(VK_RETURN) & 0x8000) == 0) {
                                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { i = n; j = n; break; }
                                this_thread::sleep_for(chrono::milliseconds(10));
                            }
                            this_thread::sleep_for(chrono::milliseconds(delayMs));
                        }

                        // Visualization: Highlight current minIdx and the scanner j
                        clearScreen();
                        cout << (manualMode ? "--- Selection Sort (Manual) ---" : "--- Selection Sort (Auto) ---") << endl;
                        cout << "Scanning for minimum element..." << endl;
                        cout << "Steps: " << totalSteps << " | Swaps: " << totalSwaps << endl;
                        drawChart(numbers, minIdx, j);

                        if (numbers[j] < numbers[minIdx]) {
                            minIdx = j;
                        }
                    }

                    // Perform the swap once per outer loop
                    if (minIdx != i) {
                        swap(numbers[i], numbers[minIdx]);
                        totalSwaps++;

                        clearScreen();
                        cout << "--- Swapping Minimum to Position " << i << " ---" << endl;
                        drawChart(numbers, i, minIdx);
                        this_thread::sleep_for(chrono::milliseconds(delayMs + 100));
                    }
                }

                while (_kbhit()) _getch();

                // Final Results
                clearScreen();
                setTextColor(10);
                cout << "========================================" << endl;
                cout << "         SORTING COMPLETE               " << endl;
                cout << "========================================" << endl;
                setTextColor(7);
                cout << " Total Elements   : " << numbers.size() << endl;
                cout << " Total Comparisons: " << totalSteps << endl;
                cout << " Total Swaps      : " << totalSwaps << endl;
                cout << "========================================" << endl;
                drawChart(numbers);
                _getch();
            }
            else if (selected == 4) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void insertionSortMenu() {
    vector<string> options = {
        "Randomize", "Fill Manually", "Set Delay (ms)", "Start", "Back"
    };

    vector<int> numbers;
    int delayMs = 200;
    bool manualMode = false;
    randomizeVector(numbers);

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Insertion Sort Menu ---" << endl;
        cout << "Current Delay: " << delayMs << "ms" << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 9);
        cout << "Current Data State:";
        drawChart(numbers);

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) randomizeVector(numbers);
            else if (selected == 1) fillManuallyVector(numbers);
            else if (selected == 2) {
                clearScreen();
                showConsoleCursor(true);
                cout << "Enter delay (ms): ";
                cin >> delayMs;
                showConsoleCursor(false);
            }
            else if (selected == 3) {
                manualMode = false;
                int totalSteps = 0;
                int totalSwaps = 0; // In Insertion Sort, these are technically "shifts"
                int n = numbers.size();

                // --- INSERTION SORT LOGIC ---
                for (int i = 1; i < n; i++) {
                    int keyVal = numbers[i];
                    int j = i - 1;

                    // We visualize the "key" we are currently trying to insert
                    while (j >= 0) {
                        totalSteps++;

                        // Handle Input / Auto-Manual Switch
                        if (!manualMode && _kbhit()) if (_getch() == 13) manualMode = true;

                        if (!manualMode) {
                            this_thread::sleep_for(chrono::milliseconds(delayMs));
                        } else {
                            setTextColor(12);
                            setCursorPosition(0, 8);
                            cout << "[MANUAL MODE] Hold ENTER to advance step-by-step...";
                            while ((GetAsyncKeyState(VK_RETURN) & 0x8000) == 0) {
                                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { i = n; j = -1; break; }
                                this_thread::sleep_for(chrono::milliseconds(10));
                            }
                            this_thread::sleep_for(chrono::milliseconds(delayMs));
                        }

                        clearScreen();
                        cout << (manualMode ? "--- Insertion Sort (Manual) ---" : "--- Insertion Sort (Auto) ---") << endl;
                        cout << "Comparing element " << keyVal << " with " << numbers[j] << endl;
                        cout << "Steps: " << totalSteps << " | Shifts: " << totalSwaps << endl;
                        drawChart(numbers, j, j + 1);

                        if (numbers[j] > keyVal) {
                            // Shift element forward
                            numbers[j + 1] = numbers[j];
                            totalSwaps++;
                            j--;

                            // Visualize the shift
                            clearScreen();
                            cout << "--- Shifting Element Forward ---" << endl;
                            drawChart(numbers, j + 1, j + 2);
                        } else {
                            break; // Found the right spot
                        }
                    }
                    numbers[j + 1] = keyVal;
                }

                // Flush input buffer to prevent skipping
                while (_kbhit()) _getch();

                // Final Results
                clearScreen();
                setTextColor(10);
                cout << "========================================" << endl;
                cout << "         SORTING COMPLETE               " << endl;
                cout << "========================================" << endl;
                setTextColor(7);
                cout << " Total Elements   : " << numbers.size() << endl;
                cout << " Total Comparisons: " << totalSteps << endl;
                cout << " Total Shifts     : " << totalSwaps << endl;
                cout << "========================================" << endl;
                drawChart(numbers);

                setTextColor(14);
                cout << "\nPress any key to return to menu...";
                _getch();
            }
            else if (selected == 4) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void bogoSortMenu() {
    vector<string> options = {
        "Randomize", "Fill Manually", "Set Delay (ms)", "Start", "Back"
    };

    vector<int> numbers;
    int delayMs = 10; // Bogo sort is usually better with a very low delay
    randomizeVector(numbers);

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Bogo Sort Menu ---" << endl;
        cout << "Current Delay: " << delayMs << "ms" << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 9);
        cout << "Current Data State:";
        drawChart(numbers);

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) randomizeVector(numbers);
            else if (selected == 1) fillManuallyVector(numbers);
            else if (selected == 2) {
                clearScreen();
                showConsoleCursor(true);
                cout << "Enter delay (ms): ";
                cin >> delayMs;
                showConsoleCursor(false);
            }
            else if (selected == 3) {
                long long attempts = 0;
                bool isSorted = false;
                bool cancelled = false;

                // --- BOGO SORT LOOP ---
                while (!isSorted) {
                    attempts++;

                    // Check if list is sorted
                    isSorted = true;
                    for (size_t i = 0; i < numbers.size() - 1; i++) {
                        if (numbers[i] > numbers[i + 1]) {
                            isSorted = false;
                            break;
                        }
                    }

                    if (isSorted) break;

                    // Visualization
                    clearScreen();
                    setTextColor(12); // Red
                    cout << "--- BOGO SORTING ---" << endl;
                    setTextColor(7);
                    cout << "Attempt: " << attempts << endl;
                    cout << "PRESS ENTER TO CANCEL" << endl;
                    drawChart(numbers);

                    // Shuffle the vector
                    static std::default_random_engine rng(time(0));
                    std::shuffle(numbers.begin(), numbers.end(), rng);

                    // Handle Interruption (ENTER to Cancel)
                    if (_kbhit()) {
                        int ch = _getch();
                        if (ch == 13) { // Enter Key
                            cancelled = true;
                            break;
                        }
                    }

                    if (delayMs > 0) this_thread::sleep_for(chrono::milliseconds(delayMs));
                }

                // Flush buffer
                while (_kbhit()) _getch();

                clearScreen();
                if (cancelled) {
                    setTextColor(12);
                    cout << "Bogo Sort was cancelled by user after " << attempts << " attempts." << endl;
                } else {
                    setTextColor(10); // Green
                    cout << "========================================" << endl;
                    cout << "           BOGO SORT SUCCESSFUL       " << endl;
                    cout << "========================================" << endl;
                    setTextColor(7);
                    cout << " Total Elements : " << numbers.size() << endl;
                    cout << " Total Shuffles : " << attempts << endl;
                    cout << "========================================" << endl;
                }

                drawChart(numbers);
                setTextColor(14);
                cout << "\nPress any key to return...";
                _getch();
            }
            else if (selected == 4) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void sequentialSearchMenu() {
    vector<string> options = {
        "Randomize Data", "Fill Manually", "Set Target Value", "Set Delay (ms)", "Start Search", "Back"
    };

    vector<int> numbers;
    int delayMs = 200;
    int target = 7; // Default search target
    randomizeVector(numbers);

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Sequential Search Menu ---" << endl;
        cout << "Target Value: " << target << " | Delay: " << delayMs << "ms" << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 10);
        cout << "Current Data State:";
        drawChart(numbers);

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) randomizeVector(numbers);
            else if (selected == 1) fillManuallyVector(numbers);
            else if (selected == 2) {
                clearScreen();
                showConsoleCursor(true);
                cout << "Enter value to search for: ";
                cin >> target;
                showConsoleCursor(false);
            }
            else if (selected == 3) {
                clearScreen();
                showConsoleCursor(true);
                cout << "Enter delay (ms): ";
                cin >> delayMs;
                showConsoleCursor(false);
            }
            else if (selected == 4) {
                bool found = false;
                int foundIdx = -1;

                for (int i = 0; i < numbers.size(); i++) {
                    clearScreen();
                    cout << "--- Searching for: " << target << " ---" << endl;
                    cout << "Checking index: " << i << " (Value: " << numbers[i] << ")" << endl;

                    // Highlight the current element being checked
                    drawChart(numbers, i, -1);

                    if (numbers[i] == target) {
                        found = true;
                        foundIdx = i;
                        break;
                    }

                    this_thread::sleep_for(chrono::milliseconds(delayMs));

                    // Allow early exit with Enter
                    if (_kbhit()) if (_getch() == 13) break;
                }

                // Final Results
                while (_kbhit()) _getch(); // Flush
                clearScreen();
                if (found) {
                    setTextColor(10); // Green
                    cout << "TARGET FOUND!" << endl;
                    cout << "Value " << target << " located at index " << foundIdx << "." << endl;
                    drawChart(numbers, foundIdx, -1); // Keep the found one highlighted
                } else {
                    setTextColor(12); // Red
                    cout << "TARGET NOT FOUND." << endl;
                    cout << "Value " << target << " is not in the current data set." << endl;
                    drawChart(numbers);
                }

                setTextColor(14);
                cout << "\nPress any key to return to menu...";
                _getch();
            }
            else if (selected == 5) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void binarySearchMenu() {
    vector<string> options = {
        "Add Value (Auto-Sorts)", "Search Value (Visualize)",
        "Fill Random (Sorted)", "Clear Data", "Back"
    };

    vector<int> data;
    int maxCapacity = 14; // Width fits nicely on screen
    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Binary Search Visualization (O(log n)) ---" << endl;
        cout << "Size: " << data.size() << "/" << maxCapacity << endl;

        // --- DRAW MENU ---
        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        // --- DRAW CURRENT DATA ---
        setTextColor(14); // Yellow
        setCursorPosition(0, 8);
        cout << "Sorted Data State:" << endl << endl;

        if (data.empty()) {
            setTextColor(8);
            cout << " [ Empty Dataset ]";
        } else {
            cout << " Index: ";
            for(size_t i=0; i<data.size(); i++) {
                setTextColor(8);
                cout << i << "\t"; // Tab spacing for alignment
            }
            cout << endl << " Value: ";
            for(size_t i=0; i<data.size(); i++) {
                setTextColor(15); // Bright White
                cout << data[i] << "\t";
            }
        }

        // --- INPUT HANDLING ---
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {

            // OPTION 0: ADD VALUE
            if (selected == 0) {
                if (data.size() < maxCapacity) {
                    clearScreen(); showConsoleCursor(true);
                    int val;
                    cout << "Enter value to add: ";
                    if (cin >> val) {
                        data.push_back(val);
                        // CRITICAL: Binary Search requires sorted data
                        sort(data.begin(), data.end());
                    }
                    showConsoleCursor(false);
                }
            }
            // OPTION 1: SEARCH (VISUALIZATION)
            else if (selected == 1) {
                if (!data.empty()) {
                    clearScreen(); showConsoleCursor(true);
                    int target;
                    cout << "Enter value to search: ";
                    cin >> target;
                    showConsoleCursor(false);

                    // --- VISUALIZATION LOOP ---
                    int left = 0;
                    int right = data.size() - 1;
                    bool found = false;
                    int step = 1;

                    while (left <= right) {
                        int mid = left + (right - left) / 2;

                        // Draw Frame
                        clearScreen();
                        setTextColor(3);
                        cout << "--- Searching for " << target << " (Step " << step++ << ") ---" << endl << endl;

                        // Draw Indices
                        cout << "       ";
                        for(size_t i=0; i<data.size(); i++) {
                             // Color the L, M, R indicators
                             if (i == mid) setTextColor(14);      // Yellow for Mid
                             else if (i == left) setTextColor(11); // Cyan for Left
                             else if (i == right) setTextColor(11);// Cyan for Right
                             else setTextColor(8);

                             // Print markers above numbers
                             if(i == left) cout << "L\t";
                             else if(i == right) cout << "R\t";
                             else if(i == mid) cout << "M\t";
                             else cout << "\t";
                        }
                        cout << endl;

                        // Draw Values
                        cout << " Value: ";
                        for(size_t i=0; i<data.size(); i++) {
                            if (i == mid) setTextColor(224); // Black on Yellow for Mid
                            else if (i >= left && i <= right) setTextColor(15); // Active Range
                            else setTextColor(8); // Grayed out (inactive)
                            cout << data[i] << "\t";
                        }
                        cout << endl << endl;

                        setTextColor(7);
                        cout << " Checking Index [" << mid << "]: " << data[mid] << endl;

                        if (data[mid] == target) {
                            cout << endl;
                            setTextColor(10); // Green
                            cout << " >> FOUND TARGET AT INDEX " << mid << "!" << endl;
                            found = true;
                            _getch(); // Wait for user
                            break;
                        }

                        if (data[mid] < target) {
                            cout << " " << data[mid] << " < " << target << " -> Ignore Left Half";
                            left = mid + 1;
                        } else {
                            cout << " " << data[mid] << " > " << target << " -> Ignore Right Half";
                            right = mid - 1;
                        }

                        cout << "\n (Press any key for next step...)";
                        _getch();
                    }

                    if (!found) {
                        cout << endl;
                        setTextColor(12); // Red
                        cout << " >> TARGET NOT FOUND." << endl;
                        _getch();
                    }
                }
            }
            // OPTION 2: FILL RANDOM
            else if (selected == 2) {
                data.clear();
                srand(time(0));
                int count = 5 + (rand() % (maxCapacity - 5)); // Random size 5 to max
                for(int i=0; i<count; i++) {
                    data.push_back(rand() % 100);
                }
                sort(data.begin(), data.end());
            }
            // OPTION 3: CLEAR
            else if (selected == 3) {
                data.clear();
            }
            // OPTION 4: BACK
            else if (selected == 4) {
                running = false;
            }
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void stupidSearchMenu() {
    vector<string> options = {
        "Randomize Data", "Fill Manually", "Set Target Value", "Set Delay (ms)", "Start Search", "Back"
    };

    vector<int> numbers;
    int delayMs = 100;
    int target = 7;
    randomizeVector(numbers);

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3);
        cout << "--- Stupid Search (Random Guessing) ---" << endl;
        cout << "Target Value: " << target << " | Delay: " << delayMs << "ms" << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 10);
        cout << "Current Data State:";
        drawChart(numbers);

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) randomizeVector(numbers);
            else if (selected == 1) fillManuallyVector(numbers);
            else if (selected == 2) {
                clearScreen(); showConsoleCursor(true);
                cout << "Target: "; cin >> target;
                showConsoleCursor(false);
            }
            else if (selected == 3) {
                clearScreen(); showConsoleCursor(true);
                cout << "Delay (ms): "; cin >> delayMs;
                showConsoleCursor(false);
            }
            else if (selected == 4) {
                bool found = false;
                int attempts = 0;
                while (!found) {
                    attempts++;
                    int guess = rand() % numbers.size();
                    clearScreen();
                    cout << "--- Stupid Search: Attempt " << attempts << " ---" << endl;
                    cout << "Guessing Index: " << guess << " (Value: " << numbers[guess] << ")" << endl;
                    cout << "HOLD ENTER TO CANCEL" << endl;

                    drawChart(numbers, guess, -1);

                    if (numbers[guess] == target) { found = true; break; }

                    this_thread::sleep_for(chrono::milliseconds(delayMs));
                    if (_kbhit()) if (_getch() == 13) break;
                }

                while (_kbhit()) _getch();
                clearScreen();
                if (found) {
                    setTextColor(10); cout << "FOUND AFTER " << attempts << " GUESSES!" << endl;
                } else {
                    setTextColor(12); cout << "SEARCH CANCELLED." << endl;
                }
                drawChart(numbers);
                _getch();
            }
            else if (selected == 5) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void stackMenu() {
    vector<string> options = {
        "Push (Add Value)", "Pop (Remove Value)", "Clear Stack", "Back"
    };

    vector<int> stackData;
    int maxCapacity = 10;
    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3); // Cyan
        cout << "--- Stack Visualization (LIFO) ---" << endl;
        cout << "Capacity: " << stackData.size() << "/" << maxCapacity << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        // --- STACK VISUALIZATION AREA ---
        setTextColor(14); // Yellow
        setCursorPosition(0, 8);
        cout << "Stack State (Bottom -> Top):" << endl << endl;

        setTextColor(7);
        cout << "  ";
        if (stackData.empty()) {
            cout << "[ Empty Stack ]";
        } else {
            for (size_t i = 0; i < stackData.size(); i++) {
                if (i == stackData.size() - 1) setTextColor(10); // Green for Top
                else setTextColor(240); // White for body

                cout << " [" << stackData[i] << "] ";
                setTextColor(7);
                if (i < stackData.size() - 1) cout << "->";
            }
            cout << " <--- TOP";
        }

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) { // PUSH
                if (stackData.size() < maxCapacity) {
                    clearScreen();
                    showConsoleCursor(true);
                    int val;
                    cout << "Enter value to Push: ";
                    if (cin >> val) stackData.push_back(val);
                    showConsoleCursor(false);
                }
            }
            else if (selected == 1) { // POP
                if (!stackData.empty()) {
                    stackData.pop_back();
                }
            }
            else if (selected == 2) { // CLEAR
                stackData.clear();
            }
            else if (selected == 3) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}
void queueMenu() {
    vector<string> options = {
        "Enqueue (Add)", "Dequeue (Remove)", "Clear Queue", "Back"
    };

    deque<int> queueData;
    int maxCapacity = 8;
    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3);
        cout << "--- Queue Visualization (FIFO) ---" << endl;
        cout << "Capacity: " << queueData.size() << "/" << maxCapacity << endl;

        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        setTextColor(14);
        setCursorPosition(0, 8);
        cout << "Queue State (Exit <--- Entrance):" << endl << endl;

        setTextColor(7);
        cout << "EXIT <--- ";
        if (queueData.empty()) {
            cout << "[ Empty Queue ]";
        } else {
            for (size_t i = 0; i < queueData.size(); i++) {
                if (i == 0) setTextColor(10);
                else setTextColor(240);

                cout << " [" << queueData[i] << "] ";
                setTextColor(7);
            }
        }
        cout << " <--- ENTRANCE";

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {
            if (selected == 0) { // ENQUEUE
                if (queueData.size() < maxCapacity) {
                    clearScreen();
                    showConsoleCursor(true);
                    int val;
                    cout << "Enter value to Enqueue: ";
                    if (cin >> val) queueData.push_back(val);
                    showConsoleCursor(false);
                }
            }
            else if (selected == 1) { // DEQUEUE
                if (!queueData.empty()) {
                    queueData.pop_front();
                }
            }
            else if (selected == 2) { // CLEAR
                queueData.clear();
            }
            else if (selected == 3) running = false;
        }
        else if (key == KeyInput::EscKey) running = false;
    }
}

void singleLinkedListMenu() {
    // 1. Define the Node structure for the Linked List
    struct Node {
        int data;
        Node* next;
    };

    // 2. Initialize List State
    Node* head = nullptr;
    int currentSize = 0;
    const int maxCapacity = 7; // Limited to keep visualization on screen

    vector<string> options = {
        "Push Front (Add Head)", "Push Back (Add Tail)",
        "Pop Front (Delete Head)", "Pop Back (Delete Tail)",
        "Clear List", "Back"
    };

    int totalOptions = options.size();
    int selected = 0;
    bool running = true;

    while (running) {
        clearScreen();
        showConsoleCursor(false);
        setCursorPosition(0, 0);

        setTextColor(3);
        cout << "--- Single Linked List (Raw Pointers) ---" << endl;
        cout << "Nodes: " << currentSize << "/" << maxCapacity << endl;

        // --- DRAW MENU ---
        for (int i = 0; i < totalOptions; i++) {
            if (i == selected) setTextColor(240);
            else setTextColor(7);
            cout << " [" << i + 1 << "] " << options[i] << "    " << endl;
        }

        // --- DRAW VISUALIZATION ---
        setTextColor(14);
        setCursorPosition(0, 9);
        cout << "Visual Representation:" << endl << endl;

        setTextColor(11); // Cyan for pointers
        cout << "HEAD ";

        if (head == nullptr) {
            setTextColor(8); // Gray
            cout << "-> NULL";
        }
        else {
            Node* temp = head;
            int index = 0;

            // Traverse the list using pointers
            while (temp != nullptr) {
                setTextColor(11); // Arrow color
                cout << "-> ";

                // Color logic: Green for Head, Red for Tail, White for Body
                if (index == 0) setTextColor(10);
                else if (temp->next == nullptr) setTextColor(12);
                else setTextColor(240);

                cout << "[" << temp->data << "]";

                // Move to next node
                temp = temp->next;
                index++;
            }

            setTextColor(11);
            cout << " -> ";
            setTextColor(8);
            cout << "NULL";
        }

        // --- INPUT HANDLING ---
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KeyInput::UpArrow) selected = (selected - 1 + totalOptions) % totalOptions;
            else if (key == KeyInput::DownArrow) selected = (selected + 1) % totalOptions;
        }
        else if (key == KeyInput::EnterKey) {

            // Helper to get input
            auto getVal = []() {
                clearScreen(); showConsoleCursor(true);
                int v; cout << "Enter Value: ";
                if(cin >> v) return v; return -1;
            };

            // OPTION 0: PUSH FRONT
            if (selected == 0) {
                if (currentSize < maxCapacity) {
                    int val = getVal();
                    if (val != -1) {
                        Node* newNode = new Node{val, head}; // Point new node to current head
                        head = newNode; // Update head
                        currentSize++;
                    }
                }
            }
            // OPTION 1: PUSH BACK
            else if (selected == 1) {
                if (currentSize < maxCapacity) {
                    int val = getVal();
                    if (val != -1) {
                        Node* newNode = new Node{val, nullptr};
                        if (head == nullptr) {
                            head = newNode;
                        } else {
                            // Traverse to find the last node
                            Node* temp = head;
                            while (temp->next != nullptr) {
                                temp = temp->next;
                            }
                            temp->next = newNode;
                        }
                        currentSize++;
                    }
                }
            }
            // OPTION 2: POP FRONT
            else if (selected == 2) {
                if (head != nullptr) {
                    Node* temp = head;
                    head = head->next; // Move head to next
                    delete temp; // Free memory
                    currentSize--;
                }
            }
            // OPTION 3: POP BACK
            else if (selected == 3) {
                if (head != nullptr) {
                    if (head->next == nullptr) {
                        // Only one element
                        delete head;
                        head = nullptr;
                    } else {
                        // Traverse to second-to-last node
                        Node* temp = head;
                        while (temp->next->next != nullptr) {
                            temp = temp->next;
                        }
                        delete temp->next; // Delete the last node
                        temp->next = nullptr; // Set second-to-last as new tail
                    }
                    currentSize--;
                }
            }
            // OPTION 4: CLEAR
            else if (selected == 4) {
                while (head != nullptr) {
                    Node* temp = head;
                    head = head->next;
                    delete temp;
                }
                currentSize = 0;
            }
            // OPTION 5: BACK
            else if (selected == 5) {
                running = false;
            }
            showConsoleCursor(false);
        }
        else if (key == KeyInput::EscKey) running = false;
    }

    // Cleanup before exiting function to prevent memory leaks
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
