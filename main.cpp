/**
 * @file main.cpp
 * @brief Simulates the Cascade DOS virus's falling-character effect
 *        in the Windows console without malicious behavior.
 *
 * @author Koorosh Nobakhtfar
 * @date 2026-11-19
 *
 * Copyright (C) 2026 Koorosh Nobakhtfar
 * SPDX-License-Identifier: GPL-3.0-only
 */

#include <windows.h>
#include <conio.h>

#include <atomic>
#include <iostream>
#include <random>
#include <vector>

namespace {
    // Animation delay in milliseconds.
    constexpr DWORD frameDelay = 12;

    // Shared flag for handling console interruptions.
    std::atomic_bool interrupted{false};

    // Handle Ctrl+C and Ctrl+Break without terminating immediately.
    BOOL WINAPI handleInterrupt(const DWORD signal) {
        if (signal == CTRL_C_EVENT || signal == CTRL_BREAK_EVENT) {
            interrupted = true;
            return TRUE;
        }
        return FALSE;
    }
}

int main() {
    // Obtain the console handle and its current state.
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info{};
    CONSOLE_CURSOR_INFO cursor{};

    if (!GetConsoleScreenBufferInfo(console, &info) ||
        !GetConsoleCursorInfo(console, &cursor)) {
        std::cerr << "Unable to access console.\n";
        return 1;
    }

    // Determine the dimensions of the visible console window.
    const SMALL_RECT window = info.srWindow;
    const int width = window.Right - window.Left + 1;
    const int height = window.Bottom - window.Top + 1;

    const COORD bufferSize{
        static_cast<SHORT>(width),
        static_cast<SHORT>(height)
    };

    constexpr COORD origin{0, 0};

    // Save the original screen contents for later restoration.
    std::vector<CHAR_INFO> original(width * height);

    SMALL_RECT region = window;

    if (!ReadConsoleOutputW(
            console,
            original.data(),
            bufferSize,
            origin,
            &region)) {
        std::cerr << "Unable to read console contents.\n";
        return 1;
    }

    // Restore the original screen and cursor when leaving main().
    struct ScreenGuard {
        HANDLE console;
        SMALL_RECT window;
        COORD size;
        const std::vector<CHAR_INFO>& original;
        CONSOLE_CURSOR_INFO cursor;

        ~ScreenGuard() {
            SMALL_RECT region = window;
            WriteConsoleOutputW(
                console,
                original.data(),
                size,
                COORD{0, 0},
                &region
            );
            SetConsoleCursorInfo(console, &cursor);
        }
    } guard{console, window, bufferSize, original, cursor};

    // Register the interruption handler before modifying the console.
    if (!SetConsoleCtrlHandler(handleInterrupt, TRUE)) {
        std::cerr << "Unable to register the console control handler.\n";
        return 1;
    }

    // Hide the cursor during the animation.
    CONSOLE_CURSOR_INFO hiddenCursor = cursor;
    hiddenCursor.bVisible = FALSE;
    SetConsoleCursorInfo(console, &hiddenCursor);

    // Write a character at a position relative to the visible window.
    auto draw = [&](int x, int y, CHAR_INFO character) {
        SMALL_RECT area{
            static_cast<SHORT>(window.Left + x),
            static_cast<SHORT>(window.Top + y),
            static_cast<SHORT>(window.Left + x),
            static_cast<SHORT>(window.Top + y)
        };

        WriteConsoleOutputW(
            console,
            &character,
            COORD{1, 1},
            COORD{0, 0},
            &area
        );
    };

    // Create an empty cell while preserving its original attributes.
    auto blank = [&](int x, int y) {
        CHAR_INFO cell = original[y * width + x];
        cell.Char.UnicodeChar = L' ';
        return cell;
    };

    // Collect printable ASCII characters in each column,
    // ordered from bottom to top.
    std::vector<std::vector<int>> columns(width);
    std::vector<int> active;

    for (int x = 0; x < width; ++x) {
        for (int y = height - 1; y >= 0; --y) {
            wchar_t ch =
                original[y * width + x].Char.UnicodeChar;

            if (ch >= L'!' && ch <= L'~') {
                columns[x].push_back(y);
            }
        }

        // Track columns containing characters that can fall.
        if (!columns[x].empty()) {
            active.push_back(x);
        }
    }

    // Track the next character and the number of settled
    // characters in each column.
    std::vector<size_t> next(width, 0);
    std::vector<int> settled(width, 0);

    // Initialize the random generator for column selection.
    std::mt19937 rng(std::random_device{}());

    // Continue until all characters are processed or interrupted.
    while (!active.empty() && !interrupted) {
        // Allow the user to exit by pressing Escape.
        if (_kbhit() && _getch() == 27) {
            interrupted = true;
            break;
        }

        // Select a random active column.
        std::uniform_int_distribution<size_t> distribution(
            0, active.size() - 1
        );

        size_t index = distribution(rng);
        int x = active[index];

        // Select the lowest remaining character and determine
        // its destination above the characters already settled.
        int source = columns[x][next[x]++];
        int destination = height - 1 - settled[x]++;

        // Remove columns once all their characters are processed.
        if (next[x] == columns[x].size()) {
            active[index] = active.back();
            active.pop_back();
        }

        // Skip characters already at or below their destination.
        if (destination <= source) {
            continue;
        }

        CHAR_INFO letter = original[source * width + x];

        // Erase the character from its original position.
        draw(x, source, blank(x, source));

        // Animate the character falling toward its destination.
        for (int y = source + 1;
             y <= destination && !interrupted;
             ++y) {

            draw(x, y, letter);
            Sleep(frameDelay);

            // Erase intermediate positions, leaving the final
            // character in place to form a stack.
            if (y < destination) {
                draw(x, y, blank(x, y));
            }
        }
    }

    // ScreenGuard restores the original console state here.
    return 0;
}
