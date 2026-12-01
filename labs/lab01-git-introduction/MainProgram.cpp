#include "functions.hpp"
#include <stdexcept>

int sumArray(const int arr[], int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += arr[i];
    }
    return sum;
}


int findMax(const int arr[], int n) {
    int maxVal = arr[0];
    for (int i = 1; i < n; ++i) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}


void reverseArray(int arr[], int n) {
    for (int i = 0; i < n / 2; ++i) {
        int temp = arr[i];
        arr[i] = arr[n - 1 - i];
        arr[n - 1 - i] = temp;
    }
}

bool isSorted(const int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

int countGreaterThanAverage(const int arr[], int n) {
    if (n <= 0) return 0;
    
    int sum = sumArray(arr, n); // Q1 fonksiyonunu tekrar kullanıyoruz
    int count = 0;
    
    for (int i = 0; i < n; ++i) {
        // Bölme işlemi (floating point) yapmamak için: arr[i] * n > sum
        if (arr[i] * n > sum) {
            count++;
        }
    }
    return count;
}
