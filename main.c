#include <stdio.h>
#include <math.h>
#include <stdlib.h>

long double calculate_accuracy(long double s, long double eps)
{
    long double N = ceill(powl(1/((s-1)*eps),(1/(s-1))));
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

long double second_method(long double s, long double N)
{
    unsigned char *composite = calloc(N+1, sizeof(*composite));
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
    return product;
}

int main(void)
{
    long double s, eps;
    puts("Enter s and accuracy:");
    scanf("%Lf %Lf", &s, &eps);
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

    printf("First method: %Lf\n",first_method(s,N));
    printf("Second method: %Lf\n",second_method(s,N));
    return 0;
}