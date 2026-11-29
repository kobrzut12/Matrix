#pragma once
#include <cstddef>
#include <memory>

using namespace std;
class matrix {
private:
    int rozmiar = 0;
    size_t pojemnosc = 0;
    unique_ptr<int[]> dane;
public:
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
};