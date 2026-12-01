#include <iostream>
#include "matrix.h"

using namespace std;

void wypisz(matrix& m, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << m.pokaz(i, j) << " ";
        }
        cout << endl;
    }
    cout << endl;
}

int main() {
    const int n = 30;
    int tablica[n * n];

    for (int i = 0; i < n * n; i++) {
        tablica[i] = i % 10;
    }

    matrix a;
    a.alokuj(n);
    a.wstaw(0, 0, 5);
    cout << a.pokaz(0, 0) << endl;

    matrix b(n);
    wypisz(b, n);

    matrix c(n, tablica);
    wypisz(c, n);

    matrix d(c);
    wypisz(d, n);

    a.nad_przekatna();
    wypisz(a, n);

    a.szachownica();
    wypisz(a, n);

    c + d;
    wypisz(c, n);

    c * d;
    wypisz(c, n);

    c + 5;
    wypisz(c, n);

    c * 2;
    wypisz(c, n);

    c - 3;
    wypisz(c, n);

    return 0;
}