#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(int argc,char**argv)
{
  int numproc,rank;

  int sum=0;
  int total_sum=0;

  MPI_Init(&argc,&argv);

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  MPI_Comm_size(MPI_COMM_WORLD,&numproc);

  srand(rank);

  sum=rand()%100;

  printf("Robot %d picked %d mangoes \n",rank,sum);

  MPI_Reduce(&sum,&total_sum,1,MPI_INT,MPI_SUM,0,MPI_COMM_WORLD);

  if(rank==0)
  {
    printf("Total mangoes %d , picked by %d Robots \n",total_sum,numproc);
  } 

  MPI_Finalize();
}
// run :

// gedit p7.c, mpicc p7.c , mpirun -np 4 ./a.out

