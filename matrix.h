#pragma once
#include <cstddef>
#include <memory>
#include <ostream>

using namespace std;
class matrix {
private:
    int rozmiar = 0;
    size_t pojemnosc = 0;
    unique_ptr<int[]> dane;
public:
    /**
 * @brief Metody str 1.
 * @author Kamil
 */
    matrix(void);
    matrix(int n);
    matrix(int n,int* t);
    matrix(matrix& m);
    ~matrix(void);
    matrix& alokuj(int n);
    matrix& wstaw(int x, int y, int wartosc);
    int pokaz(int x, int y);
    matrix& odwroc(void);
    matrix& losuj(void);
    matrix& losuj(int x);
    matrix& diagonalna(int* t);
    matrix& diagonalna_k(int k, int* t);
    matrix& kolumna(int x, int* t);
    matrix& wiersz(int y, int* t);
    matrix& przekatna(void);
    matrix& pod_przekatna(void);

    /**
     * @brief Metody str 2.
     * @author Patrycja
     */
    matrix& nad_przekatna(void);
    matrix& szachownica(void);

    matrix& operator+(matrix& m);
    matrix& operator*(matrix& m);

    matrix& operator+(int a);
    matrix& operator*(int a);
    matrix& operator-(int a);

    friend matrix operator+(int a, matrix& m);
    friend matrix operator*(int a, matrix& m);
    friend matrix operator-(int a, matrix& m);

    matrix& operator++(int);
    matrix& operator--(int);

    matrix& operator+=(int a);
    matrix& operator-=(int a);
    matrix& operator*=(int a);

    matrix& operator()(double a);

    friend std::ostream& operator<<(std::ostream& o, matrix& m);

    bool operator==(const matrix& m);
    bool operator>(const matrix& m);
    bool operator<(const matrix& m);
};