#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
//including libraries needed


int main()
{
	pid_t p0,p1,p2,p3;						//declaring pid_t variables that will contain the returned pids from fork()
	pid_t pn[11], cpid;						//declaring pid_t variables that will contain the returned pids from fork() for P2's children and their pids for P2 to get and print (cpid)
	int finished=0;							//declaring int variable to count how many children of P2 have finished
	int status;								//declaring int variable to get exit codes from children when their parent waits
	int retval;								//declaring an int variable to get input from user
	char *phrase="hello from your child";	//declaring a fixed phrase that will be given to P1 from P3
	int fd[2], bytesread;					//declaring int table and int variable so that P3 and P1 can communicate through pipes
	char message[100];						//declaring char table to save the phrase
	int children;							//declaring an int variable to get input from user on how many children P2 will have
	int i;									//declaring a help variable to count and use in for loops

	pipe(fd);								//creating the pipe for P1 and P3 to communicate a message

	if ((p0=fork())==0) {					//fork to create P0 and if the returned is 0. If it is the child P0
		if ((p1=fork())==0) {				//fork again to create P1 and if the returned is 0. If it is the child P1
			printf("I'm the child P1. PID=%d, PPID=%d.\n", getpid(), getppid());		//Prints P1's pid and it's parent's pid
			if ((p3=fork())==0){			//fork to create P3 and if the returned is 0. If it is the child P3
				printf("I'm the child P3. PID=%d, PPID=%d.\n", getpid(), getppid());	//Prints P3's pid and it's parent's pid
				close(fd[0]);				//P3 wants to write to P1 so it closes the read end.
				write (fd[1],phrase,strlen(phrase)+1);		//P3 writes the message to fd[1]. The write end and adds one character "\0"
				close(fd[1]);								//P3 closes the write end when it's done
				exit(0);									//P3 exits
			}
			if (p3!=0) {					//if it is P3's parent. P1
				printf("P1: I have a child P3 with PID %d.\n", p3);		//P1 prints it's child's pid
				printf("P1: I will now wait for my child P3 to finish\n");
				wait(&status);				//P1 waits for P3 to finish
				close(fd[1]);				//when P3 is finished P1 closes the write end on the pipe
				bytesread=read(fd[0],message,100);		//P1 reads P3's message and saves how may bytes it read in "bytesread" variable
				printf("P1: Read %d bytes from P3:%s\n", bytesread, message);		//P1 prints the message
				close(fd[0]);				//P1 closes the read end after it is done
				printf("P1: Enter an exit value (0 to 255): \n");		//P1 asks the user to enter a variable from 0 to 255
				scanf(" %d", &retval);									//P1 takes user's input
				while(retval<0 || retval>255) {							//P1 checks if input is valid
					printf("P1: Enter an exit value (0 to 255): \n");
					scanf(" %d", &retval);
				}
				printf("P1: Goodbye!\n"); 
            			exit(retval);									//P1 exits with the code the user entered
			}
		}
		else if (p1!=0){					//If it is P1's parent. P0
			printf("I'm the parent P0.PID=%d, PPID=%d.\n", getpid(), getppid());	//Prints P0's pid and it's parent's pid
			printf("I have a child P1 with PID %d.\n", p1);							//P0 prints it's child's pid
			printf("I will now wait for my child P1 to finish\n");
			wait(&status);					//P0 waits for it's child to finish
			printf("P0: P1's exit code is: %d\n", status >> 8);			//P0 prints P1's exit code. To print it correctly it needs to slide it 8 bytes to the right. (division)
		}
		if ((p2=fork())==0) {				//P0 forks to create P2 child and if the returned is 0. If it is the child P2
			printf("I'm the child P2. PID=%d, PPID=%d.\n", getpid(), getppid());	//Prints P2's pid and it's parent's pid
			printf("Enter how many children you want (0-10): \n");
            scanf(" %d", &children);		//P2 takes input from user as to how many forks will take place. Here it is from 0 to 10
            while(children<0 || children>10) {		//Checks input
				printf("Enter how many children you want (0-10): \n");
				scanf(" %d", &children);
			}
			printf("I will now wait for at least two of my children to finish\n");
			for (i=0; i<children; ++i) {
				pn[i]=-1;			//Fills table with -1 because fork hasn't happend yet so that the table doesn't contain garbage
			}
			for (i=0; i<children; ++i) {
				pn[i]=fork();		//Forks and creates children according to user input
				if (pn[i]==0) {		//if it is the child just created
					printf("I am the child #%d\n", i);
					printf("My PID is %d and my PPID is %d.\n", getpid(), getppid());		//Prints it's pid and it's parents pid
					exit(0);		//each child exits after that
				}
			}
			for (i=0; i<children; ++i) {
				if (pn[i]>0) {		//if it is the parent P2 of those children
					if (children>1) {		//If the user decided to create 2 or more children
						while(finished<2) {		//As long as 2 or more children haven't finished
							cpid=wait(NULL);	//P2 waits. When a child finishes it returns it's pid to P2
							printf("P2: My child finished. It's PID is: %d\n", cpid);	//P2 prints it's child's pid
							finished++;			//variable "finished" is increased every time a child finishes and it's pid is printed
						}
					}
					else if (children==1) {		//If user decided to create only 1 child
						cpid=wait(NULL);		//P2 waits. When the child finishes it returns it's pid to P2
						printf("P2: My child finished. It's PID is: %d\n", cpid);		//P2 prints it's child's pid
					}
				}
			}
			sleep(1);			//P2 can finish before all it's children do. if that happens dome children will be adopted by another process and have a different ppid. In order to avoid that we make P2 slower by making it sleep for one second
		}
		else if (p2!=0) {		//If it is P2's parent. P0
			wait(&status);		//P0 waits for P2 to exit. This happens due to scanf getting ignored and we don't want that
			execlp("cat","cat","-n","erg1_ask2.c", NULL);	//P0 prints the program's code
			printf("P0: Goodbye!\n");
			exit(0);			//P0 exits
		}
	}
	else if(p0!=0) {			//If it is P0's parent
		wait(&status);			//P0's parent waits for P0 to exit. This happens due to scanf getting ignored and we don't want that
	}
}