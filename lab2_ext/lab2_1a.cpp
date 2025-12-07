#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h> // for exit()
#include <sys/wait.h>   // for wait()
#include <sys/shm.h>    // for shared memory
#include <sys/ipc.h>    // for IPC

int main(){
	pid_t  pid,pid2;
    int shmid;
    int *shared_var;
    
    shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
    if(shmid < 0){
        fprintf(stderr,"Shared memory creation failed.\n");
        exit(-1);
    }
    
    shared_var = (int *)shmat(shmid, NULL, 0);
    if(shared_var == (int *)-1){
        fprintf(stderr,"Shared memory attach failed.\n");
        exit(-1);
    }
    
    *shared_var = 0;

	pid = fork();  //Fork a child process

        if(pid < 0){ //Fork error
		fprintf(stderr,"Fork failed.\n");
                exit(-1);
        }
        else if(pid==0){ // This is the path of child process
/// Process B //////////////////////
            while(1){
                int value = *shared_var;
                printf("Process B - Value: %d\n", value);
                if(value < 0){
                    break;
                }
                sleep(1);
            }
            shmdt(shared_var);
            exit(0);
////////////////////////////////////////////////////
        }
	else { // This is the path of parent process
        pid2=fork();
        if(pid2==0){ // This is the path of second child process
/// Process C //////////////////////
            while(1){
                int value = *shared_var;
                printf("Process C - Value*2: %d\n", value*2);
                if(value < 0){
                    break;
                }
                sleep(2);
            }
            shmdt(shared_var);
            exit(0);
////////////////////////////////////////////////////
        }else{
// Process A /////////////////////
            int input;
            while(1){
                printf("Process A - Enter an integer (negative to exit): ");
                scanf("%d", &input);
                *shared_var = input;
                if(input < 0){
                    break;
                }
            }
////////////////////////////////////////////////////
            waitpid(pid,NULL,0);
	        waitpid(pid2,NULL,0);
	        printf("Child processes have terminated\n");
            
            // Cleanup shared memory
            shmdt(shared_var);
            shmctl(shmid, IPC_RMID, NULL);
            exit(0);
        }
    }
    return 0;
}
