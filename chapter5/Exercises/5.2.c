#include <stdio.h>
#include <ctype.h>


#define MAX 1000

int buff[MAX];
int top = 0;

int getch(void){
    return (top > 0 ? buff[--top] : getchar());
}

void ungetch(int c){
    if(top == MAX){
        printf("Buffer is full\n");
        return;
    }
    buff[top++] = c;
}

int getfloat(float * num){
    int sign, c, buffer;
    float value;
    double power = 1;
    int hasSign = 0, hasDot = 0;
    while (isspace(c = getch()));

    if(!isdigit(c) && c != EOF && c != '+' && c != '-' && c != '.'){
        ungetch(c);
        return 0;
    }
    
    sign = (c == '-' ? -1 : 1);

    if (c == '+' || c == '-'){
        hasSign = 1;
        buffer = c;
        c = getch();

        if(!isdigit(c) && c != EOF && c != '.') {
        ungetch(c);
        ungetch(buffer);
        return 0;
        }
        else if (c == EOF){
            ungetch(buffer);
            return 0;
        }
    }

    
    int hasDigit = 0;

    for(value = 0; isdigit(c); c = getch()){
        hasDigit = 1;
        value = 10 * value + (c - '0');
    }

    

    if(c == '.'){
        hasDot = 1;
        buffer = '.';
        c = getch();
        for(; isdigit(c); c = getch()){
            hasDigit = 1;
            value = 10 * value + (c - '0');
            power *= 10;
        }
    }

    if(hasDot && !hasDigit) {
        if (c != EOF)
        ungetch(c);
        ungetch(buffer);
        if (hasSign)
        ungetch((sign == -1 ? '-' : '+'));
        return 0;
    }
    value /= power;
    value *= sign;
    
    *num = value;

    if(c != EOF) ungetch(c);
    
    return c;

}

int main(){
    float num;
    int result = getfloat(&num);
    if (result > 0 || result == EOF){
        printf("Value: %lf\n", num);
        printf("Result: %d\n", result);
    }
    else printf ("Error: %d\n", result);
}