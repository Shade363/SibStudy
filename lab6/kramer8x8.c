#include <stdio.h>
#include <math.h>
#define N 8
double determinant(int n,double matrix[n][n]){
    if (n == 1) return matrix[0][0];
    if (n == 2) return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];

    double det = 0;
    double submatrix[n-1][n-1];

    for (int x = 0; x < n; x++) {
        int subi = 0;
        for (int i = 1; i < n; i++) {
            int subj = 0;
            for (int j = 0; j < n; j++) {
                if (j == x) continue;
                submatrix[subi][subj] = matrix[i][j];
                subj++;
            }
            subi++;
        }
        det += pow(-1, x) * matrix[0][x] * determinant(n - 1, submatrix);
    }
    return det;
}
void kramer(int n, double matrix[n][n+1]){
    double tmpmatrix[n][n];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            tmpmatrix[i][j] = matrix[i][j];
        }
    }
    double detmain = determinant(n, tmpmatrix);
    for(int k = 0; k < n; k++){
        for(int i = 0; i < n; i++){
         for(int j = 0; j < n; j++){
            tmpmatrix[i][j] = matrix[i][j];
            }
        }
    for(int p = 0; p < n; p++){
        tmpmatrix[p][k] = matrix[p][n];
        }
    double detx = determinant(n, tmpmatrix);
    double x = detx / detmain;
    printf("x%d = %.4f\n", k+1,x);    
    }
}
int main(){
    double matrix[N][N+1] = {
        { 2,  6, -2,  3,  3,  6,  1,  6,  22}, 
        { 1,  4,  4,  2,  4,  7, -2,  3,  39}, 
        { 3,  6,  7, -1,  0,  5,  3,  1,  34}, 
        { 7,  3,  6,  0,  7,  4,  2,  4,  23},
        { 1,  0, -1,  2,  3,  6,  0, -2,   3}, 
        {-1,  0,  2,  6, -2,  0,  5, -1,  26}, 
        { 4,  5, -2,  7,  4,  4,  5, -2,  17}, 
        { 3,  3,  4,  6, -2,  6, -2,  2,  37}
    };

    kramer(N,matrix);
    return 0; 
}