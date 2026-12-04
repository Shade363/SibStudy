#include <stdio.h>

int main(){
    int code[24] = {200, 200, 200, 404, 200, 500, 301, 200, 200, 404,
200, 200, 500, 500, 200, 500, 200, 200, 404, 200, 200, 200, 301,
200};
int op[4] = {200, 301, 404, 500};
int count[4] = {0};
for (int i =0; i < 24; i++){
    for(int j = 0; j < 4; j++){
        if (code[i] == op[j]){
            count[j] += 1;
            break;
        }
    }
}
int sortop[4];
int sortcount[4];
for(int i = 0; i< 4; i++){
    sortop[i] = op[i];
    sortcount[i] = count[i];
}
for(int i=0; i < 3; i++){
    for(int j = 0; j < 3 - i; j++){
        if (sortcount[j] < sortcount[j+1]){
            int tmpcount = sortcount[j];
            sortcount[j] = sortcount[j+1];
            sortcount[j+1] = tmpcount;
        
            int tmpop = sortop[j];
            sortop[j] = sortop[j+1];
            sortop[j+1] = tmpop;
        }
    }
}

for(int i = 0; i <4; i++){
    printf("%d\t%d\n", op[i], count[i]);
}
printf("Most frequent codes:\n");
for(int i = 0; i < 3; i++){
    printf("Code %d, %d times;\n", sortop[i], sortcount[i]);
}
for(int i = 0; i<4; i++){
    printf("%d: ",op[i]);
    for(int j = 0; j < count[i]; j++){
        printf("*");
    }
    printf("\n");
}
return 0;
}
