/* https://projecteuler.net/problem=29 */
#include <assert.h>
#include <math.h>
#include <stdbool.h>

#define PRIME_MAX 25
// cheat - until 100
int primes[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
    31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97
};

/*
// 2: powers 2, 4, 8, 16, 32, 64
// 3: powers 3, 9, 27, 81
// 5: powers 5, 25
// 7: powers 7, 49
int seen2[601] = {0}; // 64^100 > 2^6^100
int seen3[401] = {0}; // 81^100 > 3^4^100
int seen5[201] = {0}; // 25^100 > 5^2^100
int seen7[201] = {0}; // 49^100 > 7^2^100
// 36: roots 6
// 100: roots 10
int seen6[201] = {0}; // 36^100 > 6^2^100
int seen10[201] = {0}; // 100^100 > 10^2^100
*/

int distinct(void){
    int count = 0, iter, prime, root, a_aux, b_aux, flag = 0;
    bool seen[101][601] = {{false}}; // 64^100 > 2^6^100, so 600 is the max exp dup value
    
    for(int a = 2; a <= 100; a++){
        for(int b = 2; b <= 100; b++){
            iter = 0;
            flag = 0;
            a_aux = a;
            b_aux = 0;
            
            // prime loop
            while(iter < PRIME_MAX && a > primes[iter]){
                prime = primes[iter];
                
                if(prime == a){ // every prime is unique
                    count++;
                    flag = 1;
                    break;
                }
                
                while(a_aux % prime == 0){ // prime reduction
                    b_aux++;
                    a_aux /= prime;
                    if(a_aux == 1){
                        b_aux *= b;
                        flag = 1;
                        if(b_aux > 100 && !seen[prime][b_aux]){
                            seen[prime][b_aux] = true;
                            count++;
                        }
                        break;
                    }
                }
                a_aux = a;
                b_aux = 0;
                iter++;
            }
            
            if (flag == 0) { // root reduction
                root = (int)sqrt(a);
                if(root * root == a){
                    a_aux = root;
                    b_aux = 0;
                    for(int i = 0; i < PRIME_MAX; i++){
                        if(a_aux % primes[i] == 0){
                            b_aux++;
                            while(a_aux % primes[i] == 0)
                                a_aux /= primes[i];
                        }
                    }
                    
                    if(b_aux != 1 || a_aux != 1){
                        b_aux = 2 * b;
                        if(b_aux > 100 && !seen[root][b_aux]){
                            seen[root][b_aux] = true;
                            count++;
                        }
                        flag = 1;
                    }
                }
            }
            
            if(flag == 0)
                count++;
        }
    }
    
    return count;
}

int main(void){
    assert(distinct() == 9183);
    
    return 0;
}
