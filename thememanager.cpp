#include "ThemeManager.h"

ThemeManager::ThemeManager() {
    darkStyles["Root"] =
        "QWidget { "
        "background-color: #2B2B2B; "
        "color: #E0E0E0; "
        "font-size: 14px; "
        "}";

    darkStyles["Button"] =
        "QPushButton { "
        "background-color: #3C3F41; "
        "color: #E0E0E0; "
        "border: 1px solid #555; "
        "border-radius: 6px; "
        "padding: 6px 12px; "
        "}"
        "QPushButton:hover { "
        "background-color: #505357; "
        "}";

    darkStyles["DangerButton"] =
        "QPushButton { "
        "background-color: #8B0000; "
        "color: #FFFFFF; "
        "border: 1px solid #B22222; "
        "border-radius: 4px; "
        "padding: 2px 3px; "
        "} "
        "QPushButton:hover { "
        "background-color: #A52A2A; "
        "}";

    darkStyles["LineEdit"] =
        "QLineEdit { "
        "background-color: #3C3F41; "
        "color: #E0E0E0; "
        "border: 1px solid #555; "
        "border-radius: 4px; "
        "padding: 4px 8px; "
        "}";

    darkStyles["Label"] =
        "QLabel { "
        "color: #E0E0E0; "
        "background: transparent; "
        "border: none; "
        "font-size: 14px; "
        "}";

    darkStyles["PriorityLabel"] =
        "QLabel { "
        "color: #FFD700; "
        "background: transparent; "
        "border: none; "
        "font-weight: bold; "
        "font-size: 16px; "
        "}";

    darkStyles["CheckBox"] =
        "QCheckBox { "
        "color: #E0E0E0; "
        "font-size: 14px; "
        "}";

    darkStyles["ComboBox"] =
        "QComboBox { "
        "background-color: #3C3F41; "
        "color: #E0E0E0; "
        "border: 1px solid #555; "
        "border-radius: 4px; "
        "padding: 4px 8px; "
        "}";

    darkStyles["HeaderLabel"] =
        "QLabel { "
        "color: #E0E0E0; "
        "font-family: 'Segoe Script'; "
        "font-size: 48px; "
        "font-weight: bold; "
        "qproperty-alignment: 'AlignCenter'; "
        "}";

    darkStyles["TaskWidget"] =
        "QWidget { "
        "background-color: #2B2B2B; "
        "border: 1px solid #555; "
        "border-radius: 6px; "
        "padding: 6px; "
        "}";

    darkStyles["SettingsButton"] =
        "QPushButton, QRadioButton { "
        "background-color: #3C3F41; "
        "color: #E0E0E0; "
        "border: 2px solid #888; "
        "border-radius: 6px; "
        "padding: 12px 24px; "
        "min-width: 180px; "
        "} "
        "QRadioButton::indicator { "
        "width: 30px; "
        "height: 30px; "
        "border: 2px solid #888; "
        "border-radius: 6px; "
        "background-color: #FFFFFF; "
        "} "
        "QRadioButton::indicator:checked { "
        "background-color: #000000; "
        "border: 2px solid #000000; "
        "} "
        "QPushButton:hover, QRadioButton:hover { background-color: #505357; }";

    darkStyles["Menu"] =
        "QMenu {"
        "background-color: #3C3F41;"
        "color: #E0E0E0;"
        "border: 1px solid #555;"
        "padding: 4px;"
        "}"
        "QMenu::item {"
        "padding: 10px 20px;"
        "border-radius: 6px;"
        "}"
        "QMenu::item:selected {"
        "background-color: #505357;"
        "}";







    // -------------------------------
    lightStyles["Root"] =
        "QWidget { "
        "background-color: #FDFDFD; "
        "color: #2B2B2B; "
        "font-size: 14px; "
        "}";

    lightStyles["Button"] =
        "QPushButton { "
        "background-color: #E8E8E8; "
        "color: #2B2B2B; "
        "border: 1px solid #B0B0B0; "
        "border-radius: 6px; "
        "padding: 6px 12px; "
        "} "
        "QPushButton:hover { "
        "background-color: #DADADA; "
        "}";

    lightStyles["DangerButton"] =
        "QPushButton { "
        "background-color: #F28B82; "
        "color: #FFFFFF; "
        "border: 1px solid #E57373; "
        "border-radius: 4px; "
        "padding: 3px 6px; "
        "} "
        "QPushButton:hover { "
        "background-color: #FA8072; "
        "}";

    lightStyles["LineEdit"] =
        "QLineEdit { "
        "background-color: #FFFFFF; "
        "color: #2B2B2B; "
        "border: 1px solid #B0B0B0; "
        "border-radius: 4px; "
        "padding: 4px 8px; "
        "}";

    lightStyles["Label"] =
        "QLabel { "
        "color: #2B2B2B; "
        "background: transparent; "
        "border: none; "
        "font-size: 14px; "
        "}";

    lightStyles["PriorityLabel"] =
        "QLabel { "
        "color: #D32F2F; "
        "background: transparent; "
        "border: none; "
        "font-weight: bold; "
        "font-size: 16px; "
        "}";

    lightStyles["CheckBox"] =
        "QCheckBox { "
        "color: #2B2B2B; "
        "font-size: 14px; "
        "} "
        "QCheckBox::indicator { "
        "width: 18px; "
        "height: 18px; "
        "border: 1px solid #B0B0B0; "
        "border-radius: 3px; "
        "background-color: #F0F0F0; "
        "} "
        "QCheckBox::indicator:checked { "
        "background-color: #2B2B2B; "
        "}";

    lightStyles["ComboBox"] =
        "QComboBox { "
        "background-color: #F0F0F0; "
        "color: #2B2B2B; "
        "border: 1px solid #B0B0B0; "
        "border-radius: 4px; "
        "padding: 4px 8px; "
        "} "
        "QComboBox QAbstractItemView { "
        "background-color: #FFFFFF; "
        "color: #2B2B2B; "
        "selection-background-color: #D0D0D0; "
        "}";

    lightStyles["HeaderLabel"] =
        "QLabel { "
        "color: #2B2B2B; "
        "font-family: 'Segoe Script'; "
        "font-size: 60px; "
        "font-weight: bold; "
        "qproperty-alignment: 'AlignCenter'; "
        "}";

    lightStyles["TaskWidget"] =
        "QWidget { "
        "background-color: #FFFFFF; "
        "border: 1px solid #B0B0B0; "
        "border-radius: 6px; "
        "padding: 6px; "
        "}";

    lightStyles["SettingsButton"] =
        "QPushButton, QRadioButton { "
        "background-color: #F0F0F0; "
        "color: #2B2B2B; "
        "border: 2px solid #888; "
        "border-radius: 6px; "
        "padding: 12px 24px; "
        "min-width: 180px; "
        "} "
        "QRadioButton::indicator { "
        "width: 30px; "
        "height: 30px; "
        "border: 2px solid #888; "
        "border-radius: 6px; "
        "background-color: #FFFFFF; "
        "} "
        "QRadioButton::indicator:checked { "
        "background-color: #000000; "
        "border: 2px solid #000000; "
        "} "
        "QPushButton:hover, QRadioButton:hover { background-color: #DADADA; }";

    lightStyles["Menu"] =
        "QMenu {"
        "background-color: #F0F0F0;"
        "color: #2B2B2B;"
        "border: 1px solid #B0B0B0;"
        "padding: 4px;"
        "}"
        "QMenu::item {"
        "padding: 10px 20px;"
        "border-radius: 6px;"
        "}"
        "QMenu::item:selected {"
        "background-color: #DADADA;"
        "}";


}


ThemeManager& ThemeManager::instance() {
    static ThemeManager instance;
    return instance;
}

QString ThemeManager::getStyle(const QString& widgetType, const QString& theme) {
    if (theme == "dark")
        return darkStyles.value(widgetType, "");
    else
        return lightStyles.value(widgetType, "");
}

void ThemeManager::applyTheme(QWidget* widget, const QString& styleKey, const QString& theme) {
    if (!widget)
        return;

    widget->setStyleSheet(getStyle(styleKey, theme));
}
