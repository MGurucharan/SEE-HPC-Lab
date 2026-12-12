#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<omp.h>

int main()
{
  int n;
  scanf("%d",&n);

  int *a=(int*)malloc(n*sizeof(int));

  int gen=2;

  a[0]=0;
  a[1]=1;
  
  omp_set_num_threads(2);

  #pragma omp parallel shared(a,gen,n)
  {
    #pragma omp sections
    {
      #pragma omp section
      {
        for(int i=2;i<n;i++)
        {
          #pragma omp critical
          {
            a[i]=a[i-1]+a[i-2];
            gen++;
          }
          #pragma omp flush(gen)
        }
      }
      #pragma omp section
      {
        int lp=0;
        while(lp<n)
        {
          #pragma omp flush(gen)
          {
            if(lp<gen)
            {
              printf("Fib[%d]=%d\n",lp,a[lp]);
              lp++;
            }
          }
        }
      }
    }
  }
}