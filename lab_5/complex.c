#include <stdio.h> 
#include <stdlib.h>
#include <time.h>
#define N 10
int randranged(int a, int b){
    return a + rand() % (b - a + 1);
}
int main(){
    srand(time(NULL));
    double s[2*N];
    double E = 0;
    double max = 0;
    int max_index = 0;
    for(int i = 0; i < N; i++){
        s[2*i] = randranged(-32768, 32767);
        s[2*i + 1] = randranged(-32768, 32767);
    } 
    for(int i = 0; i < N; i++){
        printf("s[%d] = %.1f + j*(%.1f)\n",i, s[2*i], s[2*i + 1]);
    }
    for(int k = 0; k < N; k++){
        E += ((s[2*k] * s[2*k]) + (s[2*k + 1] * s[2*k + 1]));
    }
      printf("E = %.1f\n", E);
    for(int i = 0; i < N; i++){
        if(s[2*i] > max){
            max = s[2*i];
            max_index = i;
        }
    }
    printf("max = %.1f, index = %d\n",max,max_index);
    return 0;
}