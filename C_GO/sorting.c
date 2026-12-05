#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
int bubble(int arr[], int n)
{
    int temp;
    bool isSwap = false;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                isSwap = true;
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        if (!isSwap)
        {
            break;
        }
    }
}

void insetionSort(int arr[], int n)
{
    int temp;
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && key <= arr[j])
        {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = key;
    }
}

void selection(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int small = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] > arr[small])
            {
                small = j;
            }
        }
        if (small != i)
        {
            int temp = arr[small];
            arr[small] = arr[i];
            arr[i] = temp;
        }
    }
}

int partition(int arr[], int n, int start, int end)
{
    int pivot = arr[end];
    int j = start - 1;
    for (int i = start; i < end; i++)
    {
        if (arr[i] < pivot)
        {
            j = j + 1;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[end];
    arr[end] = arr[j + 1];
    arr[j + 1] = temp;

    return j + 1;
}

void quick_sort(int arr[], int n, int start, int end)
{
    if (start > end)
    {
        return;
    }
    int mid = start + (end - start) / 2;
    int p = partition(arr, n, start, end);
    quick_sort(arr, n, start, p - 1);
    quick_sort(arr, n, p + 1, end);
}

void heapify(int arr[], int i, int n)
{
    int largest = i;
    int leftIndex = 2 * i + 1;
    int rightIndex = 2 * i + 2;
    if (leftIndex < n && arr[largest] < arr[leftIndex])
    {
        largest = leftIndex;
    }
    if (rightIndex < n && arr[largest] < arr[rightIndex])
    {
        largest = rightIndex;
    }
    if (largest != i)
    {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = arr[i];
        heapify(arr, largest, n);
    }
}

void heapSort(int arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, i, n);
    }
    for (int i = n - 1; i > 0; i--)
    {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, n);
    }
}



