#include <stdio.h>
#include <string.h>

void reverse_char(char s[], int left, size_t right){
    if (left >= right){
        return;
    }
    
    char temp = s[left];
    s[left] = s[right];
    s[right] = temp;

    reverse_char(s, left + 1, right - 1);
}


void reverse(char s[]){
    reverse_char(s, 0, strlen(s) - 1);
}

int main(){
    char Name[] = "Aditya";
    reverse(Name);
    printf("%s", Name);
}