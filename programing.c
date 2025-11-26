#include <stdio.h>

// Function to calculate sum
int calculateSum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += arr[i];
    return sum;
}

// Function to calculate average
float calculateAverage(int sum, int size) {
    return (float)sum / size;
}

int main() {
    int numbers[10];
    printf("Enter 10 integers:\n");
    for (int i = 0; i < 10; i++) {
        printf("Number %d: ", i + 1);
        scanf("%d", &numbers[i]);
    }

    int sum = calculateSum(numbers, 10);
    float average = calculateAverage(sum, 10);

    printf("Sum = %d\n", sum);
    printf("Average = %.2f\n", average);

    return 0;
}
