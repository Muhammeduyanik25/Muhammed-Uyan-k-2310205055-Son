#include <stdio.h>
#include <stdlib.h>

#define SIZE 100   // heap için maksimum eleman sayısı

// İki tamsayıyı yer değiştiren yardımcı fonksiyon
void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// Max-heap’e eleman ekleme (insert)
// heap: dizi
// size: şu anki eleman sayısının "bir fazlası" 
// x   : eklenecek değer
void insertToMaxHeap(int heap[], int *size, int x) {
    if (*size == SIZE) {
        printf("Heap dolu!\n");
        return;
    }

    int i = *size;      // ilk boş index
    heap[i] = x;        // elemanı ekle
    (*size)++;          // sıradaki boş indexi bir sonraki elemana taşı

    // Yukarı doğru çıkarak heap özelliğini koru (bubble-up)
    while (i > 1 && heap[i / 2] < heap[i]) {
        swap(&heap[i / 2], &heap[i]);
        i /= 2;
    }
}

// En büyük elemanı (kök) silen deleteMax
// heap: dizi
// size: şu anki "ilk boş index"
// dönüş: silinen maksimum değer
int deleteMax(int heap[], int *size) {
    if (*size == 1) {   // size==1 ise hiç eleman yoktur
        printf("Heap bos...\n");
        return 0;
    }

    int max = heap[1];                // kökteki en büyük eleman
    heap[1] = heap[*size - 1];        // son elemanı köke taşı
    (*size)--;                        // bir eleman eksildi

    int i = 1;

    // Aşağı doğru inerek heap özelliğini koru (heapify-down)
    while (1) {
        int left = 2 * i;
        int right = 2 * i + 1;
        int largest = i;

        // Sol çocuk daha büyük mü?
        if (left < *size && heap[left] > heap[largest]) {
            largest = left;
        }
        // Sağ çocuk daha da büyük mü?
        if (right < *size && heap[right] > heap[largest]) {
            largest = right;
        }

        // Eğer çocuklardan daha küçük değilse dur
        if (largest == i)
            break;

        // Değilse en büyük çocukla yer değiştir ve aşağı in
        swap(&heap[i], &heap[largest]);
        i = largest;
    }

    return max;
}

// Küçük bir test
int main(void) {
    int heap[SIZE];
    int size = 1;  // 1-indeksli: heap[1] kök, size her zaman ilk boş index

    // INSERT örnekleri
    insertToMaxHeap(heap, &size, 20);
    insertToMaxHeap(heap, &size, 15);
    insertToMaxHeap(heap, &size, 30);
    insertToMaxHeap(heap, &size, 40);
    insertToMaxHeap(heap, &size, 10);
    insertToMaxHeap(heap, &size, 80);
    insertToMaxHeap(heap, &size, 45);
    insertToMaxHeap(heap, &size, 35);
    insertToMaxHeap(heap, &size, 22);
    insertToMaxHeap(heap, &size, 90);
  

    printf("Heap'ten buyukten kucuge deleteMax ile cekelim:\n");
    while (size > 1) {           // size==1 olduğunda eleman kalmamıştır
        int m = deleteMax(heap, &size);
        printf("%d\n ", m);
    }
    printf("\n");

    return 0;
}
