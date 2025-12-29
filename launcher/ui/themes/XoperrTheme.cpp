// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Minecraft Launcher
 *  Glassmorphism Theme with Purple/Fuchsia Gradients
 */
#include "XoperrTheme.h"

#include <QObject>
#include <QFile>

QString XoperrTheme::id()
{
    return "xoperr";
}

QString XoperrTheme::name()
{
    return QObject::tr("Xoperr");
}

QString XoperrTheme::tooltip()
{
    return QObject::tr("Modern glassmorphism theme with purple/fuchsia accents");
}

QPalette XoperrTheme::colorScheme()
{
    QPalette xoperrPalette;

    // Dark base colors matching #111827
    xoperrPalette.setColor(QPalette::Window, QColor(17, 24, 39));
    xoperrPalette.setColor(QPalette::WindowText, Qt::white);
    xoperrPalette.setColor(QPalette::Base, QColor(13, 18, 31));
    xoperrPalette.setColor(QPalette::AlternateBase, QColor(21, 30, 47));
    xoperrPalette.setColor(QPalette::ToolTipBase, QColor(17, 24, 39));
    xoperrPalette.setColor(QPalette::ToolTipText, Qt::white);
    xoperrPalette.setColor(QPalette::Text, Qt::white);

    // Buttons with glassmorphism feel
    xoperrPalette.setColor(QPalette::Button, QColor(0, 0, 0, 102)); // rgba(0, 0, 0, 0.4)
    xoperrPalette.setColor(QPalette::ButtonText, Qt::white);
    xoperrPalette.setColor(QPalette::BrightText, Qt::white);

    // Fuchsia accent color (#d946ef)
    xoperrPalette.setColor(QPalette::Link, QColor(217, 70, 239));
    xoperrPalette.setColor(QPalette::Highlight, QColor(217, 70, 239));
    xoperrPalette.setColor(QPalette::HighlightedText, Qt::white);

    // Placeholder text
    xoperrPalette.setColor(QPalette::PlaceholderText, QColor(107, 114, 128)); // gray-500

    // Disabled state
    xoperrPalette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(107, 114, 128));
    xoperrPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(107, 114, 128));
    xoperrPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(107, 114, 128));

    return fadeInactive(xoperrPalette, fadeAmount(), fadeColor());
}

double XoperrTheme::fadeAmount()
{
    return 0.5;
}

QColor XoperrTheme::fadeColor()
{
    return QColor(17, 24, 39); // #111827
}

bool XoperrTheme::hasStyleSheet()
{
    return true;
}

QString XoperrTheme::appStyleSheet()
{
    QFile styleFile(":/launcher/ui/styles/modern-glass.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QString stylesheet = QString::fromUtf8(styleFile.readAll());
        styleFile.close();
        return stylesheet;
    }
    return QString();
}
