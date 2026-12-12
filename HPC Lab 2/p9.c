#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>

#define SIZE 16
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

int main(int agrc,char*argv[])
{
  int numtasks,source,dest,reorder=0,tag=1,i,periods[2]={0,0},dims[2]={4,4},
  inbuf[4]={MPI_PROC_NULL,MPI_PROC_NULL,MPI_PROC_NULL,MPI_PROC_NULL},outbuf,rank,coords[2],nbrs[4];

  MPI_Requests reqs[8];

  MPI_Status stats[8];

  MPI_Init(&argc,&argv);

  MPI_Comm_size(MPI_COMM_WORLD,&numtasks);

  MPI_Comm cartcom;

  if(numtasks==SIZE)
  {
    MPI_Cart_create(MPI_COMM_WORLD,2,dims,periods,reorder,&cartcom);

    MPI_Comm_rank(cartcom,&rank);

    MPI_Cart_coord(cartcom,rank,2,coords);

    MPI_Cart_shift(cartcom,0,1,&nbrs[UP],&nbrs[DOWN]);
    MPI_Cart_shift(cartcom,1,1,&nbrs[LEFT],&nbrs[RIGHT]);

    printf("rank %d , coords : %d %d , neighbors(u,l,d,r) : %d %d %d %d\n",rank,coords[0],coords[1],nbrs[UP],nbrs[DOWN],nbrs[LEFT],nbrs[RIGHT]);

    outbuf=rank;

    for(int i=0;i<4;i++)
    {
      dest=nbrs[i];

      sour=nbrs[i];

      MPI_Isend(&outbuf,1,MPI_INT,dest,tag,MPI_COMM_WORLD,&reqs[i]);
      MPI_Irecv(&inbuf[i],1,MPI_INT,source,tag,MPI_COMM_WORLD,&reqs[i+4]);

    }

    MPI_Waitall(8,reqs,stats);

    printf("rank %d , inbuf(u,l,d,r) : %d %d %d %d\n",rank,inbuf[UP],inbuf[DOWN],inbuf[LEFT],inbuf[RIGHT]);
  }
  else
  {
    printf("Must specify %d tasks , Terminating...\n",SIZE);

    MPI_Finalize();
  }
}
