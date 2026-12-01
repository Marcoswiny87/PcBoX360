/* source/connection.c - Teste de conexao com o Sunshine (API nativa do lwIP).
   Proximo passo: ligar com third_party/limelight-common-c
   (LiStartConnection) depois do pareamento (PIN). */
#include <stdio.h>
#include <lwip/tcp.h>
#include <lwip/ip_addr.h>
#include <network/network.h>
#include <time/time.h>
#include "connection.h"

#define SUNSHINE_HTTP_PORT 47989
#define TIMEOUT_MS 5000

/* 0 = esperando, 1 = conectou, -1 = erro (o lwIP ja liberou o pcb) */
static volatile int state;

static err_t on_connected(void *arg, struct tcp_pcb *pcb, err_t err)
{
    (void)arg; (void)pcb;
    state = (err == ERR_OK) ? 1 : -1;
    return ERR_OK;
}

static void on_error(void *arg, err_t err)
{
    (void)arg; (void)err;
    state = -1;
}

int pcbox_connect(const char *host)
{
    unsigned int b[4];
    if (sscanf(host, "%u.%u.%u.%u", &b[0], &b[1], &b[2], &b[3]) != 4)
        return -1;

    ip_addr_t ip;
    IP4_ADDR(&ip, b[0], b[1], b[2], b[3]);

    struct tcp_pcb *pcb = tcp_new();
    if (!pcb) return -1;

    state = 0;
    tcp_err(pcb, on_error);
    if (tcp_connect(pcb, &ip, SUNSHINE_HTTP_PORT, on_connected) != ERR_OK) {
        tcp_abort(pcb);
        return -1;
    }

    for (int t = 0; t < TIMEOUT_MS && state == 0; t += 10) {
        network_poll();
        mdelay(10);
    }

    if (state == 1) {
        tcp_close(pcb);
        return 0;
    }
    if (state == 0)
        tcp_abort(pcb); /* tempo esgotado */
    return -1;
}
