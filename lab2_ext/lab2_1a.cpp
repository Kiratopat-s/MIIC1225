#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h> // for exit()
#include <sys/wait.h>   // for wait()
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/ipc.h>
struct shmareatype{
   int number;
};

int main(){
	pid_t  pid,pid2;
    int shmid;  // Share memory ID
    struct shmareatype *shmarea; // Pointer to the shared segment
    int shmsize; // share segment size

    shmsize = sizeof(struct shmareatype);
    // Allocate the shared block from OS
    shmid = shmget(IPC_PRIVATE, shmsize, 0666 | IPC_CREAT );

    // Attach the shared block to the pointer so we can use it.
    shmarea = (struct shmareatype *)shmat(shmid, NULL, 0);

    shmarea->number = 0;

	pid = fork();  //Fork a child process

        if(pid < 0){ //Fork error
		fprintf(stderr,"Fork failed.\n");
                exit(-1);
        }
        else if(pid==0){ // This is the path of child process
/////////////////// Process B //////////////////////
            while(1){
                if (shmarea->number < 0) break;
                printf("Process B : number = %d\n",shmarea->number);
                sleep(1);
            }
            shmdt(shmarea);
            exit(0);
////////////////////////////////////////////////////
        }
	else { // This is the path of parent process
        pid2=fork();
        if(pid2==0){ // This is the path of second child process
/////////////////// Process C //////////////////////
            while(1){
                if (shmarea->number < 0) break;
                printf("Process C : number * 2 = %d\n",shmarea->number * 2);
                sleep(2);
            }
            shmdt(shmarea);
            exit(0);
////////////////////////////////////////////////////
        }else{
//////////////////// Process A /////////////////////
            int input;
            while(1){
                printf("Process A - Enter an integer (negative to exit): ");
                scanf("%d", &input);
                shmarea->number = input;
                if(input < 0){
                    break;
                }
            }
////////////////////////////////////////////////////
            waitpid(pid,NULL,0);
	        waitpid(pid2,NULL,0);
	        printf("Child processes have terminated\n");

            shmdt(shmarea);
            shmctl(shmid, IPC_RMID, NULL);
            exit(0);
        }
    }
    return 0;
}
