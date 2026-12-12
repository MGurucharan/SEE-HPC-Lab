#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>
#define SIZE 16
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

int main(int argc,char*argv[])
{
  int numtasks,rank,outbuf,inbuf[4]={MPI_PROC_NULL,MPI_PROC_NULL,MPI_PROC_NULL,MPI_PROC_NULL},
  coords[2],periods[2]={0,0},reorder=0,tag=1,i,nbrs[4],dims[2]={4,4},source,dest;

  MPI_Init(&argc,&argv);

  MPI_Comm_size(MPI_COMM_WORLD,&numtasks);

  MPI_Requests req[8];
  MPI_Status stat[8];

  MPI_Comm cartcom;

  if(numtasks==SIZE)
  {
    MPI_Cart_create(MPI_COMM_WORLD,2,dims,periods,reorder,&cartcom);

    MPI_Comm_rank(cartcom,&rank);

    MPI_Cart_coord(cartcom,rank,2,coords);

    MPI_Cart_shift(cartcom,0,1,&nbrs[UP],&nbrs[DOWN]);
    MPI_Cart_shift(cartcom,1,0,&nbrs[LEFT],&nbrs[RIGHT]);

    printf("rank %d , coords %d %d , neighbours %d %d %d %d \n",rank,coords[0],coords[1],nbrs[UP],nbrs[DOWN],nbrs[LEFT],nbrs[RIGHT]);

    outbuf=rank;

    for(int i=0;i<4;i++)
    {
      dest=nbrs[i];

      source=nbrs[i];

      MPI_ISend(&outbuf,1,MPI_INT,dest,tag,MPI_COMM_WORLD,&req[i]);
      MPI_IRecv(&inbuf[i],1,MPI_INT,source,tag,MPI_COMM_WORLD,&req[i+4]);
    }

    MPI_Waitall(8,req,stat);

    printf("rank %d , inbuf %d %d %d %d \n",rank,inbuf[UP],inbuf[DOWN],inbuf[LEFT],inbuf[RIGHT]);
  }
  else
  {
    printf("Tasks not equal to %d , TERMINATING....\n"SIZE);

    MPI_Finalize();
  }
}