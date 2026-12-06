/**
 * @file main.cpp
 * @brief Program sprawdzający metody i operatory klasy matrix.
 * @details Sprawdza wyniki dla macierzy 30 na 30 oraz obsługę próby
 * mnożenia dwóch macierzy o różnych wymiarach.
 */

#include "matrix.h"

#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
using namespace std;
namespace {

constexpr int N = 30; ///< Podstawowy wymiar macierzy testowych.

/**
 * @brief Wyznacza początkową wartość pola macierzy testowej.
 * @param wiersz Indeks wiersza.
 * @param kolumna Indeks kolumny.
 * @return Kolejny numer pola, liczony wierszami od 1.
 */
int wartoscPoczatkowa(int wiersz, int kolumna) {
    return wiersz * N + kolumna + 1;
}

/**
 * @brief Sygnalizuje niepowodzenie pojedynczego sprawdzenia.
 * @param warunek Oczekiwany warunek końcowy.
 * @param opis Komunikat błędu.
 * @throws runtime_error Gdy warunek jest fałszywy.
 */
void sprawdz(bool warunek, const char* opis) {
    if (!warunek) {
        throw runtime_error(opis);
    }
}

/**
 * @brief Porównuje wszystkie pola macierzy z oczekiwanymi wartościami.
 * @tparam Wzorzec Typ funkcji wyznaczającej wartość na podstawie dwóch indeksów.
 * @param nazwa Nazwa sprawdzanej operacji.
 * @param[in] m Macierz podlegająca sprawdzeniu.
 * @param oczekiwanaWartosc Funkcja wyznaczająca oczekiwaną wartość pola.
 * @throws runtime_error Gdy którekolwiek pole ma inną wartość od oczekiwanej.
 */
template <typename Wzorzec>
void sprawdzPola(const char* nazwa, matrix& m, Wzorzec oczekiwanaWartosc) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            const int otrzymana = m.pokaz(i, j);
            const int oczekiwana = oczekiwanaWartosc(i, j);
            if (otrzymana != oczekiwana) {
                throw runtime_error(
                    string(nazwa) + " - pole (" + to_string(i) + ", " +
                    to_string(j) + "): oczekiwano " + to_string(oczekiwana) + ", otrzymano " + to_string(otrzymana));
            }
        }
    }
    cout << "[OK] " << nazwa << '\n';
}

/**
 * @brief Sprawdza, czy wykonana operacja zgłasza oczekiwany wyjątek.
 * @tparam Wyjatek Oczekiwany typ wyjątku.
 * @tparam Operacja Typ wywoływanej funkcji.
 * @param nazwa Nazwa sprawdzanej operacji.
 * @param wykonaj Funkcja, która powinna zgłosić oczekiwany wyjątek.
 * @throws runtime_error Gdy operacja kończy się bez wyjątku.
 */
template <typename Wyjatek, typename Operacja>
void sprawdzWyjatek(const char* nazwa, Operacja wykonaj) {
    try {
        wykonaj();
    } catch (const Wyjatek&) {
        cout << "[OK] " << nazwa << '\n';
        return;
    }
    throw runtime_error(string(nazwa) + " - brak oczekiwanego wyjatku");
}

/**
 * @brief Sprawdza konstruktory, alokację i dostęp do pojedynczego pola.
 * @param[in] dane Tablica początkowych wartości dla macierzy testowej.
 */
void sprawdzKonstruktory(int* dane) {
    matrix pusta;
    pusta.alokuj(N);
    pusta.wstaw(0, 0, 42);
    sprawdz(pusta.pokaz(0, 0) == 42, "wstaw / pokaz");
    pusta.alokuj(N - 1);
    sprawdz(pusta.pokaz(0, 0) == 42, "alokuj - ponowne wykorzystanie bufora");
    pusta.alokuj(N + 1);
    sprawdz(pusta.pokaz(N, N) == 0, "alokuj - powiekszenie bufora");
    cout << "[OK] Konstruktor domyslny, alokuj, wstaw i pokaz\n";

    matrix zerowa(N);
    sprawdzPola("matrix(int)", zerowa, [](int, int) { return 0; });

    matrix zTablicy(N, dane);
    sprawdzPola("matrix(int, int*)", zTablicy, wartoscPoczatkowa);
    matrix kopia(zTablicy);
    zTablicy.wstaw(0, 0, -1);
    sprawdzPola("Konstruktor kopiujacy - niezalezna kopia", kopia, wartoscPoczatkowa);
    sprawdzWyjatek<out_of_range>("wstaw - indeks poza macierza", [&] {
        kopia.wstaw(0, N, 5);
    });

}

/**
 * @brief Liczy pola zawierające cyfry i sprawdza poprawność ich zakresu.
 * @param[in] m Macierz testowa, w której wartość -1 oznacza pole niewypełnione.
 * @return Liczba pól zawierających wartości od 0 do 9.
 * @throws runtime_error Gdy wartość jest różna od -1 i spoza zakresu 0–9.
 */
int policzCyfry(matrix& m) {
    int liczbaCyfr = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            const int wartosc = m.pokaz(i, j);
            if (wartosc != -1) {
                sprawdz(wartosc >= 0 && wartosc <= 9, "losuj - cyfra poza zakresem 0-9");
                ++liczbaCyfr;
            }
        }
    }
    return liczbaCyfr;
}

/**
 * @brief Sprawdza transpozycję i oba przeciążenia metody losuj().
 * @param[in] dane Tablica początkowych wartości do sprawdzenia transpozycji.
 */
void sprawdzTranspozycjeILosowanie(int* dane) {
    matrix transponowana(N, dane);
    transponowana.odwroc();
    sprawdzPola("odwroc()", transponowana, [](int i, int j) {
        return wartoscPoczatkowa(j, i);
    });

    matrix czesciowa(N);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            czesciowa.wstaw(i, j, -1);
        }
    }
    matrix pelna(czesciowa);
    pelna.losuj();
    sprawdz(policzCyfry(pelna) == N * N, "losuj() - liczba wypelnionych pol");
    cout << "[OK] losuj() - 900 cyfr z zakresu 0-9\n";

    czesciowa.losuj(0);
    sprawdz(policzCyfry(czesciowa) == 0, "losuj(0) - zawartosc macierzy");
    constexpr int liczbaLosowanych = 40;
    czesciowa.losuj(liczbaLosowanych);
    sprawdz(policzCyfry(czesciowa) == liczbaLosowanych, "losuj(40) - liczba wypelnionych pol");
    cout << "[OK] losuj(40) - 40 wypelnionych pol\n";
}

/**
 * @brief Sprawdza zapis wierszy, kolumn, przekątnych i wzorców.
 * @param[in] dane Tablica początkowych wartości dla macierzy testowej.
 */
void sprawdzWierszeIPrzekatne(int* dane) {
    int wartosci[N];
    iota(wartosci, wartosci + N, 1000);
    matrix m(N, dane);

    m.kolumna(2, wartosci);
    sprawdzPola("kolumna(2, t)", m, [&](int i, int j) {
        return j == 2 ? wartosci[i] : wartoscPoczatkowa(i, j);
    });

    m.wiersz(3, wartosci);
    sprawdzPola("wiersz(3, t)", m, [&](int i, int j) {
        if (i == 3) {
            return wartosci[j];
        }
        return j == 2 ? wartosci[i] : wartoscPoczatkowa(i, j);
    });

    m.diagonalna(wartosci);
    sprawdzPola("diagonalna(t)", m, [&](int i, int j) {
        return i == j ? wartosci[i] : 0;
    });

    m.diagonalna_k(1, wartosci);
    sprawdzPola("diagonalna_k(1, t)", m, [&](int i, int j) {
        return j == i + 1 ? wartosci[i] : 0;
    });

    m.diagonalna_k(-1, wartosci);
    sprawdzPola("diagonalna_k(-1, t)", m, [&](int i, int j) {
        return i == j + 1 ? wartosci[j] : 0;
    });

    m.diagonalna_k(0, wartosci);
    sprawdzPola("diagonalna_k(0, t)", m, [&](int i, int j) {
        return i == j ? wartosci[i] : 0;
    });

    m.przekatna();
    sprawdzPola("przekatna()", m, [](int i, int j) { return i == j ? 1 : 0; });
    m.pod_przekatna();
    sprawdzPola("pod_przekatna()", m, [](int i, int j) { return i > j ? 1 : 0; });
    m.nad_przekatna();
    sprawdzPola("nad_przekatna()", m, [](int i, int j) { return i < j ? 1 : 0; });
    m.szachownica();
    sprawdzPola("szachownica()", m, [](int i, int j) { return (i + j) % 2; });
}

/**
 * @brief Sprawdza dodawanie, mnożenie i odrzucanie niezgodnych wymiarów.
 * @param[in] dane Tablica początkowych wartości dla operandów.
 */
void sprawdzDzialaniaNaMacierzach(int* dane) {
    matrix lewa(N, dane);
    matrix prawa(N, dane);
    lewa + prawa;
    sprawdzPola("A + B", lewa, [](int i, int j) { return 2 * wartoscPoczatkowa(i, j); });


    matrix przesuniecie(N);
    for (int i = 0; i < N; ++i) {
        przesuniecie.wstaw(i, (i + 1) % N, 1);
    }
    prawa * przesuniecie;
    sprawdzPola("A * B", prawa, [](int i, int j) {
        return wartoscPoczatkowa(i, (j + N - 1) % N);
    });

    matrix mniejsza(N - 1);
    sprawdzWyjatek<invalid_argument>("A * B - rozne rozmiary (30 i 29)", [&] {
        prawa * mniejsza;
    });
}

/**
 * @brief Sprawdza działania z liczbą, operatory złożone, A++, A-- i A(double).
 * @param[in] dane Tablica początkowych wartości dla macierzy testowej.
 */
void sprawdzDzialaniaZeSkalarem(int* dane) {
    matrix m(N, dane);
    matrix&& suma = 5 + m;
    matrix&& iloczyn = 3 * m;
    matrix&& roznica = 5 - m;
    sprawdzPola("5 + A", suma, [](int i, int j) { return 5 + wartoscPoczatkowa(i, j); });
    sprawdzPola("3 * A", iloczyn, [](int i, int j) { return 3 * wartoscPoczatkowa(i, j); });
    sprawdzPola("5 - A", roznica, [](int i, int j) { return 5 - wartoscPoczatkowa(i, j); });
    sprawdzPola("Macierz A po dzialaniach z liczba po lewej", m, wartoscPoczatkowa);

    m + 5;
    sprawdzPola("A + 5", m, [](int i, int j) { return wartoscPoczatkowa(i, j) + 5; });
    m - 5;
    sprawdzPola("A - 5", m, wartoscPoczatkowa);
    m * 2;
    sprawdzPola("A * 2", m, [](int i, int j) { return 2 * wartoscPoczatkowa(i, j); });

    matrix zlozona(N, dane);
    zlozona++;
    sprawdzPola("A++", zlozona, [](int i, int j) { return wartoscPoczatkowa(i, j) + 1; });
    zlozona--;
    sprawdzPola("A--", zlozona, wartoscPoczatkowa);
    zlozona += 3;
    sprawdzPola("A += 3", zlozona, [](int i, int j) { return wartoscPoczatkowa(i, j) + 3; });
    zlozona -= 3;
    sprawdzPola("A -= 3", zlozona, wartoscPoczatkowa);
    zlozona *= 2;
    sprawdzPola("A *= 2", zlozona, [](int i, int j) { return 2 * wartoscPoczatkowa(i, j); });
    zlozona(2.75);
    sprawdzPola("A(2.75)", zlozona, [](int i, int j) {
        return 2 * wartoscPoczatkowa(i, j) + 2;
    });
    zlozona(-2.75);
    sprawdzPola("A(-2.75)", zlozona, [](int i, int j) { return 2 * wartoscPoczatkowa(i, j); });
}

/**
 * @brief Sprawdza porównania macierzy równych i macierzy o różnych wartościach.
 * @param[in] dane Tablica początkowych wartości dla macierzy testowej.
 */
void sprawdzPorownania(int* dane) {
    matrix a(N, dane);
    matrix b(a);
    sprawdz(a == b, "A == B - identyczne elementy");
    sprawdz(!(a < b) && !(a > b), "A < B i A > B dla rownych macierzy");
    b += 1;
    sprawdz(!(a == b) && a < b && b > a, "A == B, A < B i A > B po zwiekszeniu B");


    b.wstaw(0, 0, 0);
    sprawdz(!(a == b) && !(a < b) && !(a > b), "Porownanie macierzy o mieszanych wartosciach");
    cout << "[OK] A == B, A < B, A > B\n";
}

/// @brief Sprawdza wynik A * A dla macierzy 2 na 2 i jego zapis do strumienia.
void sprawdzWypisywanie() {
    int dane[] = {1, 2, 3, 4};
    matrix a(2, dane);
    a * a;

    ostringstream tekst;
    tekst << a;
    sprawdz(tekst.str() == "7 10\n15 22\n", "A * A lub operator <<");
    cout << "[OK] A * A i operator <<\n";
    cout << "\nPrzyklad wyniku A * A dla macierzy 2x2\n" << a;
}

}

/**
 * @brief Uruchamia wszystkie sprawdzenia i wypisuje ich wyniki.
 * @retval 0 Wszystkie sprawdzenia zakończyły się poprawnie.
 * @retval 1 Wykryto błędny wynik lub nieoczekiwany wyjątek.
 */
int main() {
    cout << "Sprawdzenie klasy matrix dla macierzy 30x30\n\n";
    int dane[N * N];
    iota(dane, dane + N * N, 1);

    try {
        sprawdzKonstruktory(dane);
        sprawdzTranspozycjeILosowanie(dane);
        sprawdzWierszeIPrzekatne(dane);
        sprawdzDzialaniaNaMacierzach(dane);
        sprawdzDzialaniaZeSkalarem(dane);
        sprawdzPorownania(dane);
        sprawdzWypisywanie();
    } catch (const exception& blad) {
        cerr << "[BLAD] " << blad.what() << '\n';
        return 1;
    }

    cout << "\nWszystkie sprawdzenia zakonczone poprawnie.\n";
    return 0;
}