#include <iostream>
using namespace std;

class MinHeap{
    int*harr; // pointer to array of elements in heap
    int capacity; // maximum possible size of min heap
    int heapSize; //Current number of elements of min heap
    
    public:
        MinHeap(int capacity);
        //to heapify treee
        void Heapify();
        //to extract the root which is the minimum element
        int extractMin();
        //insert a new key 'k'
        void insertKey(int k);
        //percolateUp process
        void percolateUp(int index);
        //percolateDown
        void percolateDown(int index);

        int minimum(int a, int indexa, int b, int indexb);

        //prototype of a utility function to swap two integers
        void swap(int index1, int index2);

        //build a minHeap of an array
        MinHeap *initHeapfromArray(int*values, int length);

};

MinHeap::MinHeap(int cap){
    heapSize = 0;
    capacity= cap;
    harr= new int[cap];
}

//inserts a new key 'k'
void MinHeap::insertKey(int k){
    if(heapSize == capacity){
        cout<< "\nOverflow: Could not insertKey\n";
        return;
    }
    //first insert the new key at the end
    heapSize++;
    int i=heapSize;
    harr[i] = k;

    //fix the min heap property if it is violated
    percolateUp(i);
}

MinHeap *MinHeap::initHeapfromArray(int*values, int length){
    MinHeap*h = new MinHeap(length);

    //just copy the values into our array.
    for(int i = 1; i<=length; i++)
        h->harr[i] = values [i-1];
    h->heapSize = length;
    h->Heapify();
    return h;
}

int MinHeap::minimum(int a, int indexa, int b, int indexb){
    if (a<b)
        return indexa;
    else    
        return indexb;
}

void MinHeap:: percolateDown(int index){
    int min;
    
    if((2 * index + 1) <= heapSize){
        min= minimum (harr[2*index], 2*index, harr[2* index +1], 2* index +1);
        
        if(harr[index]>harr[min]){
            swap(index,min);
            percolateDown(min);
        }
    }
    else if(heapSize + 2*index){
        if (harr[index] > harr[2* index])
            swap(index, 2* index);
    }
}

int MinHeap:: extractMin(){
    int retval;
    if(heapSize > 0){
        retval = harr[1];
        harr[1]= harr[heapSize];
        heapSize--;
        percolateDown(1);
        return retval;
    }
    else   
        return -1;
}

void MinHeap::Heapify(){
    int i;
    for(i = heapSize/2; i>0; i--)
        percolateDown(i);
}

void MinHeap:: swap(int index1, int index2){
    int temp = harr[index1];
    harr[index1]= harr[index2];
    harr[index2]=temp;
}

void sort(int values[], int length){
    int i;
    MinHeap *h= new MinHeap(length);

    h= h->initHeapfromArray(values,length);

    for(i = 0; i < length; i++){
        values[i]=h->extractMin();
        cout << "array[" << i << "]:" << values[i] << endl;
    }
}

int main(){
    
}

