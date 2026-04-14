#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define N 10

struct Student {
    long sap;
    char name[50];
    int marks;
};

void swap(struct Student* a, struct Student* b) {
    struct Student temp = *a;
    *a = *b;
    *b = temp;
}

void printStudents(struct Student s[], int n) {

    printf("\n%-12s %-12s %-5s\n", "SAP ID", "Name", "Marks");
    printf("-----------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-12ld %-12s %-5d\n", s[i].sap, s[i].name, s[i].marks);
    }
}

void bubbleSort(struct Student s[], int n) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (s[j].marks > s[j + 1].marks) {
                swap(&s[j], &s[j + 1]);
            }
        }
    }
}

void insertionSort(struct Student s[], int n) {

    for (int i = 1; i < n; i++) {

        struct Student key = s[i];
        int j = i - 1;

        while (j >= 0 && s[j].marks > key.marks) {

            s[j + 1] = s[j];
            j--;
        }

        s[j + 1] = key;
    }
}

void selectionSort(struct Student s[], int n) {

    for (int i = 0; i < n - 1; i++) {

        int min = i;

        for (int j = i + 1; j < n; j++) {

            if (s[j].marks < s[min].marks) {
                min = j;
            }
        }

        swap(&s[i], &s[min]);
    }
}

int partition(struct Student s[], int low, int high) {

    int pivot = s[high].marks;
    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (s[j].marks < pivot) {
            i++;
            swap(&s[i], &s[j]);
        }
    }

    swap(&s[i + 1], &s[high]);

    return i + 1;
}

void quickSort(struct Student s[], int low, int high) {

    if (low < high) {

        int pi = partition(s, low, high);

        quickSort(s, low, pi - 1);
        quickSort(s, pi + 1, high);
    }
}

int linearSearch(struct Student s[], int n, long key) {

    for (int i = 0; i < n; i++) {

        if (s[i].sap == key)
            return i;
    }

    return -1;
}

void sortBySAP(struct Student s[], int n) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (s[j].sap > s[j + 1].sap) {
                swap(&s[j], &s[j + 1]);
            }
        }
    }
}

int binarySearch(struct Student s[], int n, long key) {

    int low = 0, high = n - 1;

    while (low <= high) {

        int mid = (low + high) / 2;

        if (s[mid].sap == key)
            return mid;

        else if (s[mid].sap < key)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}

void topThree(struct Student s[], int n) {

    printf("\n---- TOP 3 STUDENTS ----\n");

    for (int i = n - 1; i >= n - 3; i--) {
        printf("%-12ld %-12s %-5d\n", s[i].sap, s[i].name, s[i].marks);
    }
}

void failingStudents(struct Student s[], int n) {

    printf("\n---- FAILING STUDENTS (Marks < 40) ----\n");

    for (int i = 0; i < n; i++) {

        if (s[i].marks < 40) {
            printf("%-12ld %-12s %-5d\n", s[i].sap, s[i].name, s[i].marks);
        }
    }
}

int main() {

    struct Student students[N] = {
        {590017055,"Manya",92},
        {590017685,"Harshini",100},
        {590015863,"Aryan",98},
        {590044523,"Erika",90},
        {590017005,"Adi",91},
        {590012365,"Kashika",85},
        {590036541,"Vidisha",95},
        {590058574,"Anshika",90},
        {590016588,"Juhi",97},
        {590015623,"Aman",95}
    };

    struct Student temp[N];

    printf("\n---- ORIGINAL DATA ----\n");
    printStudents(students, N);

    memcpy(temp, students, sizeof(students));
    bubbleSort(temp, N);
    printf("\n---- BUBBLE SORT ----\n");
    printStudents(temp, N);

    memcpy(temp, students, sizeof(students));
    insertionSort(temp, N);
    printf("\n---- INSERTION SORT ----\n");
    printStudents(temp, N);

    memcpy(temp, students, sizeof(students));
    selectionSort(temp, N);
    printf("\n---- SELECTION SORT ----\n");
    printStudents(temp, N);

    memcpy(temp, students, sizeof(students));
    quickSort(temp, 0, N - 1);
    printf("\n---- QUICK SORT ----\n");
    printStudents(temp, N);

    printf("\n---- LINEAR SEARCH ----\n");
    int index = linearSearch(students, N, 590017055);

    if (index != -1)
        printf("SAP ID FOUND: %s\n", students[index].name);
    else
        printf("SAP ID NOT FOUND\n");

    sortBySAP(students, N);

    printf("\n---- BINARY SEARCH ----\n");
    index = binarySearch(students, N, 590099999);

    if (index != -1)
        printf("SAP ID FOUND\n");
    else
        printf("SAP ID NOT FOUND\n");

    quickSort(students, 0, N - 1);

    topThree(students, N);

    failingStudents(students, N);

    return 0;
}