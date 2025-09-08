#include <iostream>
#include <ctime>
using namespace std;

class Time {
private:
    int hours;
    int minutes;
    int seconds;

public:
    Time(int h = 0, int m = 0, int s = 0) : hours(h), minutes(m), seconds(s) {
        normalize();
    }

    ~Time() {}

    void input() {
        cout << "Введіть години: ";
        cin >> hours;
        cout << "Введіть хвилини: ";
        cin >> minutes;
        cout << "Введіть секунди: ";
        cin >> seconds;
        normalize();
    }

    void display() const {
        cout << (hours >= 0 && hours < 10 ? "0" : "") << hours << ":"
             << (minutes >= 0 && minutes < 10 ? "0" : "") << minutes << ":"
             << (seconds >= 0 && seconds < 10 ? "0" : "") << seconds;
    }

    void normalize() {
        int totalSeconds = hours * 3600 + minutes * 60 + seconds;
        if (totalSeconds < 0) totalSeconds = 0;
        hours = totalSeconds / 3600;
        totalSeconds %= 3600;
        minutes = totalSeconds / 60;
        seconds = totalSeconds % 60;
    }

    int getTotalSeconds() const {
        return hours * 3600 + minutes * 60 + seconds;
    }

    // Перевантаження оператора +
    Time operator+(const Time& other) const {
        Time result;
        int totalSeconds = getTotalSeconds() + other.getTotalSeconds();
        result.hours = totalSeconds / 3600;
        totalSeconds %= 3600;
        result.minutes = totalSeconds / 60;
        result.seconds = totalSeconds % 60;
        return result;
    }

    // Перевантаження оператора -
    Time operator-(const Time& other) const {
        Time result;
        int totalSeconds = getTotalSeconds() - other.getTotalSeconds();
        if (totalSeconds < 0) totalSeconds = 0;
        result.hours = totalSeconds / 3600;
        totalSeconds %= 3600;
        result.minutes = totalSeconds / 60;
        result.seconds = totalSeconds % 60;
        return result;
    }

    // Перевантаження оператора >
    bool operator>(const Time& other) const {
        return getTotalSeconds() > other.getTotalSeconds();
    }

    // Перевантаження оператора <
    bool operator<(const Time& other) const {
        return getTotalSeconds() < other.getTotalSeconds();
    }

    // Перевантаження оператора ==
    bool operator==(const Time& other) const {
        return getTotalSeconds() == other.getTotalSeconds();
    }
};

class Matrix {
private:
    int size;
    int** data;

public:
    // Конструктор з параметром
    Matrix(int n) : size(n) {
        if (size <= 0) {
            // Якщо розмір 0 або менше, не виділяємо пам'ять
            size = 0;
            data = nullptr;
            return;
        }

        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            // Ініціалізуємо нулями
            for (int j = 0; j < size; j++) {
                data[i][j] = 0;
            }
        }
    }

    Matrix(const Matrix& other) : size(other.size) {
        if (size <= 0 || !other.data) {
            size = 0;
            data = nullptr;
            return;
        }

        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;

        if (data) {
            for (int i = 0; i < size; i++) {
                delete[] data[i];
            }
            delete[] data;
        }

        size = other.size;
        if (size <= 0 || !other.data) {
            size = 0;
            data = nullptr;
            return *this;
        }

        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++) {
                data[i][j] = other.data[i][j];
            }
        }

        return *this;
    }

    ~Matrix() {
        if (data) {
            for (int i = 0; i < size; i++) {
                delete[] data[i];
            }
            delete[] data;
        }
    }

    void fillRandom(int min, int max) {
        if (!data) return; // Перевірка на нульовий вказівник

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                data[i][j] = min + rand() % (max - min + 1);
            }
        }
    }

    void display() const {
        if (!data) {
            cout << "Матриця порожня або недійсна" << endl;
            return;
        }

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                // Простий спосіб вирівнювання без setw
                if (data[i][j] < 10) cout << "   ";
                else if (data[i][j] < 100) cout << "  ";
                else if (data[i][j] < 1000) cout << " ";
                cout << data[i][j];
            }
            cout << endl;
        }
    }

    friend Matrix operator+(const Matrix& a, const Matrix& b);
    friend Matrix operator*(const Matrix& a, const Matrix& b);
};

Matrix operator+(const Matrix& a, const Matrix& b) {
    // Перевірка на нульові вказівники та розміри
    if (!a.data || !b.data || a.size != b.size || a.size <= 0) {
        cout << "Помилка: матриці недійсні або різного розміру!" << endl;
        return Matrix(0);
    }

    Matrix result(a.size);
    for (int i = 0; i < a.size; i++) {
        for (int j = 0; j < a.size; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return result;
}

Matrix operator*(const Matrix& a, const Matrix& b) {
    // Перевірка на нульові вказівники та розміри
    if (!a.data || !b.data || a.size != b.size || a.size <= 0) {
        cout << "Помилка: матриці недійсні або різного розміру!" << endl;
        return Matrix(0);
    }

    Matrix result(a.size);
    for (int i = 0; i < a.size; i++) {
        for (int j = 0; j < a.size; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < a.size; k++) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }
    return result;
}

// Функція для роботи з класом Time
void workWithTime() {
    cout << "\n=== Робота з класом Time ===" << endl;
    Time t1, t2;
    cout << "Введіть перший час:" << endl;
    t1.input();
    cout << "Введіть другий час:" << endl;
    t2.input();

    cout << "\nЧас 1: ";
    t1.display();
    cout << endl;
    cout << "Час 2: ";
    t2.display();
    cout << endl;

    Time sum = t1 + t2;
    cout << "\nСума: ";
    sum.display();
    cout << endl;

    Time diff = t1 - t2;
    cout << "Різниця: ";
    diff.display();
    cout << endl;

    cout << "\nПорівняння:" << endl;
    cout << "t1 > t2: " << (t1 > t2 ? "Так" : "Ні") << endl;
    cout << "t1 < t2: " << (t1 < t2 ? "Так" : "Ні") << endl;
    cout << "t1 == t2: " << (t1 == t2 ? "Так" : "Ні") << endl;
}

// Функція для роботи з класом Matrix
void workWithMatrix() {
    cout << "\n=== Робота з класом Matrix ===" << endl;

    int size;
    cout << "Введіть розмір матриць: ";
    cin >> size;

    if (size <= 0) {
        cout << "Помилка: розмір матриці повинен бути більше 0" << endl;
        return;
    }

    Matrix m1(size), m2(size);

    int min, max;
    cout << "Введіть мінімальне значення для випадкових чисел: ";
    cin >> min;
    cout << "Введіть максимальне значення для випадкових чисел: ";
    cin >> max;

    if (min > max) {
        swap(min, max);
    }

    m1.fillRandom(min, max);
    m2.fillRandom(min, max);

    cout << "\nМатриця 1:" << endl;
    m1.display();
    cout << "\nМатриця 2:" << endl;
    m2.display();

    Matrix sum_m = m1 + m2;
    cout << "\nСума матриць:" << endl;
    sum_m.display();

    Matrix prod_m = m1 * m2;
    cout << "\nДобуток матриць:" << endl;
    prod_m.display();
}

int main() {
    srand(time(0));

    int choice;
    bool exit = false;

    while (!exit) {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1. Робота з класом Time (перевантаження операторів як методи класу)" << endl;
        cout << "2. Робота з класом Matrix (перевантаження операторів як дружні функції)" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
            case 1:
                workWithTime();
                break;
            case 2:
                workWithMatrix();
                break;
            case 0:
                exit = true;
                cout << "\nДо побачення!" << endl;
                break;
            default:
                cout << "\nНеправильний вибір. Спробуйте ще раз." << endl;
        }
    }

    return 0;
}