#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <wchar.h>
#include <locale.h>

int main() {
    // Налаштування мови та Unicode
    setlocale(LC_ALL, ".UTF8");
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    wprintf(L"========================================================\n");
    wprintf(L"|          ОБРОБКА МАСИВУ НАТУРАЛЬНИХ ЧИСЕЛ            |\n");
    wprintf(L"========================================================\n");
    wprintf(L"| Виконав: Пятишев Микола (гр. КІ-25)                  |\n");
    wprintf(L"| Примітка: Приймаються лише числа 1, 2, 3...          |\n");
    wprintf(L"========================================================\n\n");

    int data[16]; // Змінюємо на int, бо натуральні числа - цілі
    int min_idx = 0, max_idx = 0;

    wprintf(L"Введіть 16 натуральних чисел:\n");

    for (int i = 0; i < 16; i++) {
        wprintf(L"Число [%d]: ", i + 1);

        float inputTemp; // Тимчасова змінна для перевірки на цілісність
        if (wscanf(L"%f", &inputTemp) != 1) {
            wprintf(L"!! Помилка: Введіть число !!\n");
            while (getwchar() != L'\n');
            i--; continue;
        }

        // ПЕРЕВІРКА НА НАТУРАЛЬНІСТЬ:
        // 1. Число має бути цілим (inputTemp == (int)inputTemp)
        // 2. Число має бути більшим за 0 (inputTemp > 0)
        if (inputTemp <= 0 || inputTemp != (int)inputTemp) {
            wprintf(L"!! Помилка: Число '%g' не є натуральним (треба ціле > 0) !!\n", inputTemp);
            while (getwchar() != L'\n');
            i--; continue;
        }

        data[i] = (int)inputTemp; // Записуємо вже перевірене число

        // Пошук індексів
        if (data[i] < data[min_idx]) min_idx = i;
        if (data[i] > data[max_idx]) max_idx = i;
    }

    wprintf(L"\n--------------------------------------------------------\n");
    wprintf(L"РЕЗУЛЬТАТ ОБЧИСЛЕНЬ:\n");
    wprintf(L"Порядковий номер МАКСИМАЛЬНОГО: %d (значення: %d)\n", max_idx + 1, data[max_idx]);
    wprintf(L"Порядковий номер МІНІМАЛЬНОГО:  %d (значення: %d)\n", min_idx + 1, data[min_idx]);
    wprintf(L"--------------------------------------------------------\n");

    wprintf(L"\nРоботу завершено. Натисніть Enter...");
    fflush(stdin);
    getwchar();
    getwchar();
    return 0;
}
