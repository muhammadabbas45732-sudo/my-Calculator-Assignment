
#include "raylib.h"
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

string display = "0";
double firstNumber = 0;
char operation = '\0';
bool newNumber = true;

void calculate()
{
    double secondNumber = stod(display);
    double result = 0;

    if (operation == '+')
        result = firstNumber + secondNumber;

    else if (operation == '-')
        result = firstNumber - secondNumber;

    else if (operation == '*')
        result = firstNumber * secondNumber;

    else if (operation == '/')
    {
        if (secondNumber == 0)
        {
            display = "Error";
            operation = '\0';
            newNumber = true;
            return;
        }
        result = firstNumber / secondNumber;
    }

    ostringstream output;
    output << setprecision(10) << result;
    display = output.str();

    operation = '\0';
    newNumber = true;
}

void buttonAction(string value)
{
    if (value == "C")
    {
        display = "0";
        firstNumber = 0;
        operation = '\0';
        newNumber = true;
    }
    else if (value == "DEL")
    {
        if (!newNumber && display != "Error")
        {
            if (display.length() > 1)
                display.pop_back();
            else
                display = "0";
        }
    }
    else if (value == ".")
    {
        if (display == "Error")
            display = "0";

        if (newNumber)
        {
            display = "0.";
            newNumber = false;
        }
        else if (display.find('.') == string::npos)
        {
            display += ".";
        }
    }
    else if (value == "+" || value == "-" ||
             value == "*" || value == "/")
    {
        if (display == "Error")
            return;

        if (operation != '\0' && !newNumber)
            calculate();

        if (display == "Error")
            return;

        firstNumber = stod(display);
        operation = value[0];
        newNumber = true;
    }
    else if (value == "=")
    {
        if (operation != '\0' && !newNumber)
            calculate();
    }
    else
    {
        if (display == "Error")
            display = "0";

        if (newNumber || display == "0")
        {
            display = value;
            newNumber = false;
        }
        else if (display.length() < 15)
        {
            display += value;
        }
    }
}

int main()
{
    const int screenWidth = 400;
    const int screenHeight = 550;

    InitWindow(screenWidth, screenHeight, "C++ GUI Calculator");
    SetTargetFPS(60);

    string buttons[4][4] = {
        {"C", "DEL", "/", "*"},
        {"7", "8", "9", "-"},
        {"4", "5", "6", "+"},
        {"1", "2", "3", "="}
    };

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        BeginDrawing();
        ClearBackground(Color{25, 28, 40, 255});

        DrawText("MY CALCULATOR", 90, 25, 24, RAYWHITE);

        // Display screen
        DrawRectangleRounded(
            Rectangle{25, 75, 350, 90},
            0.12f, 10, Color{45, 50, 67, 255}
        );

        DrawText(
            display.c_str(),
            345 - MeasureText(display.c_str(), 35),
            100, 35, GREEN
        );

        // Calculator buttons
        for (int row = 0; row < 4; row++)
        {
            for (int col = 0; col < 4; col++)
            {
                int x = 25 + col * 90;
                int y = 190 + row * 75;

                Rectangle button = {
                    (float)x, (float)y, 78, 62
                };

                bool hover = CheckCollisionPointRec(mouse, button);

                Color buttonColor = Color{55, 62, 82, 255};

                if (buttons[row][col] == "C")
                    buttonColor = RED;
                else if (buttons[row][col] == "=" ||
                         buttons[row][col] == "+" ||
                         buttons[row][col] == "-" ||
                         buttons[row][col] == "*" ||
                         buttons[row][col] == "/")
                    buttonColor = Color{40, 120, 180, 255};

                if (hover)
                    buttonColor = Color{100, 110, 140, 255};

                DrawRectangleRounded(button, 0.2f, 8, buttonColor);

                int textWidth = MeasureText(
                    buttons[row][col].c_str(), 25
                );

                DrawText(
                    buttons[row][col].c_str(),
                    x + (78 - textWidth) / 2,
                    y + 17,
                    25,
                    RAYWHITE
                );

                if (hover &&
                    IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    buttonAction(buttons[row][col]);
                }
            }
        }

        // Bottom row
        Rectangle zeroButton = {25, 495, 168, 40};
        Rectangle dotButton = {205, 495, 78, 40};

        bool zeroHover = CheckCollisionPointRec(mouse, zeroButton);
        bool dotHover = CheckCollisionPointRec(mouse, dotButton);

        DrawRectangleRounded(
            zeroButton, 0.2f, 8,
            zeroHover ? GRAY : Color{55, 62, 82, 255}
        );

        DrawRectangleRounded(
            dotButton, 0.2f, 8,
            dotHover ? GRAY : Color{55, 62, 82, 255}
        );

        DrawText("0", 98, 503, 25, RAYWHITE);
        DrawText(".", 236, 503, 25, RAYWHITE);

        if (zeroHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            buttonAction("0");

        if (dotHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            buttonAction(".");

        DrawText("C++ GUI PROJECT", 125, 535, 12, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
