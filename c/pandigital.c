/* https://projecteuler.net/problem=32 */
#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

bool seen[10] = {false}; // bool for repeated digits
bool products[10000] = {false}; // bool to set unique products calc

// convert number to the sum of each digit
int number_value(int numb){
    int i = 0, sum = 0, val = 0;
    char array[10];
    sprintf(array, "%d", numb);
    
    while(array[i] != '\0') {
        val = array[i] - '0';
        if(!seen[val]){
            seen[val] = true;
            sum += val;
        }
        else
            sum += 45; // force wrong compare
        i++;
    }
    
    return sum;
}

int pandigital(void){
    // must be 9 digits in total
    // 67 * 89 = 5963 -> less than 9
    // 3456 * 789 = 2726784 -> more than 9
    // so the pair prod must be digits [3] * [2] = [4] and [1] * [4] = [4]
    int calc = 0, total = 0, aux = 0;
    int unique = number_value(123456789); // 45
    
    for(int k = 1; k < 10; k++){
        seen[k] = false;
    }
    
    // [3] and [2]
    for(int i = 987; i > 123; i--){
        for(int j = 12; j < 98; j++){
            calc = i * j;
            if(calc > 9999) // pass 4 digits
                continue;
            
            aux = number_value(i) + number_value(j) + number_value(calc);
            if (aux == unique){
                // printf("%d x %d = %d [%d]\n", i, j, calc, aux);
                if(!products[calc]){
                    total += calc;
                    products[calc] = true;
                }
            }
            for(int k = 0; k < 10; k++){
                seen[k] = false;
            }
        }
    }
    
    // [1] and [4]
    for(int i = 9; i > 0; i--){
        for(int j = 1234; j < 9876; j++){
            calc = i * j;
            if(calc > 9999) // pass 4 digits
                continue;
            
            aux = number_value(i) + number_value(j) + number_value(calc);
            if (aux == unique){
                if(!products[calc]){
                    total += calc;
                    products[calc] = true;
                }
            }
            for(int k = 0; k < 10; k++){
                seen[k] = false;
            }
        }
    }
    
    
    // printf("%d\n", total);
    return total;
}

int main(void){
    assert(pandigital() == 45228);
    
    return 0;
}
