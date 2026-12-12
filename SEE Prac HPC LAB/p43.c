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
    #pragma omp critical
    {
      if(omp_get_thread_num()==0)
      {
        
      }
    }
  }
}