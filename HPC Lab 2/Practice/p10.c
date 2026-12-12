#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>

int main(int argc,char*argv[])
{
  int numproc,count,sz,rc,next,prev,rank,inmsg; // forgot inmsg

  // Blocking Comms

  MPI_Status stat;

  time_t st,et;

  MPI_Init(&argc,&argv);
  
  sz=(numproc*2)/2;

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  MPI_Comm_size(MPI_COMM_WORLD,&sz);

  st=clock();

  if(rank==0)
  {
    prev=sz-1;
  }
  else
  {
    prev=rank-1;
  }

  if(rank==sz-1)
  {
    next=0;
  }
  else
  {
    next=rank+1;
  }

  if(rank%2==0 && rank<sz)
  {
    rc=MPI_Send(&rank,1,MPI_INT,next,0,MPI_COMM_WORLD,&stat);
    rc=MPI_Recv(&inmsg,1,MPI_INT,prev,1,MPI_COMM_WORLD,&stat);
  }
  else if(rank%2==1 && rank<sz)
  {
    rc=MPI_Recv(&inmsg,1,MPI_INT,prev,0,MPI_COMM_WORLD,&stat);
    rc=MPI_Send(&rank,1,MPI_INT,next,1,MPI_COMM_WORLD,&stat);
  }

  MPI_Barrier(MPI_COMM_WORLD);

  et=clock();

  if(rank==0)
  {
    printf("Time taken by Blocking : %lf\n",(double)(et-st)/CLOCKS_PER_SEC);
  }

  MPI_Barrier(MPI_COMM_WORLD);

  MPI_Request req[2];
  MPI_Status stat[2];

  st=clock();

  if(rank==0)
  {
    prev=numproc-1;
  }
  else
  {
    prev=rank-1;
  }

  if(rank==numproc-1)
  {
    next=0;
  }
  else
  {
    next=rank+1;
  }

  MPI_IRecv(&inmsg,1,MPI_INT,prev,0,MPI_COMM_WORLD,&req[0]);
  MPI_ISend(&rank,1,MPI_INT,next,0,MPI_COMM_WORLD,&req[1]);

  MPI_Barrier(MPI_COMM_WORLD);

  et=clock();

  if(rank==0)
  {
    printf("Time taken by Non-Blocking : %lf\n",(double)(et-st)/CLOCKS_PER_SEC);
  }

  MPI_Finalize();


}

// mpicc p10.c -o p10
// mpirun -oversubscribe -np 4 ./p10