#include "CalculatorEngine.h"

#include <algorithm>
#include <QVector>

static QString stripLeadingZeros(const QString &s) {
    QString str = s;
    bool negative = false;
    if (str.startsWith('-')) { negative = true; str.remove(0, 1); }
    int i = 0;
    while (i + 1 < str.size() && str.at(i) == '0') i++;
    str = str.mid(i);
    if (negative && str != "0") str.prepend('-');
    return str;
}

static void splitNumber(const QString &value, QString &sign, QString &intPart, QString &fracPart) {
    sign = value.startsWith('-') ? "-" : "";
    QString v = value;
    if (sign == "-") v.remove(0,1);
    const int dot = v.indexOf('.');
    if (dot >= 0) {
        intPart = v.left(dot);
        fracPart = v.mid(dot+1);
    } else {
        intPart = v;
        fracPart.clear();
    }
    if (intPart.isEmpty()) intPart = "0";
}

CalculatorEngine::CalculatorEngine(QObject *parent) : QObject(parent) {
    m_display = "0";
    m_accumulator.clear();
    m_pendingOp.clear();
    m_lastOperation.clear();
}

QString CalculatorEngine::normalize(const QString &value) const {
    if (value.isEmpty()) return "0";
    QString v = value;
    // убираем ведущие нули в целой части
    QString sign, ip, fp;
    splitNumber(v, sign, ip, fp);
    int k = 0;
    while (k + 1 < ip.size() && ip.at(k) == '0') k++;
    ip = ip.mid(k);
    while (!fp.isEmpty() && fp.endsWith('0')) fp.chop(1);
    QString out = sign + ip;
    if (!fp.isEmpty()) out += "." + fp;
    if (out == "-0") out = "0";
    return out;
}

int CalculatorEngine::compareStrings(const QString &a, const QString &b) const {
    QString sa, ia, fa; splitNumber(normalize(a), sa, ia, fa);
    QString sb, ib, fb; splitNumber(normalize(b), sb, ib, fb);
    if (sa != sb) return sa == "-" ? -1 : 1;
    int fl = std::max(static_cast<int>(fa.size()), static_cast<int>(fb.size()));
    QString Fa = fa + QString(fl - static_cast<int>(fa.size()), '0');
    QString Fb = fb + QString(fl - static_cast<int>(fb.size()), '0');
    if (static_cast<int>(ia.size()) != static_cast<int>(ib.size())) return (static_cast<int>(ia.size()) < static_cast<int>(ib.size())) ^ (sa == "-") ? -1 : 1;
    if (ia != ib) return (ia < ib) ^ (sa == "-") ? -1 : 1;
    if (Fa != Fb) return (Fa < Fb) ^ (sa == "-") ? -1 : 1;
    return 0;
}

QString CalculatorEngine::addStrings(const QString &a, const QString &b) const {
    if (a.startsWith('-') && !b.startsWith('-')) return subStrings(b, a.mid(1));
    if (!a.startsWith('-') && b.startsWith('-')) return subStrings(a, b.mid(1));
    const bool negative = a.startsWith('-') && b.startsWith('-');
    QString sa, ia, fa; splitNumber(a, sa, ia, fa);
    QString sb, ib, fb; splitNumber(b, sb, ib, fb);
    int fl = std::max(static_cast<int>(fa.size()), static_cast<int>(fb.size()));
    fa += QString(fl - static_cast<int>(fa.size()), '0');
    fb += QString(fl - static_cast<int>(fb.size()), '0');
    int carry = 0;
    QString fsum; fsum.resize(fl);
    for (int i = fl-1; i >= 0; --i) {
        int d = (fa.at(i).toLatin1()-'0') + (fb.at(i).toLatin1()-'0') + carry;
        fsum[i] = char('0' + (d % 10));
        carry = d / 10;
    }
    QString A = ia; QString B = ib;
    int il = std::max(static_cast<int>(A.size()), static_cast<int>(B.size()));
    A = QString(il - static_cast<int>(A.size()), '0') + A;
    B = QString(il - static_cast<int>(B.size()), '0') + B;
    QString isum; isum.resize(il);
    for (int i = il-1; i >= 0; --i) {
        int d = (A.at(i).toLatin1()-'0') + (B.at(i).toLatin1()-'0') + carry;
        isum[i] = char('0' + (d % 10));
        carry = d / 10;
    }
    if (carry) isum.prepend('1');
    QString out = (negative ? "-" : "") + stripLeadingZeros(isum);
    while (!fsum.isEmpty() && fsum.endsWith('0')) fsum.chop(1);
    if (!fsum.isEmpty()) out += "." + fsum;
    return normalize(out);
}

QString CalculatorEngine::subStrings(const QString &a, const QString &b) const {
    if (a.startsWith('-') && !b.startsWith('-')) return addStrings(a, "-" + b);
    if (!a.startsWith('-') && b.startsWith('-')) return addStrings(a, b.mid(1));
    bool neg = false;
    QString A = normalize(a), B = normalize(b);
    if (compareStrings(A, B) < 0) { std::swap(A, B); neg = true; }
    QString sa, ia, fa; splitNumber(A, sa, ia, fa);
    QString sb, ib, fb; splitNumber(B, sb, ib, fb);
    int fl = std::max(static_cast<int>(fa.size()), static_cast<int>(fb.size()));
    fa += QString(fl - static_cast<int>(fa.size()), '0');
    fb += QString(fl - static_cast<int>(fb.size()), '0');
    int borrow = 0;
    QString f; f.resize(fl);
    for (int i = fl-1; i >= 0; --i) {
        int d = (fa.at(i).toLatin1()-'0') - (fb.at(i).toLatin1()-'0') - borrow;
        if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
        f[i] = char('0' + d);
    }
    QString IA = ia, IB = ib;
    int il = std::max(static_cast<int>(IA.size()), static_cast<int>(IB.size()));
    IA = QString(il - static_cast<int>(IA.size()), '0') + IA;
    IB = QString(il - static_cast<int>(IB.size()), '0') + IB;
    QString is; is.resize(il);
    for (int i = il-1; i >= 0; --i) {
        int d = (IA.at(i).toLatin1()-'0') - (IB.at(i).toLatin1()-'0') - borrow;
        if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
        is[i] = char('0' + d);
    }
    QString out = (neg ? "-" : "") + stripLeadingZeros(is);
    while (!f.isEmpty() && f.endsWith('0')) f.chop(1);
    if (!f.isEmpty()) out += "." + f;
    return normalize(out);
}

QString CalculatorEngine::mulStrings(const QString &a, const QString &b) const {
    QString sa, ia, fa; splitNumber(normalize(a), sa, ia, fa);
    QString sb, ib, fb; splitNumber(normalize(b), sb, ib, fb);
    const int scale = static_cast<int>(fa.size()) + static_cast<int>(fb.size());
    QString A = ia + fa;
    QString B = ib + fb;
    if (A == "0" || B == "0") return "0";
    const int n = static_cast<int>(A.size());
    const int m = static_cast<int>(B.size());
    QVector<int> res(n + m, 0);
    for (int i = n-1; i >= 0; --i) {
        int da = A.at(i).toLatin1() - '0';
        for (int j = m-1; j >= 0; --j) {
            int db = B.at(j).toLatin1() - '0';
            res[i + j + 1] += da * db;
        }
    }
    for (int k = n + m - 1; k > 0; --k) {
        res[k-1] += res[k] / 10;
        res[k] %= 10;
    }
    QString s;
    int idx = 0; while (idx < res.size() - 1 && res[idx] == 0) idx++;
    for (; idx < res.size(); ++idx) s.append(char('0' + res[idx]));
    if (scale > 0) {
        if (s.size() <= scale) s = QString(scale - static_cast<int>(s.size()) + 1, '0') + s;
        s.insert(s.size() - scale, '.');
    }
    if ((sa == "-" ) ^ (sb == "-")) s.prepend('-');
    return normalize(s);
}

QString CalculatorEngine::divStrings(const QString &a, const QString &b, int precision) const {
    QString A = normalize(a);
    QString B = normalize(b);
    if (B == "0") return "0";
    QString sa, ia, fa; splitNumber(A, sa, ia, fa);
    QString sb, ib, fb; splitNumber(B, sb, ib, fb);
    int scale = std::max(0, static_cast<int>(fa.size())) - std::max(0, static_cast<int>(fb.size()));
    QString dividend = ia + fa;
    QString divisor = ib + fb;
    // убираем ведущие нули
    dividend = stripLeadingZeros(dividend);
    divisor = stripLeadingZeros(divisor);
    QString result;
    QString rem;
    for (int i = 0; i < static_cast<int>(dividend.size()); ++i) {
        rem.append(dividend.at(i));
        rem = stripLeadingZeros(rem);
        int q = 0;
        // вычитаем делитель пока остаток < делителя
        auto less = [&](const QString &x, const QString &y){
            if (static_cast<int>(x.size()) != static_cast<int>(y.size())) return static_cast<int>(x.size()) < static_cast<int>(y.size());
            return x < y;
        };
        auto sub = [&](QString x, const QString &y){
            int il = std::max(static_cast<int>(x.size()), static_cast<int>(y.size()));
            x = QString(il - static_cast<int>(x.size()), '0') + x;
            QString Y = QString(il - static_cast<int>(y.size()), '0') + y;
            int borrow = 0;
            QString out; out.resize(il);
            for (int k = il-1; k >= 0; --k) {
                int d = (x.at(k).toLatin1()-'0') - (Y.at(k).toLatin1()-'0') - borrow;
                if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
                out[k] = char('0' + d);
            }
            return stripLeadingZeros(out);
        };
        while (!less(rem, divisor)) { rem = sub(rem, divisor); q++; }
        result.append(char('0' + q));
    }
    int decimals = std::max(scale, 0);
    if (scale < 0) {
        result = QString(-scale, '0') + result;
        scale = 0;
    }
    if (!divisor.isEmpty() && precision > 0) {
        result.append('.');
        for (int p = 0; p < precision; ++p) {
            rem.append('0');
            rem = stripLeadingZeros(rem);
            int q = 0;
            auto less2 = [&](const QString &x, const QString &y){
                if (static_cast<int>(x.size()) != static_cast<int>(y.size())) return static_cast<int>(x.size()) < static_cast<int>(y.size());
                return x < y;
            };
            auto sub2 = [&](QString x, const QString &y){
                int il = std::max(static_cast<int>(x.size()), static_cast<int>(y.size()));
                x = QString(il - static_cast<int>(x.size()), '0') + x;
                QString Y = QString(il - static_cast<int>(y.size()), '0') + y;
                int borrow = 0;
                QString out; out.resize(il);
                for (int k = il-1; k >= 0; --k) {
                    int d = (x.at(k).toLatin1()-'0') - (Y.at(k).toLatin1()-'0') - borrow;
                    if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
                    out[k] = char('0' + d);
                }
                return stripLeadingZeros(out);
            };
            while (!less2(rem, divisor)) { rem = sub2(rem, divisor); q++; }
            result.append(char('0' + q));
        }
    }
    if ((sa == "-") ^ (sb == "-")) result.prepend('-');
    return normalize(result);
}

void CalculatorEngine::applyPending() {
    if (m_pendingOp.isEmpty() || m_accumulator.isEmpty()) return;
    QString a = m_accumulator;
    QString b = m_display;
    QString r;
    if (m_pendingOp == "+") r = addStrings(a, b);
    else if (m_pendingOp == "-") r = subStrings(a, b);
    else if (m_pendingOp == "*") r = mulStrings(a, b);
    else if (m_pendingOp == "/") r = divStrings(a, b, 25);
    m_display = normalize(r);
    
    // Обновляем отображение последней операции
    QString opSymbol = m_pendingOp;
    if (m_pendingOp == "*") opSymbol = "×";
    else if (m_pendingOp == "/") opSymbol = "÷";
    
    m_lastOperation = a + " " + opSymbol + " " + b + " =";
    emit lastOperationChanged();
    
    emit displayChanged();
    m_accumulator.clear();
    m_pendingOp.clear();
    m_resetOnNextDigit = true;
}

void CalculatorEngine::inputDigit(const QString &digit) {
    if (digit.isEmpty()) return;
    if (m_resetOnNextDigit) { m_display = "0"; m_resetOnNextDigit = false; }
    if (m_display == "0") m_display.clear();
    int digits = 0; for (auto ch : m_display) if (ch.isDigit()) digits++;
    if (digits >= 25) return;
    m_display += digit;
    emit displayChanged();
}

void CalculatorEngine::inputDot() {
    if (m_resetOnNextDigit) { m_display = "0"; m_resetOnNextDigit = false; }
    if (!m_display.contains('.')) {
        m_display += m_display.isEmpty() ? "0." : ".";
        emit displayChanged();
    }
}

void CalculatorEngine::setOperator(const QString &op) {
    if (!m_pendingOp.isEmpty() && !m_accumulator.isEmpty() && !m_resetOnNextDigit) {
        applyPending();
    }
    if (m_pendingOp.isEmpty()) {
        m_accumulator = m_display;
    }
    m_pendingOp = op;
    
    // Обновляем отображение последней операции
    QString opSymbol = op;
    if (op == "*") opSymbol = "×";
    else if (op == "/") opSymbol = "÷";
    
    m_lastOperation = m_accumulator + " " + opSymbol;
    emit lastOperationChanged();
    
    m_resetOnNextDigit = true;
}

void CalculatorEngine::clearAll() {
    m_display = "0";
    m_accumulator.clear();
    m_pendingOp.clear();
    m_lastOperation.clear();
    m_resetOnNextDigit = false;
    emit displayChanged();
    emit lastOperationChanged();
}

void CalculatorEngine::negate() {
    if (m_display == "0") return;
    if (m_display.startsWith('-')) m_display.remove(0,1); else m_display.prepend('-');
    emit displayChanged();
}

void CalculatorEngine::percent() {
    QString base = (!m_pendingOp.isEmpty() && !m_accumulator.isEmpty()) ? m_accumulator : "1";
    QString r = divStrings(mulStrings(base, m_display), "100", 25);
    m_display = normalize(r);
    emit displayChanged();
}

void CalculatorEngine::equals() {
    applyPending();
}


