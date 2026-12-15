#include <stdio.h>
#include <limits.h>

void itoa(int n, char arr[], int count){ 

    arr[count - 1] = '\0';

    if (n == 0){
        arr[0] = '0';
        return;
    } 

    
    if (n < 0){
        arr[0] = '-';
    }

    for (int i = count - 2; n != 0; i--){
        arr[i] = '0' - (n % 10);
        n = n/10;
    }

    

}

int main(){
    int count = 1;
    int n = INT_MIN;
    for (int i = n; i != 0; i /= 10){
        count++;
    }

    if (n <= 0){
        count++;
    }

    char arr[count];

    itoa(n, arr, count);

    printf("%s\n", arr);
    
}