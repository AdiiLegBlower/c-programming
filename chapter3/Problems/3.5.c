#include <stdio.h>

int counter(int n, int b){
    int digits = 0;

    if (n < 0){
        digits++;
    }

    do {
        n /= b;
        digits++;
    } while (n != 0);


    return digits;
}

void itob(int n, char s[] , int b){

    int digits = counter(n , b);
    
    if (n == 0){
        s[0] = '0';
        s[digits] = '\0';
        return;
    }
    else if (n < 0){
        s[0] = '-';
    }
    
    

    for (int i = digits - 1; n != 0 && i >= 0; i--){
        int val = n % b;
        val = (val < 0 ? -val : val);
        s[i] = (  val < 10 ? '0' + val : 'A' - (10 - val));
        n = n / b;
    }

    s[digits] = '\0';
   
}


int main(){
    int num;
    int b = 0;

    printf ("Enter your value: ");
    scanf("%d", &num);

    
    while (b < 2 || b > 36)
    {
        printf ("Enter base: ");
        scanf("%d", &b);
    }
    
    

    int digits = counter(num , b);


    char s[digits + 1] = {};
    itob(num, s, b);
    printf("%s\n", s);
}