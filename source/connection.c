/* source/connection.c - Teste de conexao com o Sunshine.
   Proximo passo: ligar com third_party/limelight-common-c
   (LiStartConnection) depois do pareamento (PIN). */
#include <stdio.h>
#include <string.h>
#include <lwip/inet.h>
#include <lwip/sockets.h>
#include "connection.h"

#define SUNSHINE_HTTP_PORT 47989

int pcbox_connect(const char *host)
{
    unsigned int b[4];
    if (sscanf(host, "%u.%u.%u.%u", &b[0], &b[1], &b[2], &b[3]) != 4)
        return -1;

    int s = lwip_socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return -1;

    struct sockaddr_in a;
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = lwip_htons(SUNSHINE_HTTP_PORT);
    a.sin_addr.s_addr = lwip_htonl((b[0] << 24) | (b[1] << 16) |
                                   (b[2] << 8) | b[3]);

    int r = lwip_connect(s, (struct sockaddr *)&a, sizeof(a));
    lwip_close(s);
    return r == 0 ? 0 : -1;
}
