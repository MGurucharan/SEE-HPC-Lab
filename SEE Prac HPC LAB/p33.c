#include<stdio.h>
#include<omp.h>
#include<stdlib.h>
#include<time.h>

static long num_steps=1000000000;

int main()
{
  // Atomic

  double step,x,sum=0.0;

  step=1.0/(long)num_steps;

  double pi;

  double start=omp_get_wtime();

  #pragma omp parallel
  {
    double local_sum=0.0;
    #pragma omp for
    for(int i=0;i<num_steps;i++)
    {
      x=(i+0.5)*step;
      local_sum+=(4.0)/(1.0+x*x);
    }
    #pragma omp critical
    {
      sum+=local_sum;
    }
  }

  double end=omp_get_wtime();

  pi=sum*step;

  printf("PI Value is : %.15f \n",pi);
  printf("Total time taken : %lf\n",end-start);

  return 0;
}