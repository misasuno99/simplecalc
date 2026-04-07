#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onBtnNumberClicked(const QString &number);
    void onBtnOperatorClicked(const QString &op);
    void onBtnEqualClicked();
    void onBtnClearClicked();
    void onBtnDecimalClicked();
    void onBtnToggleSignClicked();
    void onBtnPercentClicked();

private:
    void updateDisplay();
    void calculateResult();
    QString formatNumber(double value);

    Ui::MainWindow *ui;
    QString m_expression;
    QString m_currentInput;
    double m_firstOperand;
    QString m_pendingOperator;
    bool m_waitingForOperand;
    bool m_lastWasEqual;
};
#endif // MAINWINDOW_H
