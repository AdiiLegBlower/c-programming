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

int getint(int * num){
    int sign, c, buffer;
    while (isspace(c = getch()));

    if(!isdigit(c) && c != EOF && c != '+' && c != '-'){
        ungetch(c);
        return 0;
    }
    
    sign = (c == '-' ? -1 : 1);

    if (c == '+' || c == '-'){
        buffer = c;
        c = getch();

        if(!isdigit(c) && c != EOF) {
        ungetch(c);
        ungetch(buffer);
        return 0;
        }
        else if (c == EOF){
            ungetch(buffer);
            return 0;
        }
    }

    

    for(*num = 0; isdigit(c); c = getch()){
        *num = 10 * *num + (c - '0');
    }

    *num *= sign;
    
    if(c != EOF) ungetch(c);
    
    return c;

}

int main(){
    int num;
    int result = getint(&num);
    if (result > 0 || result == EOF){
        printf("Result: %d\n", num);
        printf("Result: %d\n", result);
    }
    else printf ("Error: %d\n", result);
}