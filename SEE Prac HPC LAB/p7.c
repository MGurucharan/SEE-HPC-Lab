#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>

int main(int argc,char**argv)
{
  int numproc,rank;

  int total_sum=0,sum=0;

  MPI_Init(&argc,&argv);

  MPI_Comm_size(MPI_COMM_WORLD,&numproc);

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  srand(rank);

  sum=rand()%100;

  printf("Mangoes picked %d by robot %d \n",sum,rank);

  MPI_Reduce(&sum,&total_sum,1,MPI_INT,MPI_SUM,0,MPI_COMM_WORLD);

  if(rank==0)
  {
    printf("Rank %d robot picked %d mangoes : \n",rank,total_sum);
  }

  MPI_Finalize();

}