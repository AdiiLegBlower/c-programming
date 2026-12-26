#include <stdio.h>
#include <ctype.h>
#include <math.h>


#define NUMBER '0'
#define MAX 100

int top = 0;
double stack[MAX] = {};

void push(double n){
    if (top == MAX){
        printf("Stack is full\n");
        return;
    }
    else {
        stack[top++] = n; 
    }
}

double pop(){
    double val;
    if (top <= 0){
        printf("Stack is empty\n");
        return 0;
    }
    else {
        val = stack[--top];
    }

    return val;
}

double display(void){
    if (top <= 0) {
        printf("Stack is empty\n");
        return 0.0;
    }
    return stack[top - 1];
}

int my_getline(char s[], int lim){
    int c;
    int i = 0;
    int len = 0;
    while (--lim > 0 && (c = getchar()) != EOF && c != '\n')
    {
        s[i++] = c;
        len++;
    }

    if(c == '\n') s[i++] = '\n';

    s[i] = '\0';

    return len;
}

int j = 0;

int gettop(char s[], char num[]){
    int c, i;
    while (s[j] != '\0')
    {
        while ((num[0]= c = s[j++]) == ' ' || c == '\t')
        {
            if(s[j] == '\0'){
                j--;
                return '\0';
            }
        }
        num[1] = '\0';
        i = 0;
        if(c == '-'){
            if(!isdigit(c = s[j++]) && c != '.'){
                j--;
                return '-';
            }
            else {
                num[++i] = c;
            }
        }
        
        if (!isdigit(c) && c != '.' && c != '-'){
            return c;
        }
        
        if (isdigit(c)){
            while (isdigit(num[++i] = c = s[j++]))
            {}
        
        }

        if (c == '.'){
            while (isdigit(num[++i] = c = s[j++]))
            {}
        }

        num[i] = '\0';
        j--;
        return NUMBER;       
    }

    return '\0';
}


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
         while (isdigit(s[i]))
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
    int n = 1000;
    char stri[n] = {};
    char num[n] = {};
    int i = 0;
    char c;
    int var = 0;
    double Vari[26] = {0};
    my_getline(stri, n);
    
    while (my_getline(stri, n) > 0)
    {
        while ((c = gettop(stri, num)) != EOF)
    {
        switch (c)
        {
        case NUMBER:
            push(ato_f(num));
            printf("pushing: %s\n", num);
            break;
        
        case '+':{
            double sum = pop() + pop();
            printf("The sum: %lf\n", sum);
            push(sum);
            break;
        }

        case '*':
            push(pop() * pop());
            break;

        case '/':{
            double Num = pop();
            if (Num != 0)
            push(pop()/Num);
            else 
            printf("Divison by 0 is not defined\n");
            break;

        }

        case '%':{
            double Num = pop();
            if (Num != 0.0)
            push(fmod(pop(), Num)); 
            else 
            printf("Divison by 0 is not defined\n");
            break;
        }
            
        case '-':{
            double Num = pop();
            push(pop() - Num);
            break;
        }

        case 's':{
            push(sin(pop()));
            break;
        }

        case 'e':{
            push(exp(pop()));
            break;
        }

        case 'p':{
            double pwer = pop();
            double base = pop();
            if ((base == 0 && pwer <= 0) || (base < 0 && floor(pwer) != pwer)){
                printf("Error: Invalid Inputs\n");
                break;
            }
            push(pow(base, pwer));
            break;
        }
        
        case '=':{
            if('A' <= var && 'Z' >= var){
                pop();
                Vari[var - 'A'] = pop();
                push(Vari[var - 'A']);
            }
            else {
                printf("No valid variable\n");
            }
            break;
        }

        case '\n': {
            printf("The result: %lf\n", pop());
            break;
        }

        case '\0':{
            j = 0;
            my_getline(stri, n);
            break;
        }
        
        default:
            if('A' <= c && 'Z' >= c){
                push(Vari[c - 'A']);
            } else {
                printf("Enter valid token\n");
            }
            break;
        }
        var = c;
    }
    }    
}