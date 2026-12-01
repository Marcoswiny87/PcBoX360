/* source/serverinfo.c - GET /serverinfo no Sunshine (lwIP nativo, sem criptografia).
   Primeiro passo real do protocolo: ainda NAO faz pareamento nem video. */
#include <stdio.h>
#include <string.h>
#include <lwip/tcp.h>
#include <lwip/pbuf.h>
#include <lwip/ip_addr.h>
#include <network/network.h>
#include <time/time.h>
#include "serverinfo.h"

#define HTTP_PORT  47989
#define TIMEOUT_MS 5000
#define BUF_SIZE   4096

static char buf[BUF_SIZE];
static int  buf_len;
static volatile int state; /* 0 esperando, 1 terminou, -1 erro (pcb ja liberado) */
static const char *req_host;

static err_t on_recv(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err)
{
    (void)arg; (void)err;
    if (!p) { state = 1; return ERR_OK; } /* servidor fechou: resposta completa */

    int n = p->tot_len;
    if (n > BUF_SIZE - 1 - buf_len) n = BUF_SIZE - 1 - buf_len;
    if (n > 0) {
        pbuf_copy_partial(p, buf + buf_len, n, 0);
        buf_len += n;
        buf[buf_len] = 0;
    }
    tcp_recved(pcb, p->tot_len);
    pbuf_free(p);
    return ERR_OK;
}

static err_t on_connected(void *arg, struct tcp_pcb *pcb, err_t err)
{
    (void)arg;
    if (err != ERR_OK) { state = -1; return err; }

    char req[256];
    int n = snprintf(req, sizeof(req),
        "GET /serverinfo?uniqueid=0123456789ABCDEF"
        "&uuid=11111111-2222-3333-4444-555555555555 HTTP/1.1\r\n"
        "Host: %s:%d\r\nConnection: close\r\n\r\n", req_host, HTTP_PORT);
    tcp_write(pcb, req, n, TCP_WRITE_FLAG_COPY);
    tcp_output(pcb);
    return ERR_OK;
}

static void on_error(void *arg, err_t err)
{
    (void)arg; (void)err;
    state = -1;
}

/* Copia o texto entre <tag> e </tag>. Retorna 1 se achou. */
static int get_tag(const char *xml, const char *tag, char *out, int out_len)
{
    char open[40], close[40];
    snprintf(open, sizeof(open), "<%s>", tag);
    snprintf(close, sizeof(close), "</%s>", tag);

    const char *a = strstr(xml, open);
    if (!a) return 0;
    a += strlen(open);
    const char *b = strstr(a, close);
    if (!b) return 0;

    int n = (int)(b - a);
    if (n > out_len - 1) n = out_len - 1;
    memcpy(out, a, n);
    out[n] = 0;
    return 1;
}

int pcbox_serverinfo(const char *host, char *name, int name_len, int *paired)
{
    unsigned int b[4];
    if (sscanf(host, "%u.%u.%u.%u", &b[0], &b[1], &b[2], &b[3]) != 4)
        return -1;

    ip_addr_t ip;
    IP4_ADDR(&ip, b[0], b[1], b[2], b[3]);

    req_host = host;
    buf_len = 0;
    buf[0] = 0;
    state = 0;

    struct tcp_pcb *pcb = tcp_new();
    if (!pcb) return -1;

    tcp_err(pcb, on_error);
    tcp_recv(pcb, on_recv);
    if (tcp_connect(pcb, &ip, HTTP_PORT, on_connected) != ERR_OK) {
        tcp_abort(pcb);
        return -1;
    }

    for (int t = 0; t < TIMEOUT_MS && state == 0; t += 10) {
        network_poll();
        mdelay(10);
    }

    if (state == 0) { tcp_abort(pcb); } /* tempo esgotado */
    else if (state == 1) { tcp_close(pcb); }
    if (state != 1 && buf_len == 0) return -1;

    /* Le a resposta (XML) */
    const char *xml = strstr(buf, "<root");
    if (!xml) return -1;

    char tmp[16];
    name[0] = 0;
    if (!get_tag(xml, "hostname", name, name_len))
        snprintf(name, name_len, "SUNSHINE");
    *paired = (get_tag(xml, "PairStatus", tmp, sizeof(tmp)) && tmp[0] == '1');
    return 0;
}
