#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int counter(int n){
    int digits = 0;

    if (n < 0){
        digits++;
    }

    do {
        n /= 10;
        digits++;
    } while (n != 0);


    return digits;
}

void itob(int n, char s[] , int w){
    int i = 0;
    int digits = counter(n);
    int len;
    if (w > digits){
        len = w;
        int diff = w - digits;

        while (i < diff)
        {
            s[i++] = ' ';
        }
    }
    else len = digits;
    
    if (n == 0){
        s[i++] = '0';
        s[i] = '\0';
        return;
    }
    else if (n < 0){
        s[i++] = '-';
    }
    
    

    for (int j = len - 1; n != 0 && j >= 0; j--){
        int val = n % 10;
        val = (val < 0 ? -val : val);
        s[j] = '0' + val;
        n = n / 10;
    }

    s[len] = '\0';
}


int main(){
    int num;
    int w = 0;
    printf ("Enter your value: ");
    scanf("%d", &num);
    printf ("Enter width: ");
    scanf("%d", &w);
    int digits = max(counter(num), w);
    char s[digits + 1] = {};
    itob(num,s, w);
    printf("%s\n", s);
}