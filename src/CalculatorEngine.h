#pragma once

#include <QObject>
#include <QString>

class CalculatorEngine : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString display READ display NOTIFY displayChanged)
    Q_PROPERTY(QString lastOperation READ lastOperation NOTIFY lastOperationChanged)

public:
    explicit CalculatorEngine(QObject *parent = nullptr);

    Q_INVOKABLE void inputDigit(const QString &digit);
    Q_INVOKABLE void inputDot();
    Q_INVOKABLE void setOperator(const QString &op);
    Q_INVOKABLE void clearAll();
    Q_INVOKABLE void negate();
    Q_INVOKABLE void percent();
    Q_INVOKABLE void equals();

    QString display() const { return m_display; }
    QString lastOperation() const { return m_lastOperation; }

signals:
    void displayChanged();
    void lastOperationChanged();

private:
    QString normalize(const QString &value) const;
    QString addStrings(const QString &a, const QString &b) const;
    QString subStrings(const QString &a, const QString &b) const;
    QString mulStrings(const QString &a, const QString &b) const;
    QString divStrings(const QString &a, const QString &b, int precision = 25) const;
    int compareStrings(const QString &a, const QString &b) const;

    void applyPending();

    QString m_display;
    QString m_accumulator;
    QString m_pendingOp; // "+", "-", "*", "/"
    QString m_lastOperation; // последняя операция для отображения
    bool m_resetOnNextDigit { false };
};


