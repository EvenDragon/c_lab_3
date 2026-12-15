#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define MAX_N 100000000

long double calculate_accuracy(long double s, long double eps)
{
    long double N = ceill(powl(1/((s-1)*eps),(1/(s-1))));
    if (N>MAX_N)
    {
        printf("There will be too much space in memory for my ltl programm xD\n");
        return -1;
    }
    
    return N;
}

long double first_method(long double s, long double N)
{
    long double sum = 0;

    for (int n = 1; n <= N; n++)
    {
        sum += powl(n,-s);
    }
    return sum;
}

int second_method(long double s, long double N, long double * ans)
{
    unsigned char *composite = calloc(N+1, sizeof(*composite));

    if (composite == NULL)
    {
        printf("Memory error, N = %Lf", N);
        return -1;
    }
    

    long double rootN = ceill(powl(N, 0.5));
    for (int i = 2; i <= rootN; i++)
    {
        if (composite[i]==0)
        {
            for (int j = i*i; j < N+1; j+=i)
            {
                composite[j] = 1;
            }
        }
    }

    long double product = 1;
    
    for (int i = 2; i < N+1; i++)
    {
        if (composite[i]==0)
        {
            product *= (1/(1-powl(i,-s)));
        }
        
    }

    free(composite);
    *ans = product;
    return 0;
}

int main(void)
{
    long double s, eps;
    puts("Enter s and accuracy:");

    if (scanf("%Lf %Lf", &s, &eps) != 2)
    {
        puts("Enter two numbers, for example: 2 0.000001");
        return 1;
    }

    if (s<=1)
    {
        puts("s must be greater than 1");
        return 0;
    }
    if (eps<=0)
    {
        puts("eps must be greater than 0");
        return 0;
    }

    long double N = calculate_accuracy(s,eps);
    if (N==-1) return 0;

    printf("First method: %Lf\n",first_method(s,N));

    long double second_m_ans;
    if(second_method(s,N, &second_m_ans) == -1) return 0;

    printf("Second method: %Lf\n", second_m_ans);
    return 0;
}