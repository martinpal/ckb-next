#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>
#include <QPalette>

class ThemeManager : public QObject
{
    Q_OBJECT

public:
    enum ThemeMode {
        System = 0,  // Follow OS theme
        Light = 1,   // Force light theme
        Dark = 2     // Force dark theme
    };

    // Apply theme based on mode
    static void applyTheme(int themeMode);

    // Detect if system is in dark mode
    static bool isSystemDarkMode();

    // Get dark palette
    static QPalette darkPalette();

    // Get light palette
    static QPalette lightPalette();

private:
    ThemeManager() = delete;
};

#endif // THEMEMANAGER_H
