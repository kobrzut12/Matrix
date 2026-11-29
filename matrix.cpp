#pragma once
#include "matrix.h"
using namespace std;

matrix::matrix() {
    rozmiar = 0;
    dane.reset();
}

matrix::matrix(int n) {
    rozmiar = 0;
    dane.reset();
    alokuj(n);
}

matrix::matrix(int n, int* t) {
    rozmiar = 0;
    dane.reset();
    alokuj(n);
    if (t == nullptr || n <= 0) {
        return;
    }
    for (int i = 0; i < n * n; ++i) {
        dane[i] = t[i];
    }
}

matrix::matrix(matrix& m) {
    rozmiar = 0;
    dane.reset();
    alokuj(m.rozmiar);
    if (dane != nullptr) {
        for (int i = 0; i < rozmiar * rozmiar; ++i) {
            dane[i] = m.dane[i];
        }
    }
}

matrix::~matrix(void) {
}

matrix& matrix::alokuj(int n) {
    if (n <= 0) {
        rozmiar = 0;
        dane.reset();
        return *this;
    }

    unique_ptr<int[]> nowa(new int[n * n]);
    for (int i = 0; i < n * n; ++i) {
        nowa[i] = 0;
    }
    dane = move(nowa);
    rozmiar = n;
    return *this;
}

matrix& matrix::wstaw(int x, int y, int wartosc) {
    if (x >= 0 && x < rozmiar && y >= 0 && y < rozmiar) {
        dane[y * rozmiar + x] = wartosc;
    }
    return *this;
}

int matrix::pokaz(int x, int y) {
    if (x < 0 || x >= rozmiar || y < 0 || y >= rozmiar) {
        return 0;
    }
    return dane[y * rozmiar + x];
}
