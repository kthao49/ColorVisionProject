
#ifndef COLORMANAGER_H
#define COLORMANAGER_H

#include <iostream>
#include <string>
#include <vector>

class ColorManager
{
private:
    // Private variables
    int red;
    int green;

    // Vector stores two color values
    std::vector<int> colors;

public:
    // Constructor with arguments
    ColorManager(int r, int g);

    // Getter functions
    int getRed() const;
    int getGreen() const;

    // Public function 1: Analyze colors
    void analyzeColors(int choice,
                       std::string &mode,
                       std::string &problem,
                       std::string &whyItMatters,
                       std::string &suggestion);

    // Public function 2: Write feedback
    void writeFeedback(std::ostream &output,
                       const std::string &mode,
                       const std::string &problem,
                       const std::string &whyItMatters,
                       const std::string &suggestion) const;
};

#endif