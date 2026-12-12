#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<omp.h>

int main()
{
  int n;
  scanf("%d",&n);

  int *a=(int*)malloc(n*sizeof(int));

  a[0]=0;
  a[1]=1;

  omp_set_num_threads(2);

  #pragma omp parallel
  {
    #pragma omp single
    {
      printf("Thread id that is calcing : %d \n",omp_get_thread_num());

      for(int i=2;i<n;i++)
      {
        a[i]=a[i-1]+a[i-2];
      }
    }
    #pragma omp single
    {
      printf("Thread id that is printing : %d \n",omp_get_thread_num());

      for(int i=0;i<n;i++)
      {
        printf("fib[%d]=%d\n",i,a[i]);
      }
    }
  }
}