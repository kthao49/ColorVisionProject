
#include "ColorManager.h"
#include <cstdlib>

namespace
{
    // Color value constants
    constexpr int RED_INDEX = 0;
    constexpr int GREEN_INDEX = 1;
    constexpr int MAX_COLOR_VALUE = 255;

    // Brightness constants
    constexpr double RED_BRIGHTNESS_WEIGHT = 0.299;
    constexpr double GREEN_BRIGHTNESS_WEIGHT = 0.587;

    constexpr double HIGH_BRIGHTNESS_LIMIT = 170.0;
    constexpr double MEDIUM_BRIGHTNESS_LIMIT = 85.0;

    constexpr double MAX_TWO_CHANNEL_BRIGHTNESS =
        (RED_BRIGHTNESS_WEIGHT + GREEN_BRIGHTNESS_WEIGHT)
        * MAX_COLOR_VALUE;

    // Color difference warning 
    constexpr int COLOR_DIFFERENCE_WARNING = 25;

    // Vision mode choices
    constexpr int REGULAR_VISION_CHOICE = 1;
    constexpr int PROTANOPIA_CHOICE = 2;
    constexpr int TRITANOPIA_CHOICE = 3;
}

// Constructor
ColorManager::ColorManager(int redValue, int greenValue)
    : red(redValue), green(greenValue)
{
    // Store the color values in the vector
    colors.push_back(red);
    colors.push_back(green);
}

// Getter function 1
int ColorManager::getRed() const
{
    return red;
}

// Getter function 2
int ColorManager::getGreen() const
{
    return green;
}

// Analyze color accessibility
void ColorManager::analyzeColors(int visionModeChoice,
                                 std::string &visionMode,
                                 std::string &problem,
                                 std::string &whyItMatters,
                                 std::string &suggestion)
{
    // Declare and calculate brightness information
    double brightness = 0.0;
    double brightnessPercentage = 0.0;
    int colorDifference = 0;

    brightness = (RED_BRIGHTNESS_WEIGHT * red)
               + (GREEN_BRIGHTNESS_WEIGHT * green);

    brightnessPercentage =
        (brightness / MAX_TWO_CHANNEL_BRIGHTNESS) * 100.0;

    colorDifference = std::abs(red - green);

    // Display BRIGTHNESS PERCENTAGE 
    std::cout << "\n===== BRIGTHNESS PERCENTAGE =====\n";

    std::cout << "Brightness: "
              << brightness << '\n';

    std::cout << "Brightness Percentage: "
              << brightnessPercentage << "%\n";

    // Check the brightness level
    if (brightness >= HIGH_BRIGHTNESS_LIMIT)
    {
        std::cout << "Brightness Level: High\n";
    }
    else if (brightness >= MEDIUM_BRIGHTNESS_LIMIT)
    {
        std::cout << "Brightness Level: Medium\n";
    }
    else
    {
        std::cout << "Brightness Level: Low\n";
    }

    // Display color difference warning
    std::cout << "\n===== COLOR DIFFERENCE WARNING =====\n";

    std::cout << "Red Value: " << red << '\n';
    std::cout << "Green Value: " << green << '\n';
    std::cout << "Difference: " << colorDifference << '\n';

    // Check the numerical difference
    if (colorDifference <= COLOR_DIFFERENCE_WARNING)
    {
        std::cout << "Warning: These color values are very similar.\n";
        std::cout << "Consider choosing values with a greater difference.\n";
    }
    else
    {
        std::cout << "These color values have a larger numerical difference.\n";
    }

    // Select the vision mode and accessibility feedback
    if (visionModeChoice == REGULAR_VISION_CHOICE)
    {
        visionMode = "Regular Vision";

        problem = "Red and green colors can be difficult "
                  "to distinguish when they have similar "
                  "brightness levels.";

        whyItMatters = "Using red and green together can make "
                       "information harder to understand in "
                       "charts, graphs, and applications.";

        suggestion = "Choose colors with different brightness "
                     "levels. Use labels, symbols, and patterns "
                     "to make information easier to recognize.";
    }
    else if (visionModeChoice == PROTANOPIA_CHOICE)
    {
        visionMode = "Protanopia";

        problem = "Protanopia is a type of red-green color "
                  "vision deficiency. Red may appear darker "
                  "and can be difficult to distinguish from "
                  "certain green and brown colors.";

        whyItMatters = "Using only red and green can make "
                       "important information difficult to "
                       "understand in charts and applications.";

        suggestion = "Avoid relying only on red and green. "
                     "Use alternative colors with different "
                     "brightness levels, labels, and symbols.";
    }
    else if (visionModeChoice == TRITANOPIA_CHOICE)
    {
        visionMode = "Tritanopia";

        problem = "Tritanopia is a type of color vision "
                  "deficiency that makes it difficult to "
                  "distinguish certain blue and yellow colors.";

        whyItMatters = "Blue and yellow combinations can make "
                       "color-coded information harder to "
                       "understand for some users.";

        suggestion = "Avoid relying only on blue and yellow. "
                     "Use different brightness levels, labels, "
                     "and visual indicators.";
    }
    else
    {
        visionMode = "Invalid Mode";

        problem = "An invalid vision mode was selected.";

        whyItMatters = "The program cannot provide the "
                       "correct accessibility feedback.";

        suggestion = "Please select a valid vision mode.";
    }
}

// Generate the accessibility report
void ColorManager::writeFeedback(std::ostream &output,
                                 const std::string &visionMode,
                                 const std::string &problem,
                                 const std::string &whyItMatters,
                                 const std::string &suggestion) const
{
    // Declare and calculate report information
    double brightness = 0.0;
    double brightnessPercentage = 0.0;
    int colorDifference = 0;

    brightness = (RED_BRIGHTNESS_WEIGHT * red)
               + (GREEN_BRIGHTNESS_WEIGHT * green);

    brightnessPercentage =
        (brightness / MAX_TWO_CHANNEL_BRIGHTNESS) * 100.0;

    colorDifference = std::abs(red - green);

    // Display report heading
    output << "\n===== COLOR ACCESSIBILITY REPORT =====\n";

    output << "\nVision Mode: "
           << visionMode << '\n';

    // Display color details
    output << "\n===== COLOR DETAILS =====\n";

    output << "Red Value: "
           << colors[RED_INDEX] << '\n';

    output << "Green Value: "
           << colors[GREEN_INDEX] << '\n';

    // Display brightness information
    output << "\n===== BRIGHTNESS ANALYSIS =====\n";

    output << "Brightness: "
           << brightness << '\n';

    output << "Brightness Percentage: "
           << brightnessPercentage << "%\n";

    // Display color difference
    output << "\n===== COLOR DIFFERENCE WARNING =====\n";

    output << "Difference: "
           << colorDifference << '\n';

    if (colorDifference <= COLOR_DIFFERENCE_WARNING)
    {
        output << "Warning: These color values are very similar.\n";
    }
    else
    {
        output << "These color values have a larger numerical difference.\n";
    }

    // Display accessibility feedback
    output << "\nProblem:\n";
    output << problem << '\n';

    output << "\nWhy It Matters:\n";
    output << whyItMatters << '\n';

    output << "\nSuggested Improvement:\n";
    output << suggestion << '\n';

    // Display report summary
    output << "\n===== REPORT SUMMARY =====\n";

    output << "Vision Mode Analyzed: "
           << visionMode << '\n';

    output << "Red Value: " << red << '\n';
    output << "Green Value: " << green << '\n';

    output << "Brightness Percentage: "
           << brightnessPercentage << "%\n";

    output << "Main Recommendation: "
           << suggestion << '\n';

    output << "Remember: Use labels, symbols, and "
           << "different brightness levels "
           << "to improve accessibility.\n";
}