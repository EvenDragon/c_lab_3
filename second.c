#include <stdio.h>
#include <math.h>
#include <stdint.h>
#define N 10000000

int8_t mu_arr[N+1];
uint32_t phi_arr[N+1];
uint16_t tao_arr[N+1];

int build_recheto()
{
    for (int i = 1; i < N+1; i++)
    {
        mu_arr[i] = 1;
        phi_arr[i] = i;
        tao_arr[i] = 1;
    }
    
    for (int i = 2; i < N+1; i++)
    {
        if (phi_arr[i] != i) continue;

        for (int j = i; j < N+1; j+=i)
        {
            int x = j;
            int k = 0;
            while (x % i == 0)
            {
                x/=i;
                k++;
            }
            
            phi_arr[j] -= phi_arr[j] / i;

            if (k>1) mu_arr[j] = 0;
            else mu_arr[j] *= -1;
            
            tao_arr[j] *= (k+1);
        }
        
        
    }
    return 0;
}


int main(void)
{
    build_recheto();

    int i;
    puts("Enter ur number: ");
    scanf("%d", &i);
    if (i<1 || i>N)
    {
        puts("Number must be Natural and less then 10000000");
        return 0;
    }
    
    printf("i: %d\tmu: %d\tphi: %u\ttao: %u\n", i, mu_arr[i], phi_arr[i], tao_arr[i]);

    return 0;
}