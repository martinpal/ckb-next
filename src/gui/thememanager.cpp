#include "thememanager.h"
#include <QApplication>
#include <QStyleHints>
#include <QDebug>

void ThemeManager::applyTheme(int themeMode)
{
    QPalette palette;
    bool isDark = false;

    switch(themeMode) {
    case System:
        // Follow system theme
        isDark = isSystemDarkMode();
        palette = isDark ? darkPalette() : lightPalette();
        qDebug() << "ThemeManager: Applying system theme (" << (isDark ? "dark" : "light") << ")";
        break;
    case Light:
        palette = lightPalette();
        qDebug() << "ThemeManager: Applying light theme";
        break;
    case Dark:
        palette = darkPalette();
        qDebug() << "ThemeManager: Applying dark theme";
        break;
    default:
        qWarning() << "ThemeManager: Unknown theme mode" << themeMode;
        return;
    }

    QApplication::setPalette(palette);
}

bool ThemeManager::isSystemDarkMode()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    // Qt 6.5+ has direct color scheme support
    return QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
#else
    // For Qt 5.12-6.4, check the default palette's window color brightness
    QColor windowColor = QApplication::palette().color(QPalette::Window);
    int lightness = windowColor.lightness();

    // If window background is dark (lightness < 128), assume dark mode
    bool isDark = lightness < 128;

    qDebug() << "ThemeManager: System palette window color lightness:" << lightness
             << "-> detected" << (isDark ? "dark" : "light") << "mode";

    return isDark;
#endif
}

QPalette ThemeManager::darkPalette()
{
    QPalette palette;

    // Base colors
    palette.setColor(QPalette::Window, QColor(53, 53, 53));
    palette.setColor(QPalette::WindowText, Qt::white);
    palette.setColor(QPalette::Base, QColor(35, 35, 35));
    palette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    palette.setColor(QPalette::ToolTipBase, QColor(25, 25, 25));
    palette.setColor(QPalette::ToolTipText, Qt::white);
    palette.setColor(QPalette::Text, Qt::white);

    // Button colors
    palette.setColor(QPalette::Button, QColor(53, 53, 53));
    palette.setColor(QPalette::ButtonText, Qt::white);
    palette.setColor(QPalette::BrightText, Qt::red);

    // Link colors
    palette.setColor(QPalette::Link, QColor(42, 130, 218));
    palette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    palette.setColor(QPalette::HighlightedText, Qt::black);

    // Disabled state
    palette.setColor(QPalette::Disabled, QPalette::Text, Qt::darkGray);
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, Qt::darkGray);
    palette.setColor(QPalette::Disabled, QPalette::WindowText, Qt::darkGray);

    return palette;
}

QPalette ThemeManager::lightPalette()
{
    // Use default Qt palette for light mode
    // This ensures consistency with system light theme
    QPalette palette;

    // Set explicit light colors to ensure consistency
    palette.setColor(QPalette::Window, QColor(240, 240, 240));
    palette.setColor(QPalette::WindowText, Qt::black);
    palette.setColor(QPalette::Base, Qt::white);
    palette.setColor(QPalette::AlternateBase, QColor(245, 245, 245));
    palette.setColor(QPalette::ToolTipBase, QColor(255, 255, 220));
    palette.setColor(QPalette::ToolTipText, Qt::black);
    palette.setColor(QPalette::Text, Qt::black);

    palette.setColor(QPalette::Button, QColor(240, 240, 240));
    palette.setColor(QPalette::ButtonText, Qt::black);
    palette.setColor(QPalette::BrightText, Qt::white);

    palette.setColor(QPalette::Link, QColor(0, 0, 255));
    palette.setColor(QPalette::Highlight, QColor(0, 120, 215));
    palette.setColor(QPalette::HighlightedText, Qt::white);

    palette.setColor(QPalette::Disabled, QPalette::Text, Qt::gray);
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, Qt::gray);
    palette.setColor(QPalette::Disabled, QPalette::WindowText, Qt::gray);

    return palette;
}
