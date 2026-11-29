#include "matrix.h"
#include <limits>
#include <stdexcept>
#include <utility>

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

    if (t == nullptr) {
        throw invalid_argument("Tablica nie moze byc nullptr.");
    }

    alokuj(n);

    for (size_t i = 0; i < static_cast<size_t>(n) * n; ++i) {
        dane[i] = t[i];
    }
}

matrix::matrix(matrix& m) {
    rozmiar = 0;
    dane.reset();

    if (m.rozmiar == 0) {
        return;
    }

    alokuj(m.rozmiar);

    if (dane != nullptr) {
        for (size_t i = 0; i < static_cast<size_t>(rozmiar) * rozmiar; ++i) {
            dane[i] = m.dane[i];
        }
    }
}

matrix::~matrix(void) {
}

matrix& matrix::alokuj(int n) {
    if (n <= 0) {
        throw invalid_argument("Rozmiar musi byc dodatni.");
    }

    if (static_cast<size_t>(n) >
        numeric_limits<size_t>::max() / sizeof(int) / static_cast<size_t>(n)) {
        throw length_error("Zbyt duza macierz.");
        }

    if (static_cast<size_t>(n) * n > pojemnosc) {
        unique_ptr<int[]> nowa(new int[static_cast<size_t>(n) * n]);

        for (size_t i = 0; i < static_cast<size_t>(n) * n; ++i) {
            nowa[i] = 0;
        }

        dane = move(nowa);
        pojemnosc = static_cast<size_t>(n) * n;
    }

    rozmiar = n;
    return *this;
}

matrix& matrix::wstaw(int x, int y, int wartosc) {
    if (x < 0 || x >= rozmiar || y < 0 || y >= rozmiar) {
        throw out_of_range("Indeks poza macierza.");
    }

    dane[static_cast<size_t>(x) * rozmiar + y] = wartosc;
    return *this;
}

int matrix::pokaz(int x, int y) {
    if (x < 0 || x >= rozmiar || y < 0 || y >= rozmiar) {
        throw out_of_range("Indeks poza macierza.");
    }

    return dane[static_cast<size_t>(x) * rozmiar + y];
}