#include <stdio.h> 
#include <string.h>
#include <ctype.h>

#define max 5

int split_words(char text[],char *words[]){
    int count = 0;
    char *t = strtok(text, " ");
    while(t!= NULL && count <= max){
        words[count] = t;
        count+=1;
        t = strtok(NULL," ");
    }
    return count;
}

void reverse_str(char text[]){
    char *words[max];
    int count = split_words(text, words);
    for(int i = count - 1; i >= 0; i--){
        printf("%s ", words[i]);
    }
    printf("\n");
    printf("words: %d\n", count);
}   


int main(){
    printf("Variant 6\n");
    char text[] = "one two three four";
    reverse_str(text);
    return 0;
}