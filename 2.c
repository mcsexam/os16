#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<signal.h>
pid_t child_pid;
void sighup_handler(int signum){
printf("Child received SIGHUP signal from parent.\n");
}
void sigint_handler(int signum){
printf("Child received SIGINT signal from parent.\n");
}
void sigquit_handler(int signum){
printf("Child received SIGQUIT signal from parent and is terminating: My DADDY
has Killed me!!!\n");
exit(0);
}
int main(){
if((child_pid=fork())==-1){
perror("fork");
return 1;
}
if(child_pid==0){
signal(SIGHUP,sighup_handler);
signal(SIGINT,sigint_handler);
signal(SIGQUIT,sigquit_handler);
while(1){
pause();
}
}else{
int seconds=0;
int max_seconds=30;
while(seconds<max_seconds){
sleep(3);
if(seconds%6==0){
kill(child_pid,SIGHUP);
}else{
kill(child_pid,SIGINT);
}
seconds+=3;
}
kill(child_pid,SIGQUIT);
wait(NULL);
}
return 0;
}