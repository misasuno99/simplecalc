#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPushButton>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_firstOperand(0)
    , m_waitingForOperand(false)
    , m_lastWasEqual(false)
{
    ui->setupUi(this);

    // Estilo QSS para design elegante
    setStyleSheet(R"(
        QMainWindow {
            background-color: #1a1a2e;
        }
        QFrame#displayFrame {
            background-color: #16213e;
            border-radius: 12px;
            border: none;
        }
        QLabel#expressionLabel {
            color: #8a8a9a;
            font-size: 14px;
            font-weight: bold;
            padding: 0px 5px 5px 5px;
            background: transparent;
        }
        QLineEdit#display {
            color: #ffffff;
            background: transparent;
            border: none;
            font-size: 28px;
            font-weight: bold;
            padding: 0px;
        }
        QPushButton {
            background-color: #2a2a3e;
            color: #ffffff;
            border: none;
            border-radius: 12px;
            font-size: 16px;
            font-weight: bold;
            transition: background-color 0.15s;
        }
        QPushButton:hover {
            background-color: #3a3a4e;
        }
        QPushButton:pressed {
            background-color: #4a4a5e;
        }
        QPushButton#btnClear, QPushButton#btnToggleSign, QPushButton#btnPercent {
            background-color: #3d3d5c;
            color: #a0a0ff;
        }
        QPushButton#btnClear:hover, QPushButton#btnToggleSign:hover, QPushButton#btnPercent:hover {
            background-color: #4d4d6c;
        }
        QPushButton#btnClear:pressed, QPushButton#btnToggleSign:pressed, QPushButton#btnPercent:pressed {
            background-color: #5d5d7c;
        }
        QPushButton#btnDivide, QPushButton#btnMultiply, QPushButton#btnSubtract, 
        QPushButton#btnAdd, QPushButton#btnEqual {
            background-color: #ff8c42;
            color: #ffffff;
        }
        QPushButton#btnDivide:hover, QPushButton#btnMultiply:hover, QPushButton#btnSubtract:hover, 
        QPushButton#btnAdd:hover, QPushButton#btnEqual:hover {
            background-color: #ff9d5c;
        }
        QPushButton#btnDivide:pressed, QPushButton#btnMultiply:pressed, QPushButton#btnSubtract:pressed, 
        QPushButton#btnAdd:pressed, QPushButton#btnEqual:pressed {
            background-color: #ffae76;
        }
    )");

    // Conectar botões numéricos
    connect(ui->btn0, &QPushButton::clicked, [this]() { onBtnNumberClicked("0"); });
    connect(ui->btn1, &QPushButton::clicked, [this]() { onBtnNumberClicked("1"); });
    connect(ui->btn2, &QPushButton::clicked, [this]() { onBtnNumberClicked("2"); });
    connect(ui->btn3, &QPushButton::clicked, [this]() { onBtnNumberClicked("3"); });
    connect(ui->btn4, &QPushButton::clicked, [this]() { onBtnNumberClicked("4"); });
    connect(ui->btn5, &QPushButton::clicked, [this]() { onBtnNumberClicked("5"); });
    connect(ui->btn6, &QPushButton::clicked, [this]() { onBtnNumberClicked("6"); });
    connect(ui->btn7, &QPushButton::clicked, [this]() { onBtnNumberClicked("7"); });
    connect(ui->btn8, &QPushButton::clicked, [this]() { onBtnNumberClicked("8"); });
    connect(ui->btn9, &QPushButton::clicked, [this]() { onBtnNumberClicked("9"); });

    // Conectar operadores
    connect(ui->btnAdd, &QPushButton::clicked, [this]() { onBtnOperatorClicked("+"); });
    connect(ui->btnSubtract, &QPushButton::clicked, [this]() { onBtnOperatorClicked("-"); });
    connect(ui->btnMultiply, &QPushButton::clicked, [this]() { onBtnOperatorClicked("*"); });
    connect(ui->btnDivide, &QPushButton::clicked, [this]() { onBtnOperatorClicked("/"); });

    // Conectar outros botões
    connect(ui->btnEqual, &QPushButton::clicked, this, &MainWindow::onBtnEqualClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &MainWindow::onBtnClearClicked);
    connect(ui->btnDecimal, &QPushButton::clicked, this, &MainWindow::onBtnDecimalClicked);
    connect(ui->btnToggleSign, &QPushButton::clicked, this, &MainWindow::onBtnToggleSignClicked);
    connect(ui->btnPercent, &QPushButton::clicked, this, &MainWindow::onBtnPercentClicked);

    updateDisplay();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onBtnNumberClicked(const QString &number)
{
    if (m_lastWasEqual) {
        m_currentInput.clear();
        m_firstOperand = 0;
        m_pendingOperator.clear();
        m_expression.clear();
        m_lastWasEqual = false;
    }

    if (m_waitingForOperand) {
        m_currentInput = number;
        m_waitingForOperand = false;
    } else {
        if (m_currentInput == "0" && number != ".") {
            m_currentInput = number;
        } else {
            m_currentInput += number;
        }
    }
    updateDisplay();
}

void MainWindow::onBtnOperatorClicked(const QString &op)
{
    m_lastWasEqual = false;
    double currentValue = m_currentInput.toDouble();

    if (!m_pendingOperator.isEmpty() && !m_waitingForOperand) {
        calculateResult();
        currentValue = m_firstOperand;
    } else {
        m_firstOperand = currentValue;
    }

    QString opSymbol = op;
    if (op == "*") opSymbol = "×";
    else if (op == "/") opSymbol = "÷";
    else if (op == "-") opSymbol = "−";

    m_pendingOperator = op;
    m_expression = formatNumber(m_firstOperand) + " " + opSymbol;
    m_waitingForOperand = true;
    updateDisplay();
}

void MainWindow::onBtnEqualClicked()
{
    if (m_pendingOperator.isEmpty()) return;

    double currentValue = m_currentInput.toDouble();
    calculateResult();

    m_expression = "";
    m_pendingOperator.clear();
    m_waitingForOperand = false;
    m_lastWasEqual = true;
    updateDisplay();
}

void MainWindow::onBtnClearClicked()
{
    m_currentInput = "0";
    m_firstOperand = 0;
    m_pendingOperator.clear();
    m_expression.clear();
    m_waitingForOperand = false;
    m_lastWasEqual = false;
    updateDisplay();
}

void MainWindow::onBtnDecimalClicked()
{
    m_lastWasEqual = false;
    if (m_waitingForOperand) {
        m_currentInput = "0.";
        m_waitingForOperand = false;
    } else if (!m_currentInput.contains(".")) {
        m_currentInput += ".";
    }
    updateDisplay();
}

void MainWindow::onBtnToggleSignClicked()
{
    if (m_currentInput != "0") {
        if (m_currentInput.startsWith("-")) {
            m_currentInput = m_currentInput.mid(1);
        } else {
            m_currentInput = "-" + m_currentInput;
        }
        updateDisplay();
    }
}

void MainWindow::onBtnPercentClicked()
{
    double value = m_currentInput.toDouble();
    value /= 100.0;
    m_currentInput = QString::number(value);
    updateDisplay();
}

void MainWindow::updateDisplay()
{
    ui->expressionLabel->setText(m_expression);
    ui->display->setText(formatNumber(m_currentInput.toDouble()));
}

void MainWindow::calculateResult()
{
    double currentValue = m_currentInput.toDouble();
    double result = 0;

    if (m_pendingOperator == "+") {
        result = m_firstOperand + currentValue;
    } else if (m_pendingOperator == "-") {
        result = m_firstOperand - currentValue;
    } else if (m_pendingOperator == "*") {
        result = m_firstOperand * currentValue;
    } else if (m_pendingOperator == "/") {
        if (currentValue != 0) {
            result = m_firstOperand / currentValue;
        } else {
            m_currentInput = "Erro";
            m_firstOperand = 0;
            m_pendingOperator.clear();
            return;
        }
    }

    m_firstOperand = result;
    m_currentInput = QString::number(result);
    updateDisplay();
}

QString MainWindow::formatNumber(double value)
{
    QString result = QString::number(value, 'g', 10);
    
    // Remove zeros desnecessários após ponto decimal
    if (result.contains(".")) {
        result = result.replace(QRegularExpression("0+$"), "");
        if (result.endsWith(".")) {
            result.chop(1);
        }
    }
    
    // Limita tamanho do display
    if (result.length() > 12) {
        result = QString::number(value, 'e', 6);
    }
    
    return result;
}
