#include "MergeSort.h" 
#include <iostream>    
#include <vector>      

// Implementacja metody sort.
// template <typename T> - musimy to powtarzaæ przed ka¿d¹ funkcj¹, bo to szablon.
// MergeSort<T>::sort - to znaczy: funkcja "sort" nale¿¹ca do klasy "MergeSort<T>".
template <typename T>
void MergeSort<T>::sort(std::vector<T>& arr) {
    if (arr.empty()) return; // Zabezpieczenie. Jak tablica jest pusta, koñczymy natychmiast.
    // Bez tego algorytm móg³by próbowaæ dostaæ siê do indeksu -1 i wywaliæ program.


// 0 - to pocz¹tek tablicy.
// static_cast<int>(arr.size()) - 1 - to ostatni indeks tablicy.
// Rzutujemy size() na int, bo size() zwraca typ unsigned (bez znaku), a my operujemy na intach.
    mergeSortRecursive(arr, 0, static_cast<int>(arr.size()) - 1);
}

template <typename T>
void MergeSort<T>::mergeSortRecursive(std::vector<T>& arr, int left, int right) {
    // Warunek stopu rekurencji.
    // Robimy to tylko wtedy, gdy pocz¹tek jest mniejszy od koñca.
    // Jeœli left == right, to mamy tablicê jednoelementow¹, która jest ju¿ posortowana -> nic nie robimy.
    if (left < right) {

        // Obliczamy œrodek.
        // Wzór: left + (right - left) / 2 zapobiega przekroczeniu zakresu inta (overflow) przy bardzo du¿ych liczbach.
        // To to samo co (left + right) / 2, ale bezpieczniejsze.
        int mid = left + (right - left) / 2;

        // Wywo³anie rekurencyjne dla LEWEJ po³ówki (od left do mid).
        mergeSortRecursive(arr, left, mid);

        // Wywo³anie rekurencyjne dla PRAWEJ po³ówki (od mid+1 do right).
        mergeSortRecursive(arr, mid + 1, right);

        // Jak obie po³ówki wróc¹ (zostan¹ posortowane), to je scal (Merge).
        merge(arr, left, mid, right);
    }
}

template <typename T>
void MergeSort<T>::merge(std::vector<T>& arr, int left, int mid, int right) {
    // Obliczamy rozmiary tymczasowych tablic.
    int n1 = mid - left + 1; // Rozmiar lewej czêœci.
    int n2 = right - mid;    // Rozmiar prawej czêœci.

    // Tworzymy tymczasowe wektory L (lewy) i R (prawy).
    std::vector<T> L(n1);
    std::vector<T> R(n2);

    // Kopiujemy dane z g³ównej tablicy 'arr' do tymczasowej L.
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i]; // left + i to przesuniêcie w oryginalnej tablicy.

    // Kopiujemy dane z g³ównej tablicy 'arr' do tymczasowej R.
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j]; // mid + 1 to start prawej czêœci.

    // Ustawiamy liczniki do scalania:
    int i = 0;    // Indeks w tablicy L
    int j = 0;    // Indeks w tablicy R
    int k = left; // Indeks w tablicy g³ównej 'arr' (tam gdzie bêdziemy wpisywaæ wynik).

    // Pêtla scalaj¹ca: Dopóki nie wyczerpiemy elementów w L ANI w R.
    while (i < n1 && j < n2) {
        // Jeœli element w lewej jest mniejszy lub równy elementowi w prawej...
        if (L[i] <= R[j]) {
            arr[k] = L[i]; // ...to weŸ ten z lewej i wpisz do g³ównej.
            i++;           // Przesuñ licznik w lewej.
        }
        else {
            arr[k] = R[j]; // ...w przeciwnym razie weŸ ten z prawej.
            j++;           // Przesuñ licznik w prawej.
        }
        k++; // Przesuñ licznik w g³ównej tablicy (gotowej na kolejn¹ liczbê).
    }

    // UWAGA: Po powy¿szej pêtli w jednej z tablic (L albo R) mog³y zostaæ jakieœ resztki.
    // Te pêtle poni¿ej "dobijaj¹" resztê.

    // Jeœli coœ zosta³o w L, przepisz to.
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Jeœli coœ zosta³o w R, przepisz to.
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// --- KLUCZOWY MOMENT ---
// Jawna instancjacja (Explicit Instantiation).
// Normalnie szablony w .cpp nie dzia³aj¹, bo kompilator nie wie, jakie typy podstawiæ.
// Tutaj mówisz mu wprost: "Skompiluj mi wersjê tej klasy dla int i dla double".
// Dziêki temu linker znajdzie te funkcje, jak bêdziesz ich szuka³ w main.cpp.
template class MergeSort<int>;
template class MergeSort<double>;