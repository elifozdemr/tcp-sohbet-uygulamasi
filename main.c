#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 9090

int istemci;
struct sockaddr_in adres;
char mesaj[1024];

void socketOlustur() {
    istemci= socket(AF_INET, SOCK_STREAM,0);
    if (istemci==-1) {
        perror("Socket olusturulamadi.\n");
        exit(1);
    }
}
void sunucuyuBaglan() {
    adres.sin_family = AF_INET;
    adres.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    adres.sin_port = htons(PORT);
    if (connect(istemci,(struct sockaddr*)&adres,sizeof(adres))==-1) {
        perror("Sunucuya baglanilamadi, baglanti hatasi.\n");
        exit(1);
    }
    printf("Sunucuya baglanildi.\n");
}
void sohbetEt() {
   while (1) {
       printf("Senin mesajın: ");
       if (fgets(mesaj,sizeof(mesaj),stdin)==NULL)
           break;

           mesaj[strcspn(mesaj,"\n")]='\0';
           send(istemci,mesaj,strlen(mesaj),0);
           memset(mesaj,0,sizeof(mesaj));
           if (recv(istemci,mesaj,sizeof(mesaj)-1,0)<=0)
               break;
               printf("Sunucu: %s\n",mesaj);
   }
    close(istemci);
}
int main() {
    socketOlustur();
    sunucuyuBaglan();
    sohbetEt();

    return 0;
}