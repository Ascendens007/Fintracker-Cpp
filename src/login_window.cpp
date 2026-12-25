#include "login_window.h"
#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>
#include <string>

LoginWindow::LoginWindow(QWidget* parent) : QWidget(parent) {
    setupUi();
}

void LoginWindow::setupUi() {
    setWindowTitle("Finance Tracker - Sign In");
    setMinimumSize(460, 480);
    resize(480, 520);

    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(32, 32, 32, 32);
    outerLayout->addStretch();

    QFrame* card = new QFrame(this);
    card->setObjectName("card");
    QVBoxLayout* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(28, 28, 28, 28);
    cardLayout->setSpacing(14);

    QLabel* titleLabel = new QLabel("Finance Tracker", card);
    titleLabel->setObjectName("appTitle");
    titleLabel->setAlignment(Qt::AlignCenter);

    QLabel* subtitleLabel = new QLabel("Track expenses, income, and exports in one place", card);
    subtitleLabel->setObjectName("mutedText");
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setWordWrap(true);

    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(subtitleLabel);
    cardLayout->addSpacing(6);

    tabs = new QTabWidget(card);

    QWidget* loginTab = new QWidget(tabs);
    loginTab->setObjectName("tabPage");
    QVBoxLayout* loginLayout = new QVBoxLayout(loginTab);
    loginLayout->setContentsMargins(8, 18, 8, 8);
    loginLayout->setSpacing(12);

    QFormLayout* loginForm = new QFormLayout();
    loginForm->setSpacing(10);
    loginForm->setLabelAlignment(Qt::AlignLeft);

    loginUsernameEdit = new QLineEdit(loginTab);
    loginUsernameEdit->setPlaceholderText("Enter username");
    loginPasswordEdit = new QLineEdit(loginTab);
    loginPasswordEdit->setPlaceholderText("Enter password");
    loginPasswordEdit->setEchoMode(QLineEdit::Password);

    loginForm->addRow("Username", loginUsernameEdit);
    loginForm->addRow("Password", loginPasswordEdit);
    loginLayout->addLayout(loginForm);

    loginErrorLabel = new QLabel("", loginTab);
    loginErrorLabel->setObjectName("errorLabel");
    loginErrorLabel->setWordWrap(true);
    loginErrorLabel->setMinimumHeight(20);
    loginLayout->addWidget(loginErrorLabel);

    QPushButton* loginButton = new QPushButton("Log In", loginTab);
    loginButton->setObjectName("primaryButton");
    loginButton->setCursor(Qt::PointingHandCursor);
    loginLayout->addWidget(loginButton);
    loginLayout->addStretch();

    QWidget* signupTab = new QWidget(tabs);
    signupTab->setObjectName("tabPage");
    QVBoxLayout* signupLayout = new QVBoxLayout(signupTab);
    signupLayout->setContentsMargins(8, 18, 8, 8);
    signupLayout->setSpacing(12);

    QFormLayout* signupForm = new QFormLayout();
    signupForm->setSpacing(10);
    signupForm->setLabelAlignment(Qt::AlignLeft);

    signupUsernameEdit = new QLineEdit(signupTab);
    signupUsernameEdit->setPlaceholderText("Choose username (no spaces)");
    signupPasswordEdit = new QLineEdit(signupTab);
    signupPasswordEdit->setPlaceholderText("Choose password");
    signupPasswordEdit->setEchoMode(QLineEdit::Password);
    signupConfirmEdit = new QLineEdit(signupTab);
    signupConfirmEdit->setPlaceholderText("Repeat password");
    signupConfirmEdit->setEchoMode(QLineEdit::Password);

    signupForm->addRow("Username", signupUsernameEdit);
    signupForm->addRow("Password", signupPasswordEdit);
    signupForm->addRow("Confirm", signupConfirmEdit);
    signupLayout->addLayout(signupForm);

    signupErrorLabel = new QLabel("", signupTab);
    signupErrorLabel->setObjectName("errorLabel");
    signupErrorLabel->setWordWrap(true);
    signupErrorLabel->setMinimumHeight(20);
    signupLayout->addWidget(signupErrorLabel);

    QPushButton* signupButton = new QPushButton("Create Account", signupTab);
    signupButton->setObjectName("primaryButton");
    signupButton->setCursor(Qt::PointingHandCursor);
    signupLayout->addWidget(signupButton);
    signupLayout->addStretch();

    tabs->addTab(loginTab, "Log In");
    tabs->addTab(signupTab, "Sign Up");
    cardLayout->addWidget(tabs);

    outerLayout->addWidget(card);
    outerLayout->addStretch();

    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::handleLogin);
    connect(loginUsernameEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleLogin);
    connect(loginPasswordEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleLogin);

    connect(signupButton, &QPushButton::clicked, this, &LoginWindow::handleSignUp);
    connect(signupUsernameEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleSignUp);
    connect(signupPasswordEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleSignUp);
    connect(signupConfirmEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleSignUp);
}

void LoginWindow::resetFields() {
    loginPasswordEdit->clear();
    loginErrorLabel->clear();
    signupUsernameEdit->clear();
    signupPasswordEdit->clear();
    signupConfirmEdit->clear();
    signupErrorLabel->clear();
    tabs->setCurrentIndex(0);
    loginUsernameEdit->setFocus();
}

void LoginWindow::handleLogin() {
    User user;
    std::string errorMessage;
    bool ok = loginUser(
        loginUsernameEdit->text().toStdString(),
        loginPasswordEdit->text().toStdString(),
        user,
        errorMessage
    );

    if (!ok) {
        loginErrorLabel->setText(QString::fromStdString(errorMessage));
        return;
    }

    loginErrorLabel->clear();
    emit loginSucceeded(user);
}

void LoginWindow::handleSignUp() {
    User user;
    std::string errorMessage;
    bool ok = registerUser(
        signupUsernameEdit->text().toStdString(),
        signupPasswordEdit->text().toStdString(),
        signupConfirmEdit->text().toStdString(),
        user,
        errorMessage
    );

    if (!ok) {
        signupErrorLabel->setText(QString::fromStdString(errorMessage));
        return;
    }

    signupErrorLabel->clear();
    emit loginSucceeded(user);
}
