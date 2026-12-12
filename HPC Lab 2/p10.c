#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>

int main(int argc,char*argv[])
{
  //()
  int numtasks,rank,next,prev,sz,count,inmsg,rc;

  // Blocking Communcation

  // Init steps :

  MPI_Comm_size(MPI_COMM_WORLD,&numtasks);

  time_t st,et;//()
  sz=(numtasks*2)/2;//()

  MPI_Comm_rank(MPI_COMM_WORLD,&rank);

  MPI_Status status;

  MPI_Init(&argc,&argv);

  // Rank config

  //()
  st=clock();

  if(rank==sz-1)
  {
    next=0;
  }
  else
  {
    next=rank+1;
  }

  if(rank==0)
  {
    prev=sz-1;
  }
  else
  {
    prev=rank-1;
  }

  

  if(rank%2==0 && rank<sz)
  {
    //()
    rc=MPI_Send(&rank,1,MPI_INT,next,0,MPI_COMM_WORLD);

    rc=MPI_Recv(&inmsg,1,MPI_INT,prev,1,MPI_COMM_WORLD,&status);
  }

  else if(rank%2==1 && rank<sz)
  {
    rc=MPI_Recv(&inmsg,1,MPI_INT,prev,0,MPI_COMM_WORLD,&status);
    rc=MPI_Send(&rank,1,MPI_INT,next,1,MPI_COMM_WORLD);
  }

  MPI_Barrier(MPI_COMM_WORLD);

  et=clock();

  //()
  if(rank==0)
  {
    printf("The time taken by Blocking comms s/r : %lf\n",(double)(et-st)/CLOCKS_PER_SEC);
  }

  MPI_Barrier(MPI_COMM_WORLD);

  MPI_Requests req[2];
  MPI_Status stat[2];

  st=clock();

  if(rank==numtasks-1)
  {
    next=0;
  }
  else
  {
    next=rank+1;
  }

  if(rank==0)
  {
    prev=numtasks-1;
  }
  else
  {
    prev=rank-1;
  }


  MPI_Irecv(&inmsg,1,MPI_INT,prev,0,MPI_COMM_WORLD,&req[0]);
  MPI_Isend(&rank,1,MPI_INT,next,0,MPI_COMM_WORLD,&req[1]);

  MPI_Barrir(MPI_COMM_WORLD);

  et=clock();

  //()
  if(rank==0)
  {
    printf("The time taken by NonB comms s/r : %lf\n",(double)(et-st)/CLOCKS_PER_SEC);
  }


  MPI_Finalize();



}