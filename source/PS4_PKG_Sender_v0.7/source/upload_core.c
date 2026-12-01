#ifdef HOST_TEST
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#define sceNetRecv recv
#define sceNetSend send
#define SERVER_PORT 18080
#define PKG_ROOT "test-pkg"
static int get_local_ip(char *s){strcpy(s,"127.0.0.1");return 1;}
#else
#include "globals.h"
#include "net.h"
#define PKG_ROOT "/data/pkg"
#endif
#include "index.h"
#include "upload_core.h"
static volatile int busy=0;
static int send_all(int fd,const void *v,size_t n){const char *p=v;while(n){int k=sceNetSend(fd,p,n,0);if(k<=0)return -1;p+=k;n-=k;}return 0;}
static void reply(int fd,int code,const char *reason,const char *type,const void *body,size_t n){char h[256];int k=snprintf(h,sizeof(h),"HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %lu\r\nConnection: close\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nX-Frame-Options: DENY\r\n\r\n",code,reason,type,(unsigned long)n);if(k>0&&k<(int)sizeof(h)&&send_all(fd,h,k)==0)send_all(fd,body,n);}
static void msg(int fd,int code,const char *s){reply(fd,code,s,"text/plain",s,strlen(s));}
static int eqi(const char *a,const char *b){while(*a&&*b){char x=*a++,y=*b++;if(x>='A'&&x<='Z')x+=32;if(y>='A'&&y<='Z')y+=32;if(x!=y)return 0;}return *a==*b;}
static int goodname(const char *s){size_t i,n=strlen(s);if(n<5||n>124||!((s[0]>='A'&&s[0]<='Z')||(s[0]>='a'&&s[0]<='z')||(s[0]>='0'&&s[0]<='9'))||!eqi(s+n-4,".pkg"))return 0;for(i=0;i<n;i++){char c=s[i];if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'||c=='.'||c==' '))return 0;}return 1;}
static int sizeparse(const char *s,uint64_t *v){uint64_t a=0;if(!*s)return 0;while(*s){if(*s<'0'||*s>'9'||a>(UINT64_MAX-(unsigned)(*s-'0'))/10)return 0;a=a*10+(*s++-'0');}*v=a;return a>0&&a<=1099511627776ULL;}
static int write_all(int fd,const char *p,size_t n){while(n){int k=write(fd,p,n);if(k<=0)return -1;p+=k;n-=k;}return 0;}
void pkg_handle(int fd){char buf[16384],ip[16],host_expected[64],origin_expected[80];size_t used=0;char *end=0;while(used<sizeof(buf)-1){int k=sceNetRecv(fd,buf+used,sizeof(buf)-1-used,0);if(k<=0)return;used+=k;buf[used]=0;end=strstr(buf,"\r\n\r\n");if(end)break;}if(!end){msg(fd,431,"Header Too Large");return;}size_t bodyoff=(size_t)(end-buf)+4;*end=0;char *line=strstr(buf,"\r\n");if(!line){msg(fd,400,"Bad Request");return;}*line=0;char *host=0,*origin=0,*length=0,*name=0,*marker=0,*ctype=0;int invalid=0;char *cur=line+2;while(cur<end){char *next=strstr(cur,"\r\n");if(next)*next=0;char *colon=strchr(cur,':');if(!colon){invalid=1;break;}*colon=0;char *val=colon+1;while(*val==' '||*val=='\t')val++;char **dest=0;if(eqi(cur,"Host"))dest=&host;else if(eqi(cur,"Origin"))dest=&origin;else if(eqi(cur,"Content-Length"))dest=&length;else if(eqi(cur,"X-Pkg-Name"))dest=&name;else if(eqi(cur,"X-Pkg-Upload"))dest=&marker;else if(eqi(cur,"Content-Type"))dest=&ctype;else if(eqi(cur,"Transfer-Encoding")||eqi(cur,"Expect"))invalid=1;if(dest){if(*dest)invalid=1;*dest=val;}if(!next)break;cur=next+2;}
if(!get_local_ip(ip)){msg(fd,503,"Network Unavailable");return;}snprintf(host_expected,sizeof(host_expected),"%s:%d",ip,SERVER_PORT);snprintf(origin_expected,sizeof(origin_expected),"http://%s",host_expected);if(invalid||!host||strcmp(host,host_expected)){msg(fd,403,"Forbidden");return;}
if(!strcmp(buf,"GET / HTTP/1.1")){reply(fd,200,"OK","text/html; charset=utf-8",index_html,index_html_len);return;}
if(strcmp(buf,"POST /upload HTTP/1.1")){msg(fd,404,"Not Found");return;}
uint64_t total=0;if(!origin||strcmp(origin,origin_expected)||!marker||strcmp(marker,"1")||!ctype||strcmp(ctype,"application/octet-stream")){msg(fd,403,"Forbidden");return;}if(!name||!goodname(name)||!length||!sizeparse(length,&total)||used-bodyoff>total){msg(fd,400,"Bad Request");return;}
char final[256],part[256];snprintf(final,sizeof(final),"%s/%s",PKG_ROOT,name);snprintf(part,sizeof(part),"%s/.%s.part",PKG_ROOT,name);if(!__sync_bool_compare_and_swap(&busy,0,1)){msg(fd,409,"Upload Busy");return;}int status=500;const char *reason="Write Failed";int out=-1,created=0;struct stat st;mkdir(PKG_ROOT,0755);if(stat(final,&st)==0){status=409;reason="File Exists";goto done;}out=open(part,O_WRONLY|O_CREAT|O_EXCL,0600);if(out<0)goto done;created=1;uint64_t received=used-bodyoff;if(write_all(out,buf+bodyoff,(size_t)received)<0)goto done;while(received<total){size_t want=total-received>sizeof(buf)?sizeof(buf):(size_t)(total-received);int k=sceNetRecv(fd,buf,want,0);if(k<=0){status=400;reason="Incomplete Upload";goto done;}if(write_all(out,buf,k)<0)goto done;received+=k;}if(fstat(out,&st)!=0||(uint64_t)st.st_size!=total)goto done;if(close(out)!=0){out=-1;goto done;}out=-1;if(stat(final,&st)==0){status=409;reason="File Exists";goto done;}if(rename(part,final)!=0)goto done;created=0;status=201;reason="Created";
done:if(out>=0)close(out);if(created)unlink(part);__sync_lock_release(&busy);msg(fd,status,reason);}
