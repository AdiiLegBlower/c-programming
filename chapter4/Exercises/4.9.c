#include <stdio.h>

#define BUFF 100
int buffer[BUFF] = {};
int bufp = 0;

int getcha(){
    return (bufp > 0 ? buffer[--bufp] : getchar());
}

void ungetcha(int c){
    if (bufp == BUFF){
        printf("Buffer is full\n");
        return;
    }

    buffer[bufp++] = c;
}


int gettop(char s[]){
    int c, i;


    while ((s[0] = c = getcha()) == ' ' || c  == '\t'){};
    s[1] = '\0';
    i = 0;

    if (c == EOF) return EOF;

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
    
    ungetcha(c);

    return '\0';
}


