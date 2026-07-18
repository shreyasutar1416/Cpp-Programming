//Merge sort --> O(n logn)

#include<iostream>
#include<vector>
using namespace std;

void merge(int arr[], int si, int mid, int ei){
    vector<int> temp;
    int i = si;
    int j = mid+1;

    while(i <= mid && j <= ei){
        if(arr[i] <= arr[j]){
            temp.push_back(arr[i++]);
        }else{
            temp.push_back(arr[j++]);
        }
    }
    while(i <= mid){
        temp.push_back(arr[i++]);
    }
    while(j <= ei){
        temp.push_back(arr[j++]);
    }
    //vector--> org arr
    int x = 0;
    for(int idx = si; idx <= ei; idx++){
        arr[idx] = temp[x++];
    }
}

void mergeSort(int arr[], int si, int ei){
    if(si >= ei){
        return;
    }
    int mid = si+(ei-si)/2;

    mergeSort(arr, si, mid);
    mergeSort(arr, mid+1, ei);
    merge(arr, si, mid, ei);
}

int main(){
    int arr[6] = {6,3,7,5,2,4};
    int n = 6;
    mergeSort(arr, 0, n-1);

    cout << "Sorted Array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    return 0;
}

//Quick sort --> O(n + log n)

#include<iostream>
#include<vector>
using namespace std;

void printArr(int arr[], int n){
    for(int i = 0; i < n; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

int partition(int arr[], int si, int ei){
    int i = si - 1;
    int pivot = arr[ei];
    for(int j = si; j < ei; j++){
        if(arr[j] <= pivot){
            i++;
            swap(arr[i], arr[j]);
        }
    }
    i++;
    swap(arr[i], arr[ei]);
    //pivotIdx = i
    return i;
}

void quickSort(int arr[], int si, int ei){
    if(si >= ei){
        return;
    }
    int pivotIdx = partition(arr, si, ei);
    quickSort(arr, si, pivotIdx-1);  //left half
    quickSort(arr, pivotIdx+1, ei);  //right half
}

int main(){
    int arr[6] = {6,3,7,5,2,4};
    int n = 6;
    quickSort(arr, 0, n-1);
    printArr(arr, n);
    return 0;
}

//Search in rotated sorted array: --> O(log n)

#include<iostream>
#include<vector>
using namespace std;

int search(int arr[], int si, int ei, int tar){
    if(si > ei){
        return -1;
    }

    int mid = si + (ei - si)/2;

    if(arr[mid] == tar){
        return mid;
    }

    if(arr[si] <= arr[mid]){  //L1
        if(arr[si] <= tar && tar < arr[mid]){
            return search(arr, si, mid-1, tar);  //left half
        }else{
            return search(arr, mid+1, ei, tar);  //right half
        }
    }else{ //L2
        if(arr[mid] <= tar && tar <= arr[ei]){
            //right half
            return search(arr, mid+1, ei, tar);
        }else{
            //left half
            return search(arr, si, mid-1, tar);
        }
    }
}
int main(){
    int arr[7] = {4,5,6,7,0,1,2};
    int n = 7;
    cout<<"idx: "<<search(arr, 0, n-1, 0)<<endl;
    return 0;
}
