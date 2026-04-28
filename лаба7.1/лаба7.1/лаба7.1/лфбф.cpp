#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

const int ROWS = 7;
const int COLS = 9;

// Генерація матриці
void generateMatrix(int T[ROWS][COLS], int minVal, int maxVal) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            T[i][j] = minVal + rand() % (maxVal - minVal + 1);
}

// Вивід матриці
void printMatrix(int T[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            cout << setw(5) << T[i][j];
        cout << endl;
    }
}

// Перевірка критерію
bool condition(int value, int i, int j) {
    // хоча б один індекс непарний
    bool hasOddIndex = (i % 2 != 0) || (j % 2 != 0);

    // додатній і має непарний індекс → НЕ беремо
    if (value > 0 && hasOddIndex)
        return false;

    return true;
}

// Обчислення + заміна
void processMatrix(int T[ROWS][COLS], int& count, int& sum) {
    count = 0;
    sum = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (condition(T[i][j], i, j)) {
                count++;
                sum += T[i][j];
                T[i][j] = 0;
            }
        }
    }
}

// Обмін рядків
void swapRows(int T[ROWS][COLS], int r1, int r2) {
    for (int j = 0; j < COLS; j++) {
        int temp = T[r1][j];
        T[r1][j] = T[r2][j];
        T[r2][j] = temp;
    }
}

// Порівняння рядків
bool shouldSwap(int a[COLS], int b[COLS]) {
    if (a[0] != b[0])
        return a[0] > b[0]; // ↑

    if (a[1] != b[1])
        return a[1] > b[1]; // ↑

    return a[2] < b[2]; // ↓
}

// Сортування рядків (bubble)
void sortMatrix(int T[ROWS][COLS]) {
    for (int i = 0; i < ROWS - 1; i++) {
        for (int j = 0; j < ROWS - i - 1; j++) {
            if (shouldSwap(T[j], T[j + 1])) {
                swapRows(T, j, j + 1);
            }
        }
    }
}

// --- MAIN ---
int main() {
    srand(time(0));

    int T[ROWS][COLS];

    generateMatrix(T, -41, 23);

    cout << "Original matrix:\n";
    printMatrix(T);

    // Сортування
    sortMatrix(T);
    cout << "\nSorted matrix:\n";
    printMatrix(T);

    // Обробка
    int count, sum;
    processMatrix(T, count, sum);

    cout << "\nProcessed matrix:\n";
    printMatrix(T);

    cout << "\nCount = " << count << endl;
    cout << "Sum = " << sum << endl;

    return 0;
}