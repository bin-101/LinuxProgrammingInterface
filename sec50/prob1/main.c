#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/resource.h>

/*
実行結果
$ ./a.out
RLIMIT_MEMLOCK: 32768 bytes
mlock 8 pages: OK
mlock 9 pages: Cannot allocate memory
*/

void lock(void *addr,size_t len,long ps){
    printf("mlock %ld pages: ",len/ps);
    if(mlock(addr,len)==-1){
        printf("%s\n",strerror(errno));
        return;
    }
    printf("OK\n");
    munlock(addr,len);
}

int main(){
    long ps=sysconf(_SC_PAGESIZE);
    struct rlimit rl;
    if(getrlimit(RLIMIT_MEMLOCK,&rl)==-1){
        perror("getrlimit");
        exit(1);
    }
    rl.rlim_cur=8*ps; // set the soft limit to 8 pages
    if(setrlimit(RLIMIT_MEMLOCK,&rl)==-1){
        perror("setrlimit");
        exit(1);
    }
    printf("RLIMIT_MEMLOCK: %ld bytes\n",(long)rl.rlim_cur);

    void *addr=mmap(NULL,16*ps,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if(addr==MAP_FAILED){
        perror("mmap");
        exit(1);
    }
    lock(addr,8*ps,ps); // within the limit
    lock(addr,9*ps,ps); // exceeds the limit
}
