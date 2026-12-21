#include <stdio.h>
#include <ctype.h>


double ato_f(char s[]){
    double value = 0.0, power = 1;
    int i;

    for (i = 0; isspace(s[i]); i++){};

    int sign = (s[i] == '-' ? -1 : 1);

    if (s[i] == '-' || s[i] == '+') i++;

    while (isdigit(s[i]))
    {
        value = value * 10 + (s[i] - '0');
        i++;
    }

    if(s[i] == '.') {
        i++;
        while (isdigit(s[i]))
        {
            value = value * 10 + (s[i++] - '0');
            power *= 10;
        }
    }


    if (s[i] == 'e' || s[i] == 'E'){
        i++;
        if(s[i] == '-'){
            i++;
        int num = 0;
         while (isdigit(s[i]))
        {
            num = num * 10 + (s[i++] - '0');
        }

        for (int j = 0; j < num; j++){
            power *= 10;
        }
        i++;
    }
    else if(s[i] == '+'){
        i++;
        int num = 0;
         while (isnumber(s[i]))
        {
            num = num * 10 + (s[i++] - '0');
        }

        for (int j = 0; j < num; j++){
            power /= 10;
        }
    }
    else {
        int num = 0;
         while (isdigit(s[i]))
        {
            num = num * 10 + (s[i++] - '0');
        }

        for (int j = 0; j < num; j++){
            power /= 10;
        }
    }

    }

    
    return sign * value/power;
}


int main(){
    char s[] ="12.5E+2";
    double value = ato_f(s);
    printf("%0.10lf", value);
}