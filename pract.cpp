cpp #include <iostream>
#include <vector>
#include <string>
#include <locale>
#include <iomanip>

using namespace std;

const int SIZE = 15;

struct Word {
    wstring text;
    int row = -1, col = -1;
    bool horizontal = true;
    bool placed = false;
    int number = 0;
};

wchar_t solution[SIZE][SIZE];     // Поле с ответом
wchar_t templateGrid[SIZE][SIZE]; // Пустой кроссворд с номерами и стрелками

void initGrids() {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j) {
            solution[i][j] = L'.';
            templateGrid[i][j] = L'.';
        }
}

void printGrid(wchar_t grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j)
            wcout << setw(2) << grid[i][j];
        wcout << endl;
    }
}

bool canPlaceHorizontally(const wstring& word, int row, int col) {
    if (col + word.size() > SIZE) return false;
    for (int i = 0; i < word.size(); ++i) {
        wchar_t c = solution[row][col + i];
        if (c != L'.' && c != word[i]) return false;
    }
    return true;
}

bool canPlaceVertically(const wstring& word, int row, int col) {
    if (row + word.size() > SIZE) return false;
    for (int i = 0; i < word.size(); ++i) {
        wchar_t c = solution[row + i][col];
        if (c != L'.' && c != word[i]) return false;
    }
    return true;
}

void placeHorizontally(const Word& w) {
    for (int i = 0; i < w.text.size(); ++i)
        solution[w.row][w.col + i] = w.text[i];
}

void placeVertically(const Word& w) {
    for (int i = 0; i < w.text.size(); ++i)
        solution[w.row + i][w.col] = w.text[i];
}

bool tryPlaceWord(Word& w, const vector<Word>& placedWords) {
    for (const Word& pw : placedWords) {
        for (int i = 0; i < pw.text.size(); ++i) {
            for (int j = 0; j < w.text.size(); ++j) {
                if (pw.text[i] == w.text[j]) {
                    int row, col;
                    if (pw.horizontal) {
                        row = pw.row - j;
                        col = pw.col + i;
                        if (row >= 0 && row + w.text.size() <= SIZE &&
                            canPlaceVertically(w.text, row, col)) {
                            w.row = row;
                            w.col = col;
                            w.horizontal = false;
                            placeVertically(w);
                            return true;
                        }
                    }
                    else {
                        row = pw.row + i;
                        col = pw.col - j;
                        if (col >= 0 && col + w.text.size() <= SIZE &&
                            canPlaceHorizontally(w.text, row, col)) {
                            w.row = row;
                            w.col = col;
                            w.horizontal = true;
                            placeHorizontally(w);
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Обновлённая функция: первая буква — номер, вторая — стрелка
void buildTemplateGrid(const vector<Word>& words) {
    for (const auto& w : words) {
        if (!w.placed) continue;

        wchar_t numChar = (w.number <= 9) ? (L'0' + w.number) : (L'A' + (w.number - 10));
        wchar_t arrow = w.horizontal ? L'→' : L'↓';

        templateGrid[w.row][w.col] = numChar;

        if (w.text.size() >= 2) {
            if (w.horizontal && w.col + 1 < SIZE)
                templateGrid[w.row][w.col + 1] = arrow;
            else if (!w.horizontal && w.row + 1 < SIZE)
                templateGrid[w.row + 1][w.col] = arrow;
        }
    }
}

int main() {
    // Включаем поддержку русского языка в консоли
    locale::global(locale(""));

    initGrids();

    // Список слов
    vector<Word> words = {
        {L"ИНДУКЦИЯ"}, {L"ОРГАНИЗАЦИЯ"}, {L"ОПОВЕЩЕНИЕ"}, {L"ФЕХТОВАНИЕ"}, {L"НОВИЗНА"},
        {L"АККУРАТНОСТЬ"}, {L"КУЛЬТУРА"}, {L"КРЕЩЕНИЕ"}, {L"ОТВЕРСТИЕ"}, {L"МЕЛ"}
    };


    // Первое слово по центру
    Word& first = words[0];
    first.row = SIZE / 2;
    first.col = (SIZE - first.text.size()) / 2;
    first.horizontal = true;
    first.number = 1;
    placeHorizontally(first);
    first.placed = true;

    vector<Word> placedWords = { first };
    int wordNum = 2;

    for (int i = 1; i < words.size(); ++i) {
        if (tryPlaceWord(words[i], placedWords)) {
            words[i].placed = true;
            words[i].number = wordNum++;
            placedWords.push_back(words[i]);
        }
    }

    // Составляем шаблон с номерами и стрелками
    buildTemplateGrid(words);

    // Вывод поля с ответом
    wcout << L"\nПоле с ответом:\n";
    printGrid(solution);

    // Вывод шаблона
    wcout << L"\nПустое поле (с номерами и стрелками):\n";
    printGrid(templateGrid);

    // Вывод списка слов
    wcout << L"\nСписок слов:\n";
    for (const auto& w : words) {
        if (!w.placed) continue;
        wcout << w.number << L". " << w.text << L" (" << w.row << L"," << w.col << L") "
            << (w.horizontal ? L"горизонтально" : L"вертикально") << endl;
    }

    return 0;
}
