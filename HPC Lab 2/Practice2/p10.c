#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>
#include<time.h>

int main(int argc,char*argv[])
{
  int numproc,sz,rc,rank,next,prev,inmsg,count;

  MPI_Status stat;

  time_t st,et;

  MPI_Init(&argc,&argv);

  MPI_Comm_size(MPI_COMM_WORLD,&numproc);

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  sz=(numproc*2)/2;

  st=clock();

  if(rank==0)
  {
    prev=sz-1;
  }
  else
  {
    prev=rank-1;
  }

  if(rank==sz)
  {
    next=0;
  }
  else
  {
    next=rank+1;
  }

  // Blocking comms :

  if(rank%2==0 && rank<sz)
  {
    rc=MPI_Send(&rank,1,MPI_INT,next,0,MPI_COMM_WORLD,);
    rc=MPI_Recv(&inmsg,1,MPI_INT,prev,1,MPI_COMM_WORLD,&stat);
  }
  else if(rank%2==1 && rank<sz)
  {
    rc=MPI_Recv(&inmsg,1,MPI_INT,prev,0,MPI_COMM_WORLD,&stat);
    rc=MPI_Send(&rank,1,MPI_INT,next,1,MPI_COMM_WORLD);
  }

  MPI_Barrier(MPI_COMM_WORLD);

  et=clock();

  if(rank==0)
  {
    printf("The total blocking time is %.5f\n",(double)(et-st)/CLOCKS_PER_SEC);
  }

  MPI_Barrier(MPI_COMM_WORLD);

  // Non blocking comms

  MPI_Requests reqs[2];
  MPI_Status stats[2];

  st=clock();

  if(rank==0)
  {
    prev=numproc-1;
  }
  else
  {
    prev=rank-1;
  }

  if(rank==numproc)
  {
    next=0;
  }
  else
  {
    next=rank+1;
  }
  
  MPI_Recv(&inmsg,1,MPI_INT,prev,0,MPI_COMM_WORLD,&reqs[0]);
  MPI_Send(&rank,1,MPI_INT,next,0,MPI_COMM_WORLD,&reqs[1]);

  MPI_Barrier(MPI_COMM_WORLD);

  et=clock();

  if(rank==0)
  {
    printf("The total non-blocking time is %.5f\n",(double)(et-st)/CLOCKS_PER_SEC);   
  }

  MPI_Finalize();

}

// mpicc p10.c
// mpirun -np 4 ./a.out

// gcc file.c -fopenmp
// ./a.out