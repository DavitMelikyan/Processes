#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

int main() {
    int matrix[4][4] = {{1,2,3,4},{5,6,7,8},{9,10,11,12},{13,14,15,16}};
    pid_t pch1 = fork();
    if (pch1 == 0) {
        int sum = 0;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                sum += matrix[i][j];
            }
        }
        printf("The sum is %d!\n", sum);
        return 0;
    }
    
    pid_t pch2 = fork();
    if (pch2 == 0) {
        int sum = 0;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (i == j) {
                    sum += matrix[i][j];
                    break;
                }
            }
        }
        printf("The sum is %d!\n", sum);
        return 0;
    }
    
    pid_t pch3 = fork();   
    if (pch3 == 0) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (j >= i) printf("%d ", matrix[i][j]);
            }
            printf("\n");
        }
        return 0;
    }
    int status;
    waitpid(pch1, &status, 0);
    waitpid(pch2, &status, 0);
    waitpid(pch3, &status, 0);
    printf("Parent process\n");
    
}