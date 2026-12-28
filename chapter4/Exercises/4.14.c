#include <stdio.h>

#define swap(t, x, y)       \
                        do {  \
                        t swap_var = x ; \
                        x = y ; \
                        y = swap_var;   \
                        } while (0)
                        


int main (){
    int x = 10;
    int y = 20;

    swap(int, x, y);

    printf("x = %d \ny = %d\n", x, y);

}