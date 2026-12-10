#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

#include "ColorManager.h"

namespace
{
    // Color input constants
    constexpr int COLOR_VALUE_COUNT = 2;
    constexpr int RED_INDEX = 0;
    constexpr int GREEN_INDEX = 1;

    constexpr int MIN_COLOR_VALUE = 0;
    constexpr int MAX_COLOR_VALUE = 255;

    // Vision mode choices
    constexpr int REGULAR_VISION_CHOICE = 1;
    constexpr int PROTANOPIA_CHOICE = 2;
    constexpr int TRITANOPIA_CHOICE = 3;

    // Repeat program choices
    constexpr char YES_LOWERCASE = 'y';
    constexpr char YES_UPPERCASE = 'Y';
}

int main()
{
    // Declare program variables
    int visionModeChoice = 0;
    char analyzeAgain = YES_LOWERCASE;

    std::string visionMode;
    std::string problem;
    std::string whyItMatters;
    std::string suggestion;

    // Display program title
    std::cout << "===== COLOR ACCESSIBILITY ANALYSIS AND FEEDBACK =====\n";

    // Repeat the program while the user wants to continue
    while (analyzeAgain == YES_LOWERCASE ||
           analyzeAgain == YES_UPPERCASE)
    {
        // Declare color values
        int colorValues[COLOR_VALUE_COUNT];

        // Collect red and green values
        std::cout << "\nEnter a red value (0-255): ";

        if (!(std::cin >> colorValues[RED_INDEX]))
        {
            std::cout << "Invalid input. Please enter a number.\n";
            return EXIT_FAILURE;
        }

        std::cout << "Enter a green value (0-255): ";

        if (!(std::cin >> colorValues[GREEN_INDEX]))
        {
            std::cout << "Invalid input. Please enter a number.\n";
            return EXIT_FAILURE;
        }

        // Validate color values
        if (colorValues[RED_INDEX] < MIN_COLOR_VALUE ||
            colorValues[RED_INDEX] > MAX_COLOR_VALUE ||
            colorValues[GREEN_INDEX] < MIN_COLOR_VALUE ||
            colorValues[GREEN_INDEX] > MAX_COLOR_VALUE)
        {
            std::cout << "\nInvalid color values.\n";
            std::cout << "Enter numbers between 0 and 255.\n";
        }
        else
        {
            // Display entered color values
            std::cout << "\n===== ENTERED COLOR VALUES =====\n";

            for (int colorIndex = 0;
                 colorIndex < COLOR_VALUE_COUNT;
                 colorIndex++)
            {
                std::cout << "Color Value "
                          << colorIndex + 1 << ": "
                          << colorValues[colorIndex] << '\n';
            }

            // Create a ColorManager object
            ColorManager colorManager(colorValues[RED_INDEX],
                                      colorValues[GREEN_INDEX]);

            // Display vision mode choices
            std::cout << "\nChoose a vision mode:\n";
            std::cout << REGULAR_VISION_CHOICE
                      << ". Regular Vision\n";

            std::cout << PROTANOPIA_CHOICE
                      << ". Protanopia\n";

            std::cout << TRITANOPIA_CHOICE
                      << ". Tritanopia\n";

            std::cout << "Enter your choice: ";

            if (!(std::cin >> visionModeChoice))
            {
                std::cout << "Invalid input. Please enter a number.\n";
                return EXIT_FAILURE;
            }

            // Check the selected vision mode
            if (visionModeChoice >= REGULAR_VISION_CHOICE &&
                visionModeChoice <= TRITANOPIA_CHOICE)
            {
                // Analyze color accessibility
                colorManager.analyzeColors(
                    visionModeChoice,
                    visionMode,
                    problem,
                    whyItMatters,
                    suggestion
                );

                // Display the report in the console
                colorManager.writeFeedback(
                    std::cout,
                    visionMode,
                    problem,
                    whyItMatters,
                    suggestion
                );

                // Save the report to a text file
                std::ofstream outputFile(
                    "ColorVisionFeedback.txt",
                    std::ios::app
                );

                if (outputFile.is_open())
                {
                    colorManager.writeFeedback(
                        outputFile,
                        visionMode,
                        problem,
                        whyItMatters,
                        suggestion
                    );

                    outputFile.close();

                    std::cout << "\nFeedback saved successfully!\n";
                }
                else
                {
                    std::cout << "\nError opening feedback file.\n";
                }
            }
            else
            {
                std::cout << "\nInvalid vision mode.\n";
                std::cout << "Please select 1, 2, or 3.\n";
            }
        }

        // Ask the user whether to analyze another combination
        std::cout << "\nAnalyze another color combination? (y/n): ";

        if (!(std::cin >> analyzeAgain))
        {
            std::cout << "Invalid input.\n";
            return EXIT_FAILURE;
        }
    }

    // Display closing message
    std::cout << "\nThank you for using Color Vision Checker!\n";

    return EXIT_SUCCESS;
}