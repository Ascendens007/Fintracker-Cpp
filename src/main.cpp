#include "login_window.h"
#include "main_window.h"
#include <QApplication>
#include <QPointer>
#include <QString>

namespace {

const char* kAppStyleSheet = R"(
    QWidget {
        background-color: #0f172a;
        color: #e2e8f0;
        font-family: "Segoe UI", "Inter", "Arial", sans-serif;
        font-size: 13px;
    }

    QLabel {
        background-color: transparent;
    }

    QWidget#tabPage {
        background-color: #1e293b;
    }

    QWidget#mainTabPage {
        background-color: #0f172a;
    }

    QScrollArea#analyticsScroll, QScrollArea#analyticsScroll > QWidget > QWidget {
        background-color: #0f172a;
        border: none;
    }

    QFrame#card, QFrame#statCard {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 12px;
    }

    QLabel#appTitle {
        background: transparent;
        font-size: 24px;
        font-weight: 700;
        color: #f8fafc;
    }

    QLabel#headerTitle {
        background: transparent;
        font-size: 20px;
        font-weight: 700;
        color: #f8fafc;
    }

    QLabel#sectionTitle {
        background: transparent;
        font-size: 15px;
        font-weight: 600;
        color: #f1f5f9;
    }

    QLabel#statTitle {
        background: transparent;
        font-size: 11px;
        font-weight: 600;
        color: #94a3b8;
        letter-spacing: 0.6px;
    }

    QLabel#statValue {
        background: transparent;
        font-size: 20px;
        font-weight: 700;
        color: #f8fafc;
    }

    QLabel#userBadge {
        background-color: #334155;
        color: #e2e8f0;
        border-radius: 10px;
        padding: 4px 12px;
        font-size: 12px;
        font-weight: 600;
    }

    QLabel#mutedText {
        background: transparent;
        color: #94a3b8;
        font-size: 12px;
    }

    QLabel#hintText {
        background: transparent;
        color: #64748b;
        font-size: 11px;
    }

    QLabel#errorLabel {
        background: transparent;
        color: #fb7185;
        font-size: 12px;
    }

    QLineEdit, QComboBox, QDoubleSpinBox, QDateEdit {
        background-color: #0f172a;
        border: 1px solid #334155;
        border-radius: 7px;
        padding: 6px 10px;
        color: #f1f5f9;
        selection-background-color: #4f46e5;
    }

    QLineEdit:focus, QComboBox:focus, QDoubleSpinBox:focus, QDateEdit:focus {
        border-color: #6366f1;
    }

    QComboBox QAbstractItemView {
        background-color: #1e293b;
        border: 1px solid #334155;
        color: #e2e8f0;
        selection-background-color: #4f46e5;
    }

    QPushButton {
        border-radius: 7px;
        padding: 7px 14px;
        font-weight: 600;
    }

    QPushButton:disabled {
        color: #64748b;
        border-color: #334155;
    }

    QPushButton#primaryButton {
        background-color: #6366f1;
        border: none;
        color: #ffffff;
    }
    QPushButton#primaryButton:hover {
        background-color: #4f46e5;
    }

    QPushButton#expenseButton {
        background-color: #e11d48;
        border: none;
        color: #ffffff;
    }
    QPushButton#expenseButton:hover {
        background-color: #be123c;
    }

    QPushButton#incomeButton {
        background-color: #059669;
        border: none;
        color: #ffffff;
    }
    QPushButton#incomeButton:hover {
        background-color: #047857;
    }

    QPushButton#secondaryButton {
        background-color: #334155;
        border: 1px solid #475569;
        color: #f1f5f9;
    }
    QPushButton#secondaryButton:hover {
        background-color: #475569;
    }
    QPushButton#secondaryButton:disabled {
        background-color: #1e293b;
        border-color: #334155;
        color: #475569;
    }

    QPushButton#dangerOutlineButton {
        background-color: transparent;
        border: 1px solid #f43f5e;
        color: #fb7185;
    }
    QPushButton#dangerOutlineButton:hover {
        background-color: #4c0519;
    }
    QPushButton#dangerOutlineButton:disabled {
        background-color: transparent;
        border-color: #334155;
        color: #475569;
    }

    QTabWidget::pane {
        border: 1px solid #334155;
        border-radius: 8px;
        background-color: #1e293b;
    }

    QTabWidget#mainTabs::pane {
        border: none;
        background-color: #0f172a;
    }

    QTabBar::tab {
        background-color: #0f172a;
        color: #94a3b8;
        padding: 8px 18px;
        margin-right: 4px;
        border-top-left-radius: 7px;
        border-top-right-radius: 7px;
    }

    QTabBar::tab:selected {
        background-color: #334155;
        color: #f8fafc;
        font-weight: 600;
    }

    QTabWidget#mainTabs > QTabBar::tab {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-bottom: none;
        padding: 9px 20px;
        min-width: 165px;
        margin-right: 6px;
        font-size: 13px;
        font-weight: 600;
    }

    QTabWidget#mainTabs > QTabBar::tab:selected {
        background-color: #6366f1;
        border-color: #6366f1;
        color: #ffffff;
    }

    QTableWidget {
        background-color: #0f172a;
        alternate-background-color: #162033;
        border: 1px solid #334155;
        border-radius: 8px;
        color: #e2e8f0;
        selection-background-color: #312e81;
        selection-color: #f8fafc;
    }

    QTableWidget::item {
        padding: 4px 10px;
    }

    QHeaderView::section {
        background-color: #1e293b;
        color: #94a3b8;
        border: none;
        border-bottom: 1px solid #334155;
        padding: 8px 10px;
        font-weight: 600;
    }

    QScrollBar:vertical {
        background-color: #0f172a;
        width: 10px;
        border-radius: 5px;
    }

    QScrollBar::handle:vertical {
        background-color: #334155;
        border-radius: 5px;
        min-height: 24px;
    }

    QScrollBar::handle:vertical:hover {
        background-color: #475569;
    }

    QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
        height: 0px;
    }

    QStatusBar {
        background-color: #0f172a;
        color: #94a3b8;
        font-size: 12px;
    }

    QToolTip {
        background-color: #0f172a;
        color: #f8fafc;
        border: 1px solid #6366f1;
        border-radius: 6px;
        padding: 6px 8px;
    }

    QCalendarWidget QAbstractItemView {
        background-color: #1e293b;
        color: #e2e8f0;
        selection-background-color: #6366f1;
        selection-color: #ffffff;
    }

    QCalendarWidget QWidget#qt_calendar_navigationbar {
        background-color: #0f172a;
    }

    QCalendarWidget QToolButton {
        background-color: transparent;
        color: #f1f5f9;
        border-radius: 4px;
        padding: 4px;
    }

    QCalendarWidget QToolButton:hover {
        background-color: #334155;
    }

    QDialog, QMessageBox, QInputDialog {
        background-color: #1e293b;
    }
)";

}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(QString::fromUtf8(kAppStyleSheet));

    LoginWindow loginWindow;
    QPointer<MainWindow> mainWindow;

    QObject::connect(&loginWindow, &LoginWindow::loginSucceeded, [&](const User& user) {
        if (mainWindow) {
            mainWindow->deleteLater();
            mainWindow = nullptr;
        }

        mainWindow = new MainWindow(user);
        QObject::connect(mainWindow, &MainWindow::logoutRequested, [&]() {
            loginWindow.resetFields();
            loginWindow.show();
            if (mainWindow) {
                mainWindow->hide();
                mainWindow->deleteLater();
                mainWindow = nullptr;
            }
        });

        mainWindow->show();
        loginWindow.hide();
    });

    loginWindow.show();
    int exitCode = app.exec();

    if (mainWindow) {
        delete mainWindow;
    }
    return exitCode;
}
