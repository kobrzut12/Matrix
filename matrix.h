/**
 * @file matrix.h
 * @brief Deklaracja klasy obsługującej kwadratowe macierze liczb całkowitych.
 */

#pragma once
#include <cstddef>
#include <memory>
#include <ostream>

using namespace std;

/**
 * @brief Macierz kwadratowa z elementami zapisanymi w dynamicznej tablicy.
 * @details Tablica przechowuje kolejne wiersze. Indeksy zaczynają się od zera.
 * Każdy obiekt jest właścicielem własnego bufora.
 * @author Kamil
 * @author Patrycja
 */
class matrix {
private:
    int rozmiar = 0;          ///< Bieżąca liczba wierszy i kolumn.
    size_t pojemnosc = 0;     ///< Liczba pól mieszczących się w buforze.
    unique_ptr<int[]> dane;  ///< Bufor należący do macierzy.
public:
    /** @name Metody Kamila */
    /// @{

    /**
     * @brief Tworzy pustą macierz bez alokowania tablicy.
     */
    matrix(void);

    /**
     * @brief Tworzy macierz wypełnioną zerami.
     * @param n Liczba wierszy i kolumn.
     * @throws std::invalid_argument Gdy n jest niedodatnie.
     * @throws std::length_error Gdy rozmiar bufora nie mieści się w size_t.
     */
    matrix(int n);

    /**
     * @brief Tworzy macierz z elementów przekazanej tablicy.
     * @param n Liczba wierszy i kolumn.
     * @param[in] t Tablica z co najmniej n razy n elementami ułożonymi wierszami.
     * @throws std::invalid_argument Gdy n jest niedodatnie lub t to nullptr.
     * @throws std::length_error Gdy rozmiar bufora nie mieści się w size_t.
     */
    matrix(int n,int* t);

    /**
     * @brief Kopiuje wymiar i elementy macierzy do osobnego bufora.
     * @param[in] m Macierz źródłowa.
     */
    matrix(matrix& m);

    /**
     * @brief Zwalnia pamięć należącą do macierzy.
     */
    ~matrix(void);

    /**
     * @brief Ustawia wymiar macierzy i w razie potrzeby przydziela bufor.
     * @details Gdy pojemność wystarcza, metoda zachowuje obecny bufor.
     * Zbyt mały bufor zastępuje nową tablicą wypełnioną zerami.
     * @param n Nowa liczba wierszy i kolumn.
     * @return Referencja do bieżącej macierzy.
     * @throws std::invalid_argument Gdy n jest niedodatnie.
     * @throws std::length_error Gdy rozmiar bufora nie mieści się w size_t.
     */
    matrix& alokuj(int n);

    /**
     * @brief Wpisuje wartość do wybranego pola.
     * @param x Indeks wiersza.
     * @param y Indeks kolumny.
     * @param wartosc Wartość do zapisania.
     * @return Referencja do bieżącej macierzy.
     * @throws std::out_of_range Gdy dowolny indeks jest poza macierzą.
     */
    matrix& wstaw(int x, int y, int wartosc);

    /**
     * @brief Odczytuje wartość wybranego pola.
     * @param x Indeks wiersza.
     * @param y Indeks kolumny.
     * @return Wartość elementu w wierszu x i kolumnie y.
     * @throws std::out_of_range Gdy dowolny indeks jest poza macierzą.
     */
    int pokaz(int x, int y);

    /**
     * @brief Transponuje macierz w miejscu.
     * @return Referencja do przekształconej macierzy.
     */
    matrix& odwroc(void);

    /**
     * @brief Wypełnia wszystkie pola losowymi cyframi od 0 do 9.
     * @return Referencja do bieżącej macierzy.
     */
    matrix& losuj(void);

    /**
     * @brief Wypełnia x różnych losowo wybranych pól cyframi od 0 do 9.
     * @details Pozostałe pola zachowują swoje wartości.
     * @param x Liczba pól do wypełnienia. Wartość 0 zachowuje całą zawartość.
     * @return Referencja do bieżącej macierzy.
     * @throws std::invalid_argument Gdy x jest ujemne lub większe od liczby pól.
     */
    matrix& losuj(int x);

    /**
     * @brief Przepisuje wartości na główną przekątną i zeruje pozostałe pola.
     * @param[in] t Tablica zawierająca co najmniej tyle elementów, ile macierz
     * ma wierszy.
     * @return Referencja do bieżącej macierzy.
     * @throws std::invalid_argument Gdy t to nullptr.
     */
    matrix& diagonalna(int* t);

    /**
     * @brief Przepisuje wartości na wybraną przekątną i zeruje pozostałe pola.
     * @param k Przesunięcie przekątnej. Dodatnie k przesuwa ją w górę, ujemne
     * w dół, a 0 wskazuje główną przekątną.
     * @param[in] t Tablica zawierająca co najmniej tyle elementów, ile ma
     * wybrana przekątna.
     * @return Referencja do bieżącej macierzy.
     * @throws std::invalid_argument Gdy t to nullptr.
     * @throws std::out_of_range Gdy niezerowe k wskazuje przekątną poza macierzą.
     */
    matrix& diagonalna_k(int k, int* t);

    /**
     * @brief Przepisuje dane do wybranej kolumny od pierwszego wiersza.
     * @param x Indeks kolumny.
     * @param[in] t Tablica zawierająca co najmniej tyle elementów, ile macierz
     * ma wierszy.
     * @return Referencja do bieżącej macierzy.
     * @throws std::out_of_range Gdy x jest poza macierzą.
     * @throws std::invalid_argument Gdy t to nullptr.
     */
    matrix& kolumna(int x, int* t);

    /**
     * @brief Przepisuje dane do wybranego wiersza od pierwszej kolumny.
     * @param y Indeks wiersza.
     * @param[in] t Tablica zawierająca co najmniej tyle elementów, ile macierz
     * ma kolumn.
     * @return Referencja do bieżącej macierzy.
     * @throws std::out_of_range Gdy y jest poza macierzą.
     * @throws std::invalid_argument Gdy t to nullptr.
     */
    matrix& wiersz(int y, int* t);

    /**
     * @brief Wpisuje jedynki na głównej przekątnej i zero w każdym innym polu.
     * @return Referencja do bieżącej macierzy.
     */
    matrix& przekatna(void);

    /**
     * @brief Wpisuje jedynki pod główną przekątną i zera w pozostałe pola.
     * @return Referencja do bieżącej macierzy.
     */
    matrix& pod_przekatna(void);

    /// @}

    /** @name Metody Patrycji */
    /// @{

    /**
     * @brief Wpisuje jedynki nad główną przekątną i zera w pozostałe pola.
     * @return Referencja do bieżącej macierzy.
     */
    matrix& nad_przekatna(void);

    /**
     * @brief Wypełnia macierz naprzemiennie zerami i jedynkami.
     * @details Jedynki trafiają do pól, w których suma indeksów jest
     * nieparzysta. W niepustej macierzy pole (0, 0) ma wartość 0.
     * @return Referencja do bieżącej macierzy.
     */
    matrix& szachownica(void);

    /**
     * @brief Dodaje odpowiadające sobie elementy dwóch macierzy.
     * @param[in] m Prawy operand.
     * @return Referencja do lewej macierzy zawierającej sumę.
     * @throws std::invalid_argument Gdy macierze mają różne wymiary.
     */
    matrix& operator+(matrix& m);

    /**
     * @brief Mnoży bieżącą macierz przez macierz m.
     * @details Tymczasowy bufor wyniku pozwala obliczyć również iloczyn A * A.
     * @param[in] m Prawy operand.
     * @return Referencja do lewej macierzy zawierającej iloczyn.
     * @throws std::invalid_argument Gdy macierze mają różne wymiary.
     */
    matrix& operator*(matrix& m);

    /**
     * @brief Dodaje liczbę do wszystkich elementów bieżącej macierzy.
     * @param a Dodawana liczba.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator+(int a);

    /**
     * @brief Mnoży wszystkie elementy bieżącej macierzy przez liczbę.
     * @param a Mnożnik.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator*(int a);

    /**
     * @brief Odejmuje liczbę od wszystkich elementów bieżącej macierzy.
     * @param a Odejmowana liczba.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator-(int a);

    /**
     * @brief Dodaje liczbę po lewej stronie do każdego elementu kopii macierzy.
     * @param a Dodawana liczba.
     * @param[in] m Macierz źródłowa.
     * @return Nowa macierz zawierająca wynik.
     */
    friend matrix operator+(int a, matrix& m);

    /**
     * @brief Mnoży liczbę po lewej stronie przez każdy element kopii macierzy.
     * @param a Mnożnik.
     * @param[in] m Macierz źródłowa.
     * @return Nowa macierz zawierająca wynik.
     */
    friend matrix operator*(int a, matrix& m);

    /**
     * @brief Odejmuje każdy element macierzy od liczby po lewej stronie.
     * @param a Liczba, od której odejmowane są elementy macierzy.
     * @param[in] m Macierz źródłowa.
     * @return Nowa macierz zawierająca różnice.
     */
    friend matrix operator-(int a, matrix& m);

    /**
     * @brief Zwiększa każdy element o jeden dla zapisu A++.
     * @return Referencja do macierzy po zwiększeniu wartości.
     */
    matrix& operator++(int);

    /**
     * @brief Zmniejsza każdy element o jeden dla zapisu A--.
     * @return Referencja do macierzy po zmniejszeniu wartości.
     */
    matrix& operator--(int);

    /**
     * @brief Dodaje a do wszystkich elementów bieżącej macierzy.
     * @param a Dodawana liczba.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator+=(int a);

    /**
     * @brief Odejmuje a od wszystkich elementów bieżącej macierzy.
     * @param a Odejmowana liczba.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator-=(int a);

    /**
     * @brief Mnoży wszystkie elementy bieżącej macierzy przez a.
     * @param a Mnożnik.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator*=(int a);

    /**
     * @brief Dodaje część całkowitą liczby a do każdego elementu macierzy.
     * @param a Liczba, której część ułamkowa jest odrzucana.
     * @pre Część całkowita a mieści się w typie int.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator()(double a);

    /**
     * @brief Wypisuje macierz po jednym wierszu w każdej linii.
     * @param[in,out] o Strumień wyjściowy.
     * @param[in] m Wypisywana macierz.
     * @return Referencja do strumienia wyjściowego.
     */
    friend std::ostream& operator<<(std::ostream& o, matrix& m);

    /**
     * @brief Sprawdza zgodność wymiarów i wszystkich odpowiadających sobie pól.
     * @param[in] m Macierz porównywana z bieżącą.
     * @return true, gdy macierze mają ten sam wymiar i jednakowe wartości.
     */
    bool operator==(const matrix& m);

    /**
     * @brief Porównuje odpowiadające sobie elementy dwóch macierzy.
     * @param[in] m Macierz porównywana z bieżącą.
     * @return true, gdy macierze są niepuste, mają ten sam wymiar i każdy
     * element bieżącej macierzy jest większy od odpowiadającego mu elementu m.
     */
    bool operator>(const matrix& m);

    /**
     * @brief Porównuje odpowiadające sobie elementy dwóch macierzy.
     * @param[in] m Macierz porównywana z bieżącą.
     * @return true, gdy macierze są niepuste, mają ten sam wymiar i każdy
     * element bieżącej macierzy jest mniejszy od odpowiadającego mu elementu m.
     */
    bool operator<(const matrix& m);

    /// @}
};