#include "main_window.h"

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QPalette>
#include <QStyleFactory>
#include <QStyleHints>

static const char* STYLE_SHEET = R"(
QMainWindow { background: #f3f4f6; }
QMenu, QMenuBar, QToolTip { background: #ffffff; color: #111827; }
QMenu::item:selected, QMenuBar::item:selected { background: #dbeafe; }
QToolBar { background: #ffffff; border: none; border-bottom: 1px solid #e5e7eb; padding: 6px; spacing: 8px; }
QToolButton { padding: 8px 14px; border-radius: 6px; color: #111827; }
QToolButton:hover { background: #e0ecff; }
QLabel#card { background: #ffffff; border: 1px solid #e5e7eb; border-radius: 10px; padding: 14px 18px; }
QTabWidget::pane { background: #ffffff; border: 1px solid #e5e7eb; border-radius: 10px; top: -1px; }
QTabBar::tab { background: transparent; padding: 10px 24px; margin-right: 2px; color: #4b5563; }
QTabBar::tab:selected { color: #1d4ed8; border-bottom: 2px solid #1d4ed8; font-weight: 600; }
QTableWidget { border: none; background: #ffffff; color: #111827; gridline-color: #eef0f3; }
QTableWidget { alternate-background-color: #f9fafb; selection-background-color: #dbeafe; selection-color: #111827; }
QHeaderView { background: #ffffff; }
QHeaderView::section { background: #f9fafb; border: none; border-bottom: 1px solid #e5e7eb; padding: 8px; }
QHeaderView::section { font-weight: 600; color: #374151; }
QLineEdit, QComboBox, QAbstractSpinBox { padding: 7px 10px; border: 1px solid #d1d5db; border-radius: 6px; }
QLineEdit, QComboBox, QAbstractSpinBox { background: #ffffff; color: #111827; }
QLineEdit:focus, QComboBox:focus, QAbstractSpinBox:focus { border-color: #3b82f6; }
QLineEdit:disabled, QComboBox:disabled, QAbstractSpinBox:disabled { background: #f3f4f6; color: #9ca3af; }
QPushButton { padding: 8px 18px; border: 1px solid #d1d5db; border-radius: 6px; }
QPushButton { background: #ffffff; color: #111827; }
QPushButton:default { background: #2563eb; color: #ffffff; border-color: #2563eb; }
QPushButton:disabled { background: #e5e7eb; color: #9ca3af; border-color: #e5e7eb; }
QLabel#priceLabel { font-size: 18px; font-weight: 600; color: #1d4ed8; }
QLabel#fineLabel { font-size: 18px; font-weight: 600; color: #b91c1c; }
QLabel#errorLabel { color: #b91c1c; }
)";

static QPalette lightPalette() {
    QPalette palette;
    palette.setColor(QPalette::Window, QColor("#f3f4f6"));
    palette.setColor(QPalette::WindowText, QColor("#111827"));
    palette.setColor(QPalette::Base, QColor("#ffffff"));
    palette.setColor(QPalette::AlternateBase, QColor("#f9fafb"));
    palette.setColor(QPalette::Text, QColor("#111827"));
    palette.setColor(QPalette::Button, QColor("#ffffff"));
    palette.setColor(QPalette::ButtonText, QColor("#111827"));
    palette.setColor(QPalette::Highlight, QColor("#dbeafe"));
    palette.setColor(QPalette::HighlightedText, QColor("#111827"));
    return palette;
}

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    application.setApplicationName("SportRental");
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    application.styleHints()->setColorScheme(Qt::ColorScheme::Light);
#endif
    application.setStyle(QStyleFactory::create("Fusion"));
    application.setPalette(lightPalette());

    QFont font = application.font();
    font.setPointSize(11);
    application.setFont(font);
    application.setStyleSheet(STYLE_SHEET);

    MainWindow window;
    window.show();

    return application.exec();
}

/*
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.8.0/msvc2022_64
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
ctest --test-dir build-ninja --output-on-failure
*/
