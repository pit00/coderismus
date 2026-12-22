/* https://projecteuler.net/problem=32 */
#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

bool seen[10] = {false};
bool products[999999] = {false};

int number_value(int numb){
    int i = 0, sum = 0, val = 0;
    char array[10];
    sprintf(array, "%d", numb);
    
    while(array[i] != '\0') {
        // printf("%d\n", array[i]);
        val = array[i] - '0';
        if(!seen[val]){
            seen[val] = true;
            sum += val;
        }
        else
            sum += 45; // force wrong compare
        i++;
    }
    
    // printf("%d\n", sum);
    return sum;
}
int pandigital(void){
    // 99*99 = 4 digits > 8 in total
    // 9999*999 is more than 9
    // so the pair must be digits 3 * 2 = 5
    // int max = 987;
    // int min = 12;
    int calc = 0, total = 0;
    
    int unique = number_value(123456789);
    // printf("%d\n", unique);
    for(int k = 1; k < 10; k++){
        seen[k] = false;
        // printf("%d [%d]\n", seen[k], k);
    }
    int aux = 0;
    
    for(int i = 987; i > 123; i--){
        for(int j = 12; j < 99; j++){
            calc = i * j;
            if(calc > 9999) // ?
                continue;
            aux = number_value(i) + number_value(j) + number_value(calc);
            // printf("%d x %d = %d [%d]\n", i, j, calc, aux);
            if (aux == unique){
                printf("%d x %d = %d [%d]\n", i, j, calc, aux);
                total += i;
                total += j;
                if(!products[calc]){
                    total += calc;
                    products[calc] = true;
                    printf("%d\n", total);
                }
            }
            for(int k = 0; k < 10; k++){
                seen[k] = false;
            }
        }
    }
    
    
    return total;
}

int main(void){
    assert(pandigital() == 45228);
    
    return 0;
}
