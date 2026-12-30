/* https://projecteuler.net/problem=37 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PRIME_TOTAL 750000
int primes[PRIME_TOTAL] = {2, 3}; // first + second primes, rest is 0
int prime_cur = 5; // third prime
int prime_pos = 2;

bool is_prime(int prime){
    if(prime < 2) return false;
    
    // binary search (guess)
    if(prime_cur > prime){
        int low = 0;
        int high = prime_pos - 1;
        
        while(low <= high){
            int mid = low + (high - low) / 2;
            
            if(primes[mid] == prime)
                return true;
            
            if(primes[mid] < prime){
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        
        return false;
    }
    
    // not found, try loop, save prev found primes
    while(prime_cur <= prime){
        bool is = true;
        int i = 0;
        
        while(primes[i] <= prime_cur / primes[i]){ // stay here to test if prime, or break
            if(prime_cur % primes[i] == 0){
                is = false;
                break; // not prime
            }
            i++; // prime (continue)
        }
        
        if(is){
            if(prime_pos >= PRIME_TOTAL){ // check for hard limit
                printf("FULL (%d)", prime_cur);
                exit(1);
            }
            
            primes[prime_pos] = prime_cur; // save prev primes
            prime_pos++;
            
            if(prime_cur == prime)
                return true; // is prime
        }
        
        prime_cur += 2; // skip even values
    }
    
    return false; // is not prime
}

char digits[10];

int truncatable(void){
    int val = PRIME_TOTAL, sum = 0, left, right, dig;
    bool flag = false;
    
    while (val > 7){
        if(is_prime(val)){
            // printf("P %d\n", val);
            flag = true;
            
            // get digits for left
            sprintf(digits, "%d", val);
            dig = (int)strlen(digits);
            
            right = left = val;
            while(1){
                right /= 10; // trim right digit
                
                if(right == 0){ // stop condition
                    // every left and right are primes
                    break;
                }
                
                // printf("R %d\n", right);
                if(!is_prime(right)){ // right prime check
                    flag = false;
                    break;
                }
                
                left = left % (int)pow(10, dig - 1); // trim left digit
                // printf("L %d\n", left);
                if(!is_prime(left)){ // left prime check
                    flag = false;
                    break;
                }
                dig--;
            }
        }
        
        if(flag){
            // printf("%d\n", val);
            sum += val;
            flag = false;
        }
        val--;
    }
    
    return sum;
}

int main(void){
    assert(truncatable() == 748317);
    
    return 0;
}
