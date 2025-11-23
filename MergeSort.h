#ifndef MERGESORT_H   
#define MERGESORT_H   

#include <vector>

template <typename T> //Ta klasa to szablon. 

class MergeSort {     
public:              

    // Deklaracja metody sort.
    // std::vector<T>& arr - przyjmuje wektor przez REFERENCJÊ (&).
    // Dlaczego referencja? ¯eby sortowaæ orygina³, a nie kopiê tablicy!
    void sort(std::vector<T>& arr);

private:              

    // Deklaracja metody rekurencyjnej (dziel¹cej).
    // Przyjmuje wektor, indeks lewy (pocz¹tek) i prawy (koniec).
    void mergeSortRecursive(std::vector<T>& arr, int left, int right);

    // Deklaracja metody scalaj¹cej (³¹cz¹cej).
    // Bierze wektor i trzy punkty: pocz¹tek(left), œrodek(mid), koniec(right).
    void merge(std::vector<T>& arr, int left, int mid, int right);
};

#endif 