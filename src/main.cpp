#include "main_window.h"

#include <QApplication>
#include <QStyleFactory>

static const char* STYLE_SHEET = R"(
QMainWindow { background: #f3f4f6; }
QToolBar { background: #ffffff; border: none; border-bottom: 1px solid #e5e7eb; padding: 4px; spacing: 6px; }
QToolButton { padding: 6px 10px; border-radius: 6px; }
QToolButton:hover { background: #e0ecff; }
QLabel#card, QLabel#alertCard { background: #ffffff; border: 1px solid #e5e7eb; border-radius: 10px; padding: 10px 14px; }
QLabel#alertCard[alert="true"] { background: #fef2f2; border-color: #fca5a5; color: #991b1b; }
QTabWidget::pane { background: #ffffff; border: 1px solid #e5e7eb; border-radius: 10px; top: -1px; }
QTabBar::tab { background: transparent; padding: 8px 18px; margin-right: 2px; color: #4b5563; }
QTabBar::tab:selected { color: #1d4ed8; border-bottom: 2px solid #1d4ed8; font-weight: 600; }
QTableWidget { border: none; gridline-color: #eef0f3; selection-background-color: #dbeafe; selection-color: #111827; alternate-background-color: #f9fafb; }
QHeaderView::section { background: #f9fafb; border: none; border-bottom: 1px solid #e5e7eb; padding: 6px; font-weight: 600; color: #374151; }
QLineEdit, QComboBox, QDateEdit, QSpinBox { padding: 5px 8px; border: 1px solid #d1d5db; border-radius: 6px; background: #ffffff; }
QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QSpinBox:focus { border-color: #3b82f6; }
QPushButton { padding: 6px 14px; border: 1px solid #d1d5db; border-radius: 6px; background: #ffffff; }
QPushButton:default { background: #2563eb; color: #ffffff; border-color: #2563eb; }
QPushButton:disabled { background: #e5e7eb; color: #9ca3af; border-color: #e5e7eb; }
QLabel#priceLabel { font-size: 15px; font-weight: 600; color: #1d4ed8; }
QLabel#fineLabel { font-size: 15px; font-weight: 600; color: #b91c1c; }
)";

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    application.setStyle(QStyleFactory::create("Fusion"));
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
