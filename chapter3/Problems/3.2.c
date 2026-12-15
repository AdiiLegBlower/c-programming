#include <stdio.h>

#define MAX 1000
 
void escape(char s[], char t[]){
    int i, j;
    i = j = 0;

    while (t[i] != '\0')
    {
        switch (t[i])
        {
        case '\n':
            s[j++] = '\\';
            s[j++] = 'n';
            i++;
            break;

        case '\t':
            s[j++] = '\\';
            s[j++] = 't';
            i++;
            break;
        
        default:
            s[j++] = t[i++]; 
            break;
        }
    }
    s[j] = '\0';
}

int main(){
    char t[] = "Hello\nWorld\t!";
    char s[MAX];
    escape(s, t);
    printf("%s\n", s);
}