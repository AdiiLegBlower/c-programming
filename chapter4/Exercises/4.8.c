#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#define MAX 100
#define NUMBER '0'


int top = 0;
double stack[100] = {};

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

void swap(void){
    if(top < 2) {
        printf ("No enough elements to swap\n");
        return;
    }
    double temp = stack[top -1];
    stack[top - 1] = stack [top - 2];
    stack[top - 2] = temp;
}

void clear(void){
    top = 0;
}

void duplicate(void){
    if(top < 1) {
        printf ("No enough elements to Duplicate\n");
        return;
    }
    stack[top] = stack[top - 1];
    top++;
}

int buffer[1] = {};
int bufp = 0;

int getcha(){
    if (bufp == 1){
        bufp = 0;
        return buffer[0];
    }
    return  getchar();
}

void ungetcha(int c){
    if (bufp == 1){
        printf("Buffer is full\n");
        return;
    }

    buffer[bufp++] = c;
    bufp = 1;
}


void ungets(char s[]){
    size_t length = strlen(s); 
    while (length > 0)
    {
        ungetcha(s[--length]);
    }
}

int gettop(char s[]){
    int c, i;
    while ((s[0] = c = getcha()) == ' ' || c  == '\t'){};
    s[1] = '\0';
    i = 0;

    if (c == '-'){
        if (!isdigit(c = getcha()) && c != '.') {
            if(c != EOF) ungetcha(c);
            return '-';
        }
        else s[++i] = c;
    }

    

    if(!isdigit(c) && c != '.' && c != '-'){
        return c;
    }

    

    if(isdigit(c))
        while (isdigit(s[++i] = c = getcha())){};

    if(c == '.'){
        while (isdigit(s[++i] = c = getcha())){};
    }

    s[i] = '\0';
    
    if(c != EOF){
        ungetcha(c);
    }

    return NUMBER;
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
    char stri[MAX];
    int c;
    int var = 0;
    double Vari[26];

    while ((c = gettop(stri)) != EOF)
    {
        switch (c)
        {
        case NUMBER:
            push(ato_f(stri));
            break;

        case '+':
            push(pop() + pop());
            break;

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
            
        }
        
        case '\n':
            printf("The result: \t %.8lf\n", pop());
            break;
        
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
