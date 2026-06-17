#include <iostream>

using namespace std;

void addColumn(int**& arr, int rows, int& cols, int pos, int* newCol) {
    int** temp = new int* [rows];
    for (int i = 0; i < rows; ++i) {
        temp[i] = new int[cols + 1];
        int colIdx = 0;
        for (int j = 0; j <= cols; ++j) {
            if (j == pos) {
                temp[i][j] = newCol[i];
            }
            else {
                temp[i][j] = arr[i][colIdx++];
            }
        }
    }
    for (int i = 0; i < rows; ++i) {
        delete[] arr[i];
    }
    delete[] arr;
    arr = temp;
    cols++;
}

void deleteColumn(int**& arr, int rows, int& cols, int pos) {
    if (pos < 0 || pos >= cols) return;
    int** temp = new int* [rows];
    for (int i = 0; i < rows; ++i) {
        temp[i] = new int[cols - 1];
        int colIdx = 0;
        for (int j = 0; j < cols; ++j) {
            if (j == pos) continue;
            temp[i][colIdx++] = arr[i][j];
        }
    }
    for (int i = 0; i < rows; ++i) {
        delete[] arr[i];
    }
    delete[] arr;
    arr = temp;
    cols--;
}

void shiftMatrix(int** arr, int M, int N, char dir, int steps) {
    if (dir == 'R' || dir == 'r') {
        steps = steps % N;
        for (int s = 0; s < steps; ++s) {
            for (int i = 0; i < M; ++i) {
                int temp = arr[i][N - 1];
                for (int j = N - 1; j > 0; --j) {
                    arr[i][j] = arr[i][j - 1];
                }
                arr[i][0] = temp;
            }
        }
    }
    else if (dir == 'L' || dir == 'l') {
        steps = steps % N;
        for (int s = 0; s < steps; ++s) {
            for (int i = 0; i < M; ++i) {
                int temp = arr[i][0];
                for (int j = 0; j < N - 1; ++j) {
                    arr[i][j] = arr[i][j + 1];
                }
                arr[i][N - 1] = temp;
            }
        }
    }
    else if (dir == 'D' || dir == 'd') {
        steps = steps % M;
        for (int s = 0; s < steps; ++s) {
            for (int j = 0; j < N; ++j) {
                int temp = arr[M - 1][j];
                for (int i = M - 1; i > 0; --i) {
                    arr[i][j] = arr[i - 1][j];
                }
                arr[0][j] = temp;
            }
        }
    }
    else if (dir == 'U' || dir == 'u') {
        steps = steps % M;
        for (int s = 0; s < steps; ++s) {
            for (int j = 0; j < N; ++j) {
                int temp = arr[0][j];
                for (int i = 0; i < M - 1; ++i) {
                    arr[i][j] = arr[i + 1][j];
                }
                arr[M - 1][j] = temp;
            }
        }
    }
}

int** transpose(int** arr, int rows, int cols, int& newRows, int& newCols) {
    newRows = cols;
    newCols = rows;
    int** transposed = new int* [newRows];
    for (int i = 0; i < newRows; ++i) {
        transposed[i] = new int[newCols];
        for (int j = 0; j < newCols; ++j) {
            transposed[i][j] = arr[j][i];
        }
    }
    return transposed;
}

bool isEqual(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) return false;
        i++;
    }
    return str1[i] == str2[i];
}

void copyStr(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}


int main() {
    
    int count = 2;
    char*** db = new char** [2];
    db[0] = new char* [count];
    db[1] = new char* [count];

    for (int i = 0; i < count; ++i) {
        db[0][i] = new char[50];
        db[1][i] = new char[50];
    }

    copyStr(db[0][0], "Ivan");   
    copyStr(db[1][0], "111");
    copyStr(db[0][1], "Petro");  
    copyStr(db[1][1], "222");

    char searchName[50] = "Ivan";
    for (int i = 0; i < count; ++i) {
        if (isEqual(db[0][i], searchName)) {
            cout << "Found by name: " << db[0][i] << " - " << db[1][i] << "\n";
        }
    }

    char searchPhone[50] = "222";
    for (int i = 0; i < count; ++i) {
        if (isEqual(db[1][i], searchPhone)) {
            cout << "Found by phone: " << db[0][i] << " - " << db[1][i] << "\n";
        }
    }

    copyStr(db[1][0], "999");
    cout << "Changed Ivan's phone to: " << db[1][0] << "\n";

    for (int i = 0; i < count; ++i) {
        delete[] db[0][i];
        delete[] db[1][i];
    }
    delete[] db[0];
    delete[] db[1];
    delete[] db;


}