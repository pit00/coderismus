/* https://projecteuler.net/problem=34 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

long long fact(int numb){
    long long fat = 1;
    
    while(numb > 1){
        fat *= numb;
        numb--;
    }
    
    return fat;
}

int dig_fact_sum(int numb){
    int sum = 0;
    while(numb > 9){
        sum += fact(numb % 10);
        numb /= 10;
    }
    sum += fact(numb);
    
    return sum;
}

int factorials(void){
    // 145 == 1! + 4! + 5!
    // 9! = 362880 [6 digits]
    int dmax = fact(9); // biggest single digits
    int smax = dmax, dig = 1;
    
    // get the digits of biggest factorial sum
    char fat[20];
    sprintf(fat, "%d", smax);
    int fdig = (int)strlen(fat);
    
    while(dig <= fdig){ // check the max combination possible (number of single digits sum is lower them digits of result)
        smax += dmax; // increment biggest
        sprintf(fat, "%d", smax);
        fdig = (int)strlen(fat);
        dig++; // increment digit size
    }
    smax -= dmax; // trim last sum
    
    int sum = 0; // sum of all found
    
    while(smax > 2){ // check all value bellow max
        if(smax == dig_fact_sum(smax)){
            // printf("FOUND!: %d\n", fmax);
            sum += smax;
        }
        
        smax--;
    }
    
    // printf("%d\n", sum);
    return sum;
}

int main(void){
    assert(factorials() == 40730);
    
    return 0;
}
