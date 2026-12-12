#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>

int main(int argc,char**argv)
{
  int size,rank;

  float recvbuf,sendbuf[100];

  MPI_Init(&argc,&argv);

  MPI_Comm_size(MPI_COMM_WORLD,&size);

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  if(rank==0)
  {
    int i;
    printf("Before scatter , rank 0 sendbuf : \n");
    for(int i=0;i<size;i++)
    {
      srand(i);
      sendbuf[i]=(float)rand()%1000/10;
      printf("Sendbuf[%d] = %.f\n",i,sendbuf[i]);
    }
    printf("After scatter : \n");
  }
  MPI_Scatter(sendbuf,1,MPI_FLOAT,&recvbuf,1,MPI_FLOAT,0,MPI_COMM_WORLD);

  printf("rank %d , recvbuf %d \n",rank,recvbuf);

  MPI_Finalize();
}