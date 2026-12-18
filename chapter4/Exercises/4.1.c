#include <stdio.h>
#include <string.h>

int strindex(char s[], char t[]){
    int ind = -1;
    int count1 = strlen(s);
    int count2 = strlen(t);

    if (count2 > count1) return ind;

    for(int i = 0; s[i] != '\0'; i++){
        if(s[i] == t[0]){
            int iter = i;
            int temp = -1;
            for(int j = 0; t[j] != '\0'; j++){
                if(t[j] == s[iter++]){
                    temp = i;
                }
                else {
                    temp = -1;
                    break;
                }
            }
            if (temp != -1) ind = temp;
        }
    }

    return ind;
}


int main(){
    char s[] = "hello";
    char t[] = "l";
    printf("%d\n", strindex(s, t));
}