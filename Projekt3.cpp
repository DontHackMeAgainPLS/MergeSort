#include <iostream>
#include <vector>
#include "MergeSort.h" 

// Funkcja pomocnicza do wypisywania wektora na ekran.
// Też jest szablonem, żeby działała i dla int, i dla double.
template <typename T>
void printVector(const std::vector<T>& arr) {
    for (const T& val : arr) {
        std::cout << val << " "; 
    }
    std::cout << std::endl; 
}

int main() {
    // --- Testowanie intów ---
    std::vector<int> intTab = { 12, 11, 13, 5, 6, 7 }; // Tworzymy wektor z danymi.
    MergeSort<int> sorterInt; // Tworzymy obiekt sortujący INT-y.
    // Tu kompilator szuka "MergeSort<int>" i znajduje go dzięki tej linii na końcu pliku .cpp.

    std::cout << "Int przed: ";
    printVector(intTab);

    sorterInt.sort(intTab); // Wywołujemy sortowanie. Tablica intTab zostaje zmieniona w środku (referencja!).

    std::cout << "Int po:    ";
    printVector(intTab);

    std::cout << "-----------------" << std::endl;

    // --- Testowanie double ---
    std::vector<double> doubleTab = { 4.5, 2.1, 5.9, 0.01, 3.14, -1.5 };
    MergeSort<double> sorterDouble; // Tworzymy obiekt sortujący DOUBLE.

    std::cout << "Double przed: ";
    printVector(doubleTab);

    sorterDouble.sort(doubleTab); // Sortujemy.

    std::cout << "Double po:    ";
    printVector(doubleTab);

    return 0;
}