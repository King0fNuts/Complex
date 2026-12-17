
#include <iostream>
#include<vector>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;


void show(vector<vector<int>> &matrix) {
    size_t columns = 0;   // длина самой длинной строки
    int width = 1;        // ширина самого длинного числа

    for (const auto &row : matrix) {
        if (row.size() > columns) {
            columns = row.size();
        }

        for (int value : row) {
            int length = (value < 0) ? 1 : 0;   // место под минус
            int number = value;

            do {
                ++length;
                number /= 10;
            } while (number != 0);

            if (length > width) {
                width = length;
            }
        }
    }

    // нет строк или все строки пустые
    if (columns == 0) {
        cout << "Матрица пуста" << endl;
        return;
    }

    for (const auto &row : matrix) {
        cout << "|";
        for (size_t j = 0; j < columns; ++j) {
            cout << " " << setw(width);

            if (j < row.size()) {
                cout << row[j];
            } else {
                cout << "-";    // элемента нет
            }

            cout << " |";
        }
        cout << endl;
    }
    cout <<"--------------------------------------------------"<< endl;
}
 
// Оставляет в матрице только локальные максимумы, остальные элементы заменяет на 0.
// Локальный максимум - элемент СТРОГО больше всех своих соседей
// (до 8 штук: по горизонтали, вертикали и диагоналям).
void localMax(vector<vector<int>> &matrix)
{
    // Копия исходных значений: сравнивать нужно с ними,
    // а не с уже обнулёнными элементами
    const vector<vector<int>> source = matrix;
 
    // Знаковый тип нужен, чтобы индекс соседа мог быть равен -1
    const int rows = static_cast<int>(source.size());
 
    // Для пустой матрицы и пустых строк циклы просто не выполнятся
    for (int i = 0; i < rows; ++i)
    {
        // Длина берётся для каждой строки: строки могут быть разными
        const int cols = static_cast<int>(source[i].size());
 
        for (int j = 0; j < cols; ++j)
        {
            bool isMax = true;
 
            // Обход окна 3x3 с центром в (i, j)
            for (int di = -1; di <= 1 && isMax; ++di)
            {
                const int ni = i + di;
 
                // Строка за пределами матрицы
                if (ni < 0 || ni >= rows)
                    continue;
 
                for (int dj = -1; dj <= 1; ++dj)
                {
                    const int nj = j + dj;
 
                    // Сам элемент не является своим соседом
                    if (di == 0 && dj == 0)
                        continue;
 
                    // Столбец за пределами соседней строки
                    if (nj < 0 || nj >= static_cast<int>(source[ni].size()))
                        continue;
 
                    // Найден сосед не меньше текущего - это не максимум
                    if (source[ni][nj] >= source[i][j])
                    {
                        isMax = false;
                        break;
                    }
                }
            }
 
            // Всё, что не является максимумом, обнуляем
            if (!isMax)
                matrix[i][j] = 0;
        }
    }
 
    // Вывод результата (в том числе для пустой матрицы)
    show(matrix);
}
void sortColumns(vector<vector<int>> &matrix)
{
    // Число столбцов равно длине самой длинной строки.
    // Для пустой матрицы останется 0, и сортировать будет нечего.
    size_t cols = 0;
    for (const auto &row : matrix)
        if (row.size() > cols)
            cols = row.size();
 
    for (size_t j = 0; j < cols; ++j)
    {
        // Собираем существующие элементы текущего столбца
        vector<int> column;
        for (const auto &row : matrix)
            if (j < row.size())
                column.push_back(row[j]);
 
        // Сортировка вставками
        // (для столбца из одного элемента, например в матрице 1x1, цикл не выполнится)
        for (size_t i = 1; i < column.size(); ++i)
        {
            int key = column[i];
            size_t k = i;
 
            // Сдвигаем большие элементы вниз, освобождая место для key
            while (k > 0 && column[k - 1] > key)
            {
                column[k] = column[k - 1];
                --k;
            }
            column[k] = key;
        }
 
        // Возвращаем значения на места, пропуская короткие строки
        size_t next = 0;
        for (auto &row : matrix)
            if (j < row.size())
                row[j] = column[next++];
    }
    show(matrix);
}
void saddlePoints(vector<vector<int>> &matrix)
{
    size_t rows = matrix.size();
    size_t maxCols = 0;

    for (const auto &row : matrix)
    {
        if (row.size() > maxCols)
            maxCols = row.size();
    }

    if (rows > 0 && maxCols > 0)
    {
        // Минимум каждой непустой строки; для пустой строки задаём условный маркер
        const int INF = numeric_limits<int>::max();
        vector<int> rowMin(rows, INF);

        // Текущий максимум для каждого столбца; флаг покажет, встречался ли хоть один элемент
        vector<int> colMax(maxCols, 0);
        vector<bool> hasColElem(maxCols, false);

        // Сначала находим все минимумы строк и максимумы столбцов по исходным значениям,
        // чтобы обнуление не исказило проверку
        for (size_t i = 0; i < rows; ++i)
        {
            for (size_t j = 0; j < matrix[i].size(); ++j)
            {
                int val = matrix[i][j];

                if (val < rowMin[i])
                    rowMin[i] = val;

                if (!hasColElem[j] || val > colMax[j])
                {
                    colMax[j] = val;
                    hasColElem[j] = true;
                }
            }
        }

        // Обнуляем элементы, которые не являются одновременно минимумом строки и максимумом столбца
        for (size_t i = 0; i < rows; ++i)
        {
            for (size_t j = 0; j < matrix[i].size(); ++j)
            {
                if (matrix[i][j] != rowMin[i] || matrix[i][j] != colMax[j])
                    matrix[i][j] = 0;
            }
        }
    }

    show(matrix);
}
vector<vector<int>> matrix() {
    const int rows = 5;  // количество строк
    const int cols = 7;  // количество столбцов

    // Матрица rows × cols, изначально заполненная нулями
    vector<vector<int>> result(rows, vector<int>(cols, 0));

    int value = 1;       // первое значение
    const int step = 2;  // шаг между соседними значениями

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            // Чётные строки (0, 2, 4) заполняем слева направо,
            // нечётные (1, 3) — справа налево
            int col = (i % 2 == 0) ? j : cols - 1 - j;

            result[i][col] = value;  // записываем значение в ячейку
            value += step;           // переходим к следующему значению
        }
    }

    return result;  // возвращаем заполненную матрицу
}
 

int main() {
    setlocale(LC_ALL, "");

    auto mat = matrix();
    localMax(mat);
    sortColumns(mat);
    saddlePoints(mat);

    return 0;

}
 

