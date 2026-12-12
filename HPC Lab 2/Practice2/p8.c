#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>

int main(int argc,char**argv)
{
  int size,rank;
  
  MPI_Init(&argc,&argv);

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  MPI_Comm_size(MPI_COMM_WORLD,&size);

  float recvbuf,sendbuf[100];

  if(rank==0)
  {
    int i;
    printf("Before scatter , sendbuf of rank 0 : ");

    for(int i=0;i<size;i++)
    {
      srand(i);
      sendbuf[i]=(float)(rand()%1000)/10;
      printf("sendbuf[%d] = %.1f\n",i,sendbuf[i]);
    }
    printf("After scatter : \n");
  }

  MPI_Scatter(sendbuf,1,MPI_FLOAT,&recvbuf,1,MPI_FLOAT,0,MPI_COMM_WORLD);

  printf("Rank %d received %d \n",rank,recvbuf);

  MPI_Finalize();

}