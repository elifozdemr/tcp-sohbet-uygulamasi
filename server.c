#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 9090

int sunucu;
int istemci;
struct sockaddr_in adres;
char mesaj[1024];

void socketOlustur() {
    sunucu= socket(AF_INET, SOCK_STREAM,0);
    if (sunucu==-1) {
        perror("Socket olusturulamadi.\n");
        exit(1);
    }
}
void adresBelirle() {
    adres.sin_family = AF_INET;
    adres.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    adres.sin_port = htons(PORT);
    if (bind(sunucu,(struct sockaddr*)&adres,sizeof(adres))==-1) {
        perror("Sunucuya baglanilamadi, baglanti hatasi.\n");
        exit(1);
    }
    printf("Sunucuya baglanildi.\n");
}
void dinle() {
    if (listen(sunucu, 5)==-1) {
        perror("Listen hatasi.\n");
        close(sunucu);
        exit(1);
    }
    printf("Sunucuya baglaniliyor...\n");
}
void baglantiKabulEt() {
    if ((istemci=accept(sunucu,NULL,NULL))==-1) {
        perror("Accept hatasi.\n");
        exit(1);
    }
    printf("Baglanti kabul edilid.\n");
}
void sohbetEt() {
    while (1) {
       memset(mesaj,'\0',sizeof(mesaj));
        if (recv(istemci,mesaj,sizeof(mesaj)-1,0)<=0)
            break;
            printf("İstemci: %s\n",mesaj);
            printf("Senin mesajin: \n");
            if (fgets(mesaj,sizeof(mesaj),stdin)==NULL)
                break;
                mesaj[strcspn(mesaj ,"\n")]='\0';
                send(istemci,mesaj,strlen(mesaj),0);
    }
    close(istemci);
    close(sunucu);
}
int main() {
    socketOlustur();
    adresBelirle();
    dinle();
    baglantiKabulEt();
    sohbetEt();

    return 0;
}
