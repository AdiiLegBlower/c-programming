#include <stdio.h>

int itoa_rec(char s[], int n, int i){
    if (n < 0){
        s[i++] = '-';
        n = -n;
    }

    if (n/10)
        i = itoa_rec(s, n / 10, i);
        s[i++] = n % 10 + '0';
    return i;
}

void printd(char s[],int n){
   int end = itoa_rec(s, n, 0);
    s[end] = '\0';
}

int main(){
    char s[100] = {};
    printd(s, 9834);
    printf("%s\n", s);
}