#include <iostream>

using namespace std;

class Pair {
protected:
    int a;
    int b;
public:
    Pair() : a(0), b(0) {}
    Pair(int x, int y) : a(x), b(y) {}

    void setA(int x) { a = x; }
    void setB(int y) { b = y; }
    int getA() const { return a; }
    int getB() const { return b; }

    Pair operator+(const Pair& other) const {
        return Pair(a + other.a, b + other.b);
    }

    Pair operator*(const Pair& other) const {
        return Pair(a * other.a, b * other.b);
    }

    void print() const {
        cout << "(" << a << ", " << b << ")" << endl;
    }
};

class Long : public Pair {
public:
    Long() : Pair() {}
    Long(int high, int low) : Pair(high, low) {}

    Long operator+(const Long& other) const {
        long long val1 = (long long)a << 32 | (unsigned int)b;
        long long val2 = (long long)other.a << 32 | (unsigned int)other.b;
        long long res = val1 + val2;
        return Long((int)(res >> 32), (int)res);
    }

    Long operator-(const Long& other) const {
        long long val1 = (long long)a << 32 | (unsigned int)b;
        long long val2 = (long long)other.a << 32 | (unsigned int)other.b;
        long long res = val1 - val2;
        return Long((int)(res >> 32), (int)res);
    }

    Long operator*(const Long& other) const {
        long long val1 = (long long)a << 32 | (unsigned int)b;
        long long val2 = (long long)other.a << 32 | (unsigned int)other.b;
        long long res = val1 * val2;
        return Long((int)(res >> 32), (int)res);
    }
};

Pair processBase(Pair p1, Pair p2) {
    return p1 + p2;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Pair p1(10, 20);
    Pair p2(5, 5);

    cout << "Пара 1: "; p1.print();
    cout << "Пара 2: "; p2.print();

    Pair pSum = p1 + p2;
    cout << "Сума пар: "; pSum.print();

    Pair pMult = p1 * p2;
    cout << "Добуток пар: "; pMult.print();

    cout << "-------------------" << endl;

    Long l1(0, 2000000000);
    Long l2(0, 2000000000);

    cout << "Long 1 (Старша/Молодша): " << l1.getA() << " " << l1.getB() << endl;
    cout << "Long 2 (Старша/Молодша): " << l2.getA() << " " << l2.getB() << endl;

    Long lSum = l1 + l2;
    cout << "Сума Long (перевірка переносу): " << lSum.getA() << " " << lSum.getB() << endl;

    Long lSub = l1 - l2;
    cout << "Різниця Long: " << lSub.getA() << " " << lSub.getB() << endl;

    cout << "-------------------" << endl;

    cout << "Підстановка для Pair: ";
    Pair res1 = processBase(p1, p2);
    res1.print();

    cout << "Підстановка для Long: ";
    Pair res2 = processBase(l1, l2);
    res2.print();

    return 0;
}