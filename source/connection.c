/* source/connection.c - Teste de conexao com o Sunshine.
   Proximo passo: ligar com third_party/limelight-common-c
   (LiStartConnection) depois do pareamento (PIN). */
#include <string.h>
#include <lwip/sockets.h>
#include "connection.h"

#define SUNSHINE_HTTP_PORT 47989

int pcbox_connect(const char *host)
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return -1;

    struct sockaddr_in a;
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons(SUNSHINE_HTTP_PORT);
    a.sin_addr.s_addr = inet_addr(host);

    int r = connect(s, (struct sockaddr *)&a, sizeof(a));
    close(s);
    return r == 0 ? 0 : -1;
}
