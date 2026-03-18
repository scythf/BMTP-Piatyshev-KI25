#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>

void DisplayHeader() {
    wprintf(L"========================================================\n");
    wprintf(L"|            АНАЛІЗ ТЕКСТУ (Unicode UTF-8)             |\n");
    wprintf(L"========================================================\n");
    wprintf(L"| Обробка речення на наявність слова 'програма'        |\n");
    wprintf(L"| Автор: Пятишев Микола, гр. КІ-25                     |\n");
    wprintf(L"========================================================\n\n");
}

int main() {
    setlocale(LC_ALL, ".UTF8");
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    DisplayHeader();

    wprintf(L"Введіть речення (в кінці має бути '.', '!' або '?'):\n>> ");

    wchar_t sentence[512];
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD readCount;

    ReadConsoleW(hIn, sentence, 512, &readCount, NULL);

    // Видаляємо зайві символи в кінці
    while (readCount > 0 && (sentence[readCount - 1] == L'\r' || sentence[readCount - 1] == L'\n')) {
        readCount--;
    }
    sentence[readCount] = L'\0';

    if (readCount == 0) {
        wprintf(L"\n[Помилка] Ви не ввели текст.\n");
    } else {
        wchar_t last = sentence[readCount - 1];
        if (last != L'.' && last != L'!' && last != L'?') {
            wprintf(L"\n[Увага] Речення має закінчуватися розділовим знаком (., !, ?).\n");
        } else {
            // Перетворення в нижній регістр для пошуку без врахування регістру
            wchar_t temp[512];
            for (DWORD i = 0; i <= readCount; i++) {
                temp[i] = towlower(sentence[i]);
            }

            if (wcsstr(temp, L"програма") != NULL) {
                wprintf(L"\nРЕЗУЛЬТАТ: Слово 'програма' ЗНАЙДЕНО у тексті.\n");
            } else {
                wprintf(L"\nРЕЗУЛЬТАТ: Слово 'програма' НЕ ЗНАЙДЕНО.\n");
            }
        }
    }

    wprintf(L"\nНатисніть Enter для завершення...");
    fflush(stdin);
    getwchar();
    return 0;
}
