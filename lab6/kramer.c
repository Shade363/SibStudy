#include <stdio.h>
#include <math.h>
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
    int N = 0;
    printf("Enter N:");
    scanf("%d",&N);
    double matrix[N][N+1];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N+1; j++) {
            printf("Enter a[%d][%d]:",i,j );
            scanf("%lf", &matrix[i][j]); 
            }
        }
    kramer(N,matrix);
    return 0; 
}