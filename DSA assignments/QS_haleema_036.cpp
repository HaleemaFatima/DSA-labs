#include <iostream>
using namespace std;

int setPivot(int arr[], int L, int R) {
    return (L + R) / 2;
}

void quickSort(int arr[], int L, int R) {
    if (L < R) {
        int pIndex = setPivot(arr, L, R);  //setting index
        int pValue = arr[pIndex]; //setting value

        int i = L, j = R;
        
        // partitioning
        while (i <= j) {
            while (arr[i] < pValue) {
                i++;
            }
            while (arr[j] > pValue) {
                j--;
            }
            if (i <= j) {
                int temp=arr[i];
                arr[i]=arr[j];
                arr[j]=temp;
                i++;
                j--;
            }
        }

        quickSort(arr, L, j); //for left
        quickSort(arr, i, R); //for right
    }
}

int main() {
    int array[] = {78, 92, 55, 62, 77, 97, 11, 52, 88, 29};
    int n = sizeof(array) / sizeof(array[0]);

    quickSort(array, 0, n - 1);

    //print the sorted array
    for (int i = 0; i < n; i++) {
        cout << array[i] << " ";
    }
    
    return 0;
}
