/* https://projecteuler.net/problem=36 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

char b10[8];
char b2[21];

void binary(int val){
    int count = 0;
    while(val != 0){
        b2[count] = (val % 2) + '0';
        val /= 2;
        count++;
    }
    b2[count] = '\0';
}

int palindromes(void){
    int val = 1000000; // [7 digits max] -> 11110100001001000000 [20 digits max]
    int size, sum = 0;
    bool pali = true;
    
    // main loop
    while(val > 0){
        pali = true;
        
        // convert int to char
        sprintf(b10, "%d", val);
        size = (int)strlen(b10);
        
        // check if array of base 10 is pali
        for(int i = 0; i < size; i++){
            if(b10[i] != b10[size - 1]){
                pali = false;
                break;
            }
            size--;
        }
        
        // if is
        if(pali){
            // convert base 10 to 2 [at b2 array], them char
            binary(val);
            
            // digits of binary
            size = (int)strlen(b2);
            
            // check if array of base 2 is pali
            for(int i = 0; i < size; i++){
                if(b2[i] != b2[size - 1]){
                    pali = false;
                    break;
                }
                size--;
            }
            
            if(pali){
                // printf("%d\n", val);
                // printf("%s\n", b2);
                sum += val; // both bases is pali, sum
            }
        }
        val--;
    }
    
    return sum;
}

int main(void){
    assert(palindromes() == 872187);
    
    return 0;
}
