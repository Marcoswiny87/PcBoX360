/* source/main.c - Tela inicial: digitar o IP do PC */
#include <stdio.h>
#include <string.h>
#include <xenos/xenos.h>
#include <console/console.h>
#include <usb/usbmain.h>
#include <input/input.h>
#include <network/network.h>
#include <time/time.h>
#include <xenon_soc/xenon_power.h>
#include "input.h"
#include "connection.h"

static int ip[4] = {192, 168, 0, 100};
static int sel = 0;

static void draw(const char *msg)
{
    console_clrscr();
    printf("\n  === Pcbox360 ===\n\n");
    printf("  IP do PC (Sunshine):\n\n   ");
    for (int i = 0; i < 4; i++) {
        printf(i == sel ? "[%3d]" : " %3d ", ip[i]);
        if (i < 3) printf(".");
    }
    printf("\n\n  Esq/Dir = trocar   Cima/Baixo = valor\n");
    printf("  A = testar conexao   Start = sair\n\n  %s\n", msg);
}

int main(void)
{
    xenon_make_it_faster(XENON_SPEED_FULL);
    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    usb_init();
    usb_do_poll();
    network_init();

    struct controller_data_s old, c;
    memset(&old, 0, sizeof(old));
    draw("Pronto.");

    for (;;) {
        usb_do_poll();
        network_poll();
        if (get_controller_data(&c, 0)) {
            if (c.right && !old.right) sel = (sel + 1) % 4;
            if (c.left && !old.left) sel = (sel + 3) % 4;
            if (c.up && !old.up) ip[sel] = (ip[sel] + 1) % 256;
            if (c.down && !old.down) ip[sel] = (ip[sel] + 255) % 256;
            if (c.start && !old.start) break;
            if (c.a && !old.a) {
                char host[32];
                snprintf(host, sizeof(host), "%d.%d.%d.%d",
                         ip[0], ip[1], ip[2], ip[3]);
                draw("Conectando...");
                int r = pcbox_connect(host);
                draw(r == 0 ? "Sunshine encontrado!" : "Falhou. Confira o IP.");
            }
            input_send(&c);
            old = c;
            draw("");
        }
        mdelay(30);
    }
    return 0;
}
