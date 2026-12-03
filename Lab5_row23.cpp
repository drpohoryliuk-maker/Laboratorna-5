#include <iostream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstdlib>
using namespace std;

// Введення числа з перевіркою типу та діапазону.
template <typename T>
T readValue(const string& prompt, T minValue, T maxValue,
            bool nonZero = false) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) exit(0);
        istringstream input(line);
        T value;
        char extra;
        if (input >> value && !(input >> extra) &&
            isfinite(value) && value >= minValue && value <= maxValue &&
            (!nonZero || value != 0)) return value;
        cout << "Invalid input. Try again.\n";
    }
}

// Завдання 1. Підрахунок точок у заданій області.
void task1() {
    double r = readValue<double>("r > 0: ", 0, 1e100, true);
    int n = readValue<int>("Number of points: ", 1, 1000000);
    int count = 0;
    for (int i = 1; i <= n; i++) {
        cout << "Point " << i << ":\n";
        // Нормування координат: центр кола стає (1, 1).
        double x = readValue<double>("x = ", -1e100, 1e100) / r;
        double y = readValue<double>("y = ", -1e100, 1e100) / r;
        double d2 = (x - 1) * (x - 1) + (y - 1) * (y - 1);
        // Чорний сектор кола та чорний трикутник (межі включено).
        bool sector = d2 <= 1 && x >= 1 && y <= 1 && x + y >= 2;
        bool triangle = x >= 1 && x <= 2 && y <= 0 && y >= x - 2;
        bool inside = sector || triangle;
        if (inside) count++;
        cout << (inside ? "Inside" : "Outside") << '\n';
    }
    cout << "Number of points inside = " << count << '\n';
}

// Дійсний корінь непарного степеня (також для від'ємного x).
double oddRoot(double x, double degree) {
    return copysign(pow(fabs(x), 1.0 / degree), x);
}

// Завдання 2, варіант 15. Виводимо кожний четвертий елемент.
void task2() {
    double x = readValue<double>("x = ", -1e100, 1e100);
    int n = readValue<int>("n = ", 1, 1000000);
    double sum = 0, previous = x;
    for (int k = 1; k <= n; k++) {
        double current = oddRoot(x, 2.0 * k + 1);
        double u = current - previous;
        sum += u;
        if (k % 4 == 0) cout << "u[" << k << "] = " << u << '\n';
        previous = current;
    }
    cout << "Sum = " << sum << '\n';
}

// Завдання 3. Дослідження збіжності ряду.
void task3() {
    double x = readValue<double>("x (nonzero) = ", -1e100, 1e100, true);
    const double e = 1e-5, g = 1e2;
    const int maxIterations = 1000000;
    cout << fixed << setprecision(15);
    // u_n = (-1)^n (3x-1)^(n-1) / (sqrt(n)*x)^3.
    // Ознака Даламбера: q = |3x-1|. При q=1 ряд абсолютно збіжний.
    bool convergent = x > 0 && x <= 2.0 / 3.0;
    double q = 3 * x - 1;
    int n = 1;
    double u = -1.0 / x / x / x, sum = u;
    while (isfinite(u) && isfinite(sum) && n < maxIterations &&
           (convergent ? fabs(u) >= e : fabs(u) <= g)) {
        if (n <= 10 || n % 1000 == 0)
            cout << "n=" << n << " u=" << u << " sum=" << sum << '\n';
        // Рекурентна формула для наступного елемента.
        u *= -q * pow(double(n) / (n + 1), 1.5);
        n++;
        sum += u;
    }
    cout << "n=" << n << " u=" << u << " sum=" << sum << '\n';
    cout << (convergent ? "Series converges absolutely.\n" : "Series diverges.\n");
    if (!isfinite(u) || !isfinite(sum)) cout << "Numerical overflow.\n";
    else if (n == maxIterations && (convergent ? fabs(u) >= e : fabs(u) <= g))
        cout << "Iteration limit reached; threshold not reached.\n";
    cout << defaultfloat << setprecision(10);
}

// Головне меню: цикл з післяумовою.
int main() {
    int menu;
    cout << setprecision(10);
    do {
        cout << "\nLab 5 | 14-15-26\n"
             << "1 - Figure\n2 - Series\n3 - Convergence\n-1 - Exit\n";
        menu = readValue<int>("Choose: ", -1, 3);
        switch (menu) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case -1: cout << "Exit...\n"; break;
        default: cout << "Wrong task!\n";
        }
    } while (menu != -1);
    return 0;
}
