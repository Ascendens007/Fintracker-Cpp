#pragma once
#include "models.h"
#include <QWidget>

class QLabel;
class QLineEdit;
class QTabWidget;

class LoginWindow : public QWidget {
    Q_OBJECT

public:
    explicit LoginWindow(QWidget* parent = nullptr);
    void resetFields();

signals:
    void loginSucceeded(const User& user);

private slots:
    void handleLogin();
    void handleSignUp();

private:
    QTabWidget* tabs = nullptr;

    QLineEdit* loginUsernameEdit = nullptr;
    QLineEdit* loginPasswordEdit = nullptr;
    QLabel* loginErrorLabel = nullptr;

    QLineEdit* signupUsernameEdit = nullptr;
    QLineEdit* signupPasswordEdit = nullptr;
    QLineEdit* signupConfirmEdit = nullptr;
    QLabel* signupErrorLabel = nullptr;

    void setupUi();
};
