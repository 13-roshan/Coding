#include <stdio.h>
int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[100];
    printf("Enter %d elements: ", n);
    int total_sum = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        total_sum += arr[i]; 
    }

    int left_sum = 0;
    int equilibrium_index = -1;

    for (int i = 0; i < n; i++) {
        
        int right_sum = total_sum - left_sum - arr[i];

        if (left_sum == right_sum) {
            equilibrium_index = i;
            break;
        }

        left_sum += arr[i]; 
    }

    printf("Equilibrium Index = %d\n", equilibrium_index);

    return 0;
}