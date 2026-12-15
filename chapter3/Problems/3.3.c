#include <stdio.h>

#include <ctype.h>



void expand(char s1[], char s2[]){
    int i = 0;
    int isranged = 0;
    int start, end, j = 0;
    while (!isalnum(s1[i]) && s1[i] != '\0')
        {
            s2[j++] = s1[i++];
        } 

    while (s1[i] != '\0')
    {

        if (s1[i] == '-' ){
            isranged = 1;
            i++;
        }
        else if (isalnum(s1[i]) && isranged == 0){
            start = s1[i];
            s2[j++] = start;
            i++;
        }
        else {
            end = s1[i];
            for (int k = start + 1; k <= end; k++){
                s2[j++] = k;
            }
            isranged = 0;
            start = end;
            i++;
        }
    }

    if (isranged){
        for (int k = i - 1; k > 0 && !isalnum(s1[k]); k--){
        s2[j++] = s1[k];
    }
    }


    s2[j] = '\0';
}

int main (){
    char a[] = "a-z---";
    char b[1000] = {};
    expand(a, b);
    printf("%s ", b);
}

