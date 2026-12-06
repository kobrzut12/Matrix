#include "matrix.h"
#include <algorithm>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

namespace {
mt19937& generator() {
    static mt19937 engine(random_device{}());
    return engine;
}
}

/**
 * @brief Metody str 1.
 * @author Kamil
 */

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

matrix& matrix::odwroc(void) {
    for (int i = 0; i < rozmiar; ++i) {
        for (int j = i + 1; j < rozmiar; ++j) {
            swap(dane[static_cast<size_t>(i) * rozmiar + j],
                 dane[static_cast<size_t>(j) * rozmiar + i]);
        }
    }
    return *this;
}

matrix& matrix::losuj(void) {
    uniform_int_distribution<int> distribution(0, 9);
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] = distribution(generator());
    }
    return *this;
}

matrix& matrix::losuj(int x) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    if (x < 0 || static_cast<size_t>(x) > liczba_elementow) {
        throw invalid_argument("Liczba losowanych pol jest nieprawidlowa.");
    }
    if (x == 0) {
        return *this;
    }

    vector<size_t> pozycje(liczba_elementow);
    iota(pozycje.begin(), pozycje.end(), 0);
    shuffle(pozycje.begin(), pozycje.end(), generator());

    uniform_int_distribution<int> distribution(0, 9);
    for (int i = 0; i < x; ++i) {
        dane[pozycje[static_cast<size_t>(i)]] = distribution(generator());
    }
    return *this;
}

matrix& matrix::diagonalna(int* t) {
    if (t == nullptr) {
        throw invalid_argument("Tablica nie moze byc nullptr.");
    }

    for (int i = 0; i < rozmiar; ++i) {
        for (int j = 0; j < rozmiar; ++j) {
            dane[static_cast<size_t>(i) * rozmiar + j] = (i == j) ? t[i] : 0;
        }
    }
    return *this;
}

matrix& matrix::diagonalna_k(int k, int* t) {
    if (t == nullptr) {
        throw invalid_argument("Tablica nie moze byc nullptr.");
    }
    if (k == 0) {
        return diagonalna(t);
    }
    if (rozmiar <= 0 || k < -(rozmiar - 1) || k > rozmiar - 1) {
        throw out_of_range("Numer przekatnej poza macierza.");
    }

    for (size_t i = 0; i < static_cast<size_t>(rozmiar) * rozmiar; ++i) {
        dane[i] = 0;
    }

    int x = k < 0 ? -k : 0;
    int y = k > 0 ? k : 0;
    for (int i = 0; x + i < rozmiar && y + i < rozmiar; ++i) {
        dane[static_cast<size_t>(x + i) * rozmiar + (y + i)] = t[i];
    }
    return *this;
}

matrix& matrix::kolumna(int x, int* t) {
    if (x < 0 || x >= rozmiar) {
        throw out_of_range("Indeks kolumny poza macierza.");
    }
    if (t == nullptr) {
        throw invalid_argument("Tablica nie moze byc nullptr.");
    }

    for (int i = 0; i < rozmiar; ++i) {
        dane[static_cast<size_t>(i) * rozmiar + x] = t[i];
    }
    return *this;
}

matrix& matrix::wiersz(int y, int* t) {
    if (y < 0 || y >= rozmiar) {
        throw out_of_range("Indeks wiersza poza macierza.");
    }
    if (t == nullptr) {
        throw invalid_argument("Tablica nie moze byc nullptr.");
    }

    for (int i = 0; i < rozmiar; ++i) {
        dane[static_cast<size_t>(y) * rozmiar + i] = t[i];
    }
    return *this;
}

matrix& matrix::przekatna(void) {
    for (int i = 0; i < rozmiar; ++i) {
        for (int j = 0; j < rozmiar; ++j) {
            dane[static_cast<size_t>(i) * rozmiar + j] = (i == j) ? 1 : 0;
        }
    }
    return *this;
}

/**
     * @brief Metody str 2.
     * @author Patrycja
     */


matrix& matrix::nad_przekatna(void) {
    for (int x = 0; x < rozmiar; ++x) {
        for (int y = 0; y < rozmiar; ++y) {
            dane[static_cast<size_t>(x) * rozmiar + y] = (y > x) ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::szachownica(void) {
    for (int x = 0; x < rozmiar; ++x) {
        for (int y = 0; y < rozmiar; ++y) {
            dane[static_cast<size_t>(x) * rozmiar + y] = (x + y) % 2;
        }
    }
    return *this;
}

matrix& matrix::pod_przekatna(void) {
    for (int i = 0; i < rozmiar; ++i) {
        for (int j = 0; j < rozmiar; ++j) {
            dane[static_cast<size_t>(i) * rozmiar + j] = (i > j) ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::operator+(matrix& m) {
    if (rozmiar != m.rozmiar) {
        throw invalid_argument("Macierze musza miec takie same wymiary.");
    }

    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] += m.dane[i];
    }
    return *this;
}

matrix& matrix::operator*(matrix& m) {
    if (rozmiar != m.rozmiar) {
        throw invalid_argument("Macierze musza miec takie same wymiary.");
    }

    const size_t n = static_cast<size_t>(rozmiar);
    const size_t liczba_elementow = n * n;
    if (liczba_elementow == 0) {
        return *this;
    }

    // Zachowaj dane obu macierzy do końca obliczeń, również gdy m jest *this.
    unique_ptr<int[]> wynik(new int[liczba_elementow]());
    for (size_t x = 0; x < n; ++x) {
        for (size_t y = 0; y < n; ++y) {
            for (size_t k = 0; k < n; ++k) {
                wynik[x * n + y] += dane[x * n + k] * m.dane[k * n + y];
            }
        }
    }

    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] = wynik[i];
    }
    return *this;
}

matrix& matrix::operator+(int a) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] += a;
    }
    return *this;
}

matrix& matrix::operator*(int a) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] *= a;
    }
    return *this;
}

matrix& matrix::operator-(int a) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] -= a;
    }
    return *this;
}

matrix operator+(int a, matrix& m) {
    matrix wynik(m);
    const size_t liczba_elementow = static_cast<size_t>(wynik.rozmiar) * wynik.rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        wynik.dane[i] += a;
    }
    return wynik;
}

matrix operator*(int a, matrix& m) {
    matrix wynik(m);
    const size_t liczba_elementow = static_cast<size_t>(wynik.rozmiar) * wynik.rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        wynik.dane[i] *= a;
    }
    return wynik;
}

matrix operator-(int a, matrix& m) {
    matrix wynik(m);
    const size_t liczba_elementow = static_cast<size_t>(wynik.rozmiar) * wynik.rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        wynik.dane[i] = a - wynik.dane[i];
    }
    return wynik;
}

matrix& matrix::operator++(int) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        ++dane[i];
    }
    return *this;
}

matrix& matrix::operator--(int) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        --dane[i];
    }
    return *this;
}

matrix& matrix::operator+=(int a) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] += a;
    }
    return *this;
}

matrix& matrix::operator-=(int a) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] -= a;
    }
    return *this;
}

matrix& matrix::operator*=(int a) {
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] *= a;
    }
    return *this;
}

matrix& matrix::operator()(double a) {
    const int wartosc = static_cast<int>(a);
    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        dane[i] += wartosc;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& o, matrix& m) {
    for (int i = 0; i < m.rozmiar; ++i) {
        for (int j = 0; j < m.rozmiar; ++j) {
            if (j > 0) {
                o << ' ';
            }
            o << m.dane[static_cast<size_t>(i) * m.rozmiar + j];
        }
        o << '\n';
    }
    return o;
}

bool matrix::operator==(const matrix& m) {
    if (rozmiar != m.rozmiar) {
        return false;
    }

    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        if (dane[i] != m.dane[i]) {
            return false;
        }
    }
    return true;
}

bool matrix::operator>(const matrix& m) {
    if (rozmiar != m.rozmiar || rozmiar == 0) {
        return false;
    }

    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        if (dane[i] <= m.dane[i]) {
            return false;
        }
    }
    return true;
}

bool matrix::operator<(const matrix& m) {
    if (rozmiar != m.rozmiar || rozmiar == 0) {
        return false;
    }

    const size_t liczba_elementow = static_cast<size_t>(rozmiar) * rozmiar;
    for (size_t i = 0; i < liczba_elementow; ++i) {
        if (dane[i] >= m.dane[i]) {
            return false;
        }
    }
    return true;
}
