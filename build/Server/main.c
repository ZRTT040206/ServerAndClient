#include<stdio.h>  
#include<string.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>  
#include<pthread.h>
//定义信息结构体
struct SockInfo{
    struct sockaddr_in addr;//客户端地址信息
    int fd;//通信的文件描述符
};
struct SockInfo infos[512];
void* working(void* arg){
    struct SockInfo* pinfo = (struct SockInfo*)arg;
    //连接成功
    char ipbuf[32];
    printf("客户端的IP：%s,port:%d\n",inet_ntop(AF_INET,&pinfo->addr.sin_addr.s_addr,ipbuf,sizeof(ipbuf)),ntohs(pinfo->addr.sin_port));
   //5.与客户端进行通信
   while(1){
    char buf[1024];
    int len = recv(pinfo->fd,buf,sizeof(buf),0);
    if(len > 0){
        printf("客户端说：%s\n",buf);
        send(pinfo->fd,buf,len,0);
        memset(buf,'\0',sizeof(buf));
    }else if(len == 0){
        printf("客户端断开连接了...\n");
        break;
    }else{
        perror("read error");
        break;
   }
   }
    close(pinfo->fd);
    pinfo->fd = -1;
    return 0;
}
int main()
{
    //1.创建用于通信的套接字
    int fd = socket(AF_INET,SOCK_STREAM,0);
    if(fd == -1){
        perror("socket error");
        return -1;
    }
    //2.绑定地址信息
    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(9999);
    saddr.sin_addr.s_addr = INADDR_ANY;
    int ret = bind(fd,(struct sockaddr*)&saddr,sizeof(saddr));
    if(ret == -1){
        perror("bind error");
        return -1;
    }
    //3.监听客户端的连接请求
    ret = listen(fd,128);
    if(ret == -1){
        perror("listen error");
        return -1;
    }
    int max = sizeof(infos)/sizeof(infos[0]);
    for(int i =0;i < max;i++){
        bzero(&infos[i],sizeof(infos[i]));
        infos[i].fd = -1;
    }
    //4.阻塞等待客户端的连接请求
    int addrlen = sizeof(struct sockaddr_in);
    while(1){
        struct SockInfo* pinfo=NULL;
        for(int i =0;i < max;i++){
            if(infos[i].fd == -1){
                pinfo = &infos[i];
                break;
            }
        }
        int cfd = accept(fd,(struct sockaddr*)&pinfo->addr,&addrlen);
        pinfo->fd = cfd;
        if(cfd == -1){
            perror("accept error");
            continue;
        }
        pthread_t tid;
        pthread_create(&tid,NULL,working,pinfo);
        pthread_detach(tid);//使用detach函数将线程分离
    //第四步之后开始进行多线程操作
    }
   close(fd);
    return 0;
}