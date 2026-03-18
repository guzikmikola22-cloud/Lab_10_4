#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <Windows.h>

using namespace std;

int GetRealLength(const string& str) {
    int len = 0;
    for (char c : str) {
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) len++;
    }
    return len;
}

void PrintCentered(string text, int width) {
    int realLen = GetRealLength(text);
    int pad = width - realLen;
    if (pad < 0) pad = 0;
    int padLeft = pad / 2;
    int padRight = pad - padLeft;
    cout << string(padLeft, ' ') << text << string(padRight, ' ');
}

// Форматування чисел для таблиці без зайвих нулів
string FormatDouble(double val) {
    ostringstream out;
    out << val;
    return out.str();
}

// === ФУНКЦІЇ СТВОРЕННЯ ФАЙЛІВ ===

// Файл 1: Назва та Ціна
void AppendToFile1(const string& filename) {
    ofstream fout(filename, ios::app);
    if (!fout) { cout << "Помилка відкриття файлу!\n"; return; }
    char ch; string name; double price;
    do {
        cout << "Введіть назву продукту (одне слово): "; cin >> name;
        cout << "Введіть ціну: "; cin >> price;
        fout << name << " " << price << endl;
        cout << "Додати ще продукт? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fout.close();
    cout << "Дані збережено.\n";
}

// Файл 2: Назва та Кількість
void AppendToFile2(const string& filename) {
    ofstream fout(filename, ios::app);
    if (!fout) { cout << "Помилка відкриття файлу!\n"; return; }
    char ch; string name; int qty;
    do {
        cout << "Введіть назву продукту (одне слово): "; cin >> name;
        cout << "Введіть кількість: "; cin >> qty;
        fout << name << " " << qty << endl;
        cout << "Додати ще продукт? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fout.close();
    cout << "Дані збережено.\n";
}

// === ЛОГІКА ПОШУКУ (ЗАМІСТЬ МАСИВІВ) ===

// Перевіряє, чи вже записаний продукт у фінальний Файл 3
bool IsProductInFile(const string& filename, const string& targetName) {
    ifstream fin(filename);
    if (!fin) return false;
    string name; int qty; double price;
    while (fin >> name >> qty >> price) {
        if (name == targetName) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

// Шукає кількість продукту у Файлі 2
int GetQuantityFromFile2(const string& filename, const string& targetName) {
    ifstream fin(filename);
    if (!fin) return 0;
    string name; int qty;
    while (fin >> name >> qty) {
        if (name == targetName) {
            fin.close();
            return qty;
        }
    }
    fin.close();
    return 0; // Якщо не знайдено, кількість 0
}

// Шукає ціну продукту у Файлі 1
double GetPriceFromFile1(const string& filename, const string& targetName) {
    ifstream fin(filename);
    if (!fin) return 0.0;
    string name; double price;
    while (fin >> name >> price) {
        if (name == targetName) {
            fin.close();
            return price;
        }
    }
    fin.close();
    return 0.0; // Якщо не знайдено, ціна 0.0
}

// === ГОЛОВНА ФУНКЦІЯ ЗЛИТТЯ ФАЙЛІВ ===
void CombineFiles(const string& file1, const string& file2, const string& file3) {
    // 1. Очищаємо/створюємо Файл 3
    ofstream foutClear(file3);
    foutClear.close();

    string name; double price; int qty;

    // 2. Проходимо по Файлу 1
    ifstream fin1(file1);
    if (fin1) {
        while (fin1 >> name >> price) {
            if (!IsProductInFile(file3, name)) { // Уникаємо дублікатів
                qty = GetQuantityFromFile2(file2, name);
                ofstream fout(file3, ios::app);
                fout << name << " " << qty << " " << price << endl;
                fout.close();
            }
        }
        fin1.close();
    }

    // 3. Проходимо по Файлу 2 (додаємо те, чого не було у Файлі 1)
    ifstream fin2(file2);
    if (fin2) {
        while (fin2 >> name >> qty) {
            if (!IsProductInFile(file3, name)) { // Перевіряємо, чи ще не додали
                price = GetPriceFromFile1(file1, name);
                ofstream fout(file3, ios::app);
                fout << name << " " << qty << " " << price << endl;
                fout.close();
            }
        }
        fin2.close();
    }
    cout << "Файли успішно об'єднано! Результат у " << file3 << "\n";
}

// === ФУНКЦІЇ ПЕРЕГЛЯДУ ФАЙЛІВ ===
void ViewFile1(const string& filename) {
    ifstream fin(filename);
    if (!fin) { cout << "Файл порожній або не існує.\n"; return; }
    cout << "\n" << string(35, '-') << "\n|";
    PrintCentered("Продукт", 15); cout << "|"; PrintCentered("Ціна", 17); cout << "|\n" << string(35, '-') << "\n";
    string name; double price;
    while (fin >> name >> price) {
        cout << "|"; PrintCentered(name, 15); cout << "|"; PrintCentered(FormatDouble(price), 17); cout << "|\n";
    }
    cout << string(35, '-') << "\n";
    fin.close();
}

void ViewFile2(const string& filename) {
    ifstream fin(filename);
    if (!fin) { cout << "Файл порожній або не існує.\n"; return; }
    cout << "\n" << string(35, '-') << "\n|";
    PrintCentered("Продукт", 15); cout << "|"; PrintCentered("Кількість", 17); cout << "|\n" << string(35, '-') << "\n";
    string name; int qty;
    while (fin >> name >> qty) {
        cout << "|"; PrintCentered(name, 15); cout << "|"; PrintCentered(to_string(qty), 17); cout << "|\n";
    }
    cout << string(35, '-') << "\n";
    fin.close();
}

void ViewFile3(const string& filename) {
    ifstream fin(filename);
    if (!fin) { cout << "Файл порожній або не існує.\n"; return; }
    cout << "\n" << string(53, '-') << "\n|";
    PrintCentered("Продукт", 15); cout << "|"; PrintCentered("Кількість", 15); cout << "|"; PrintCentered("Ціна", 19); cout << "|\n" << string(53, '-') << "\n";
    string name; int qty; double price;
    while (fin >> name >> qty >> price) {
        cout << "|"; PrintCentered(name, 15); cout << "|"; PrintCentered(to_string(qty), 15); cout << "|"; PrintCentered(FormatDouble(price), 19); cout << "|\n";
    }
    cout << string(53, '-') << "\n";
    fin.close();
}

// === ГОЛОВНЕ МЕНЮ ===
int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    string file1, file2, file3;
    cout << "Введіть ім'я Файлу 1 (наприклад, f1.txt): "; cin >> file1;
    cout << "Введіть ім'я Файлу 2 (наприклад, f2.txt): "; cin >> file2;
    cout << "Введіть ім'я Файлу 3 (результат, наприклад, f3.txt): "; cin >> file3;

    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n"
            << "1. Додати дані у Файл 1 (Продукт + Ціна)\n"
            << "2. Додати дані у Файл 2 (Продукт + Кількість)\n"
            << "3. Переглянути Файл 1\n"
            << "4. Переглянути Файл 2\n"
            << "5. ОБ'ЄДНАТИ ФАЙЛИ у Файл 3 (без дублікатів)\n"
            << "6. Переглянути Файл 3 (Результат)\n"
            << "0. Вихід\n"
            << "Ваш вибір: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear(); cin.ignore(32767, '\n');
            cout << "Помилка! Введіть число.\n"; continue;
        }

        switch (choice) {
        case 1: AppendToFile1(file1); break;
        case 2: AppendToFile2(file2); break;
        case 3: ViewFile1(file1); break;
        case 4: ViewFile2(file2); break;
        case 5: CombineFiles(file1, file2, file3); break;
        case 6: ViewFile3(file3); break;
        case 0: cout << "Робота завершена.\n"; break;
        default: cout << "Невірний вибір.\n";
        }
    } while (choice != 0);

    return 0;
}