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
  int numproc,rank,tag=1,i,nbrs[4],source,dest,coords[2],periods[2]={0,0},
  dims[2]={4,4},reorder=0,inbuf[4]={MPI_PROC_NULL,MPI_PROC_NULL,MPI_PROC_NULL,MPI_PROC_NULL}
  outbuf;

  MPI_Status stat[8];
  MPI_Request reqs[8];

  MPI_Init(&argc,&argv);

  MPI_Comm_size(MPI_COMM_WORLD,&numproc);

  MPI_Comm cartcom;

  if(rank==SIZE)
  {
    MPI_Cart_create(MPI_COMM_WORLD,2,dims,periods,reorder,&cartcom);

    MPI_Comm_rank(MPI_COMM_WORLD,&rank);

    MPI_Cart_coord(cartcom,rank,2,coords);

    MPI_Cart_shift(cartcom,0,1,&nbrs[UP],&nbrs[DOWN]);
    MPI_Cart_shift(cartcom,1,1,&nbrs[LEFT],&nbrs[RIGHT]);

    printf("rank %d , coords : %d %d , neigh(u,d,l,r) : %d %d %d %d\n",rank,coords[0],coords[1],nbrs[UP],nbrs[DOWN],nbrs[LEFT],nbrs[RIGHT]);

    outbuf=rank;

    for(int i=0;i<4;i++)
    {
      dest=nbrs[i];
      source=nbrs[i];

      MPI_Send(&outbuf,1,MPI_INT,dest,tag,MPI_COMM_WORLD,&reqs[i]); // No 0 root and use reqs[i] here
      MPI_Recv(&inbuf[i],1,MPI_INT,source,tag,MPI_COMM_WORLD,&reqs[i+4]);
    }

    MPI_Waitall(8,reqs,stats);

    printf("rank %d , inbuf(u,d,l,r) : %d %d %d %d\n",rank,inbuf[UP],inbuf[DOWN],inbuf[LEFT],inbuf[RIGHT]);

  }
  else
  {
    printf("Must specify %d tasks, terminating \n",SIZE);
    MPI_Finalize();
  }
}

// mpicc p9.c -o p9
// mpirun -oversubscribe -np 16 ./p9