/* source/main.c - Interface grafica do Pcbox360 (estilo dashboard) */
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
#include "serverinfo.h"

/* Funcoes de desenho que o libxenon ja tem (apelidos para nao
   depender de como o console.h as declara). */
extern void gfx_pset(int x, int y, unsigned char r, unsigned char g,
                     unsigned char b) __asm__("console_pset");
extern void gfx_dims(unsigned int *w, unsigned int *h)
    __asm__("console_get_dimensions");

/* Cores 0xRRGGBB */
#define C_TEXT   0xFFFFFF
#define C_DIM    0x8FA3BF
#define C_LIME   0x9BF00B
#define C_GREEN  0x107C10
#define C_ORANGE 0xFFB020
#define C_CARD   0x172338
#define C_BOX    0x0F1828
#define C_LINE   0x34486C
#define C_BTN    0x1E2D47
#define C_BAR    0x0E1A2B

static int W = 1280, H = 720;
static int S = 4;   /* escala base */
static int SS = 3;  /* escala de textos pequenos */
static int TS = 6;  /* escala do titulo */
static int T = 2;   /* espessura das bordas */

/* ---------- desenho basico ---------- */
static void pix(int x, int y, int c)
{
    if (x < 0 || y < 0 || x >= W || y >= H) return;
    gfx_pset(x, y, (c >> 16) & 255, (c >> 8) & 255, c & 255);
}

static void rect(int x, int y, int w, int h, int c)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
            pix(x + i, y + j, c);
}

static void frame(int x, int y, int w, int h, int t, int c)
{
    rect(x, y, w, t, c);
    rect(x, y + h - t, w, t, c);
    rect(x, y, t, h, c);
    rect(x + w - t, y, t, h, c);
}

/* ---------- fonte 5x7 (maiusculas, numeros e alguns simbolos) ---------- */
static const char FONT_CH[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.:-!/?<>";
static const unsigned char FONT[][7] = {
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, /* 0 */
    {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, /* 1 */
    {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, /* 2 */
    {0x1F,0x02,0x04,0x02,0x01,0x11,0x0E}, /* 3 */
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, /* 4 */
    {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, /* 5 */
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, /* 6 */
    {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, /* 7 */
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, /* 8 */
    {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, /* 9 */
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, /* A */
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* B */
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, /* C */
    {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, /* D */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, /* E */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* F */
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, /* G */
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* H */
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, /* I */
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, /* J */
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* K */
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* L */
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, /* M */
    {0x11,0x11,0x19,0x15,0x13,0x11,0x11}, /* N */
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, /* O */
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* P */
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, /* Q */
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* R */
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, /* S */
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* T */
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, /* U */
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* V */
    {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, /* W */
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* X */
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, /* Y */
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* Z */
    {0x00,0x00,0x00,0x00,0x00,0x06,0x06}, /* . */
    {0x00,0x06,0x06,0x00,0x06,0x06,0x00}, /* : */
    {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, /* - */
    {0x04,0x04,0x04,0x04,0x04,0x00,0x04}, /* ! */
    {0x01,0x02,0x02,0x04,0x08,0x08,0x10}, /* / */
    {0x0E,0x11,0x01,0x02,0x04,0x00,0x04}, /* ? */
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02}, /* < */
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08}, /* > */
};
_Static_assert(sizeof(FONT) / 7 == sizeof(FONT_CH) - 1, "fonte desalinhada");

static int text_w(const char *s, int sc)
{
    int n = (int)strlen(s);
    return n ? n * 6 * sc - sc : 0;
}

static void text(int x, int y, int sc, const char *s, int c)
{
    for (; *s; s++, x += 6 * sc) {
        char ch = *s;
        if (ch >= 'a' && ch <= 'z') ch -= 32;
        const char *p = ch ? strchr(FONT_CH, ch) : 0;
        if (!p) continue; /* espaco ou simbolo desconhecido */
        const unsigned char *g = FONT[p - FONT_CH];
        for (int r = 0; r < 7; r++)
            for (int k = 0; k < 5; k++)
                if ((g[r] >> (4 - k)) & 1)
                    rect(x + k * sc, y + r * sc, sc, sc, c);
    }
}

/* ---------- estado da interface ---------- */
static int ip[4] = {192, 168, 0, 100};
static int sel = 0;      /* campo do IP selecionado */
static int row = 0;      /* 0 = IP, 1 = testar, 2 = sair */
static int editing = 0;

static void layout_init(void)
{
    unsigned int uw = 0, uh = 0;
    gfx_dims(&uw, &uh);
    if (uw >= 320 && uh >= 240) { W = (int)uw; H = (int)uh; }
    S = H / 180;
    if (S < 2) S = 2;
    SS = (S * 3) / 4;
    if (SS < 1) SS = 1;
    TS = (S * 3) / 2;
    T = S > 3 ? S / 2 : 2;
}

/* Parte fixa: fundo e barra do topo (desenhada uma vez so) */
static void draw_static(void)
{
    for (int y = 0; y < H; y++) {
        int t = y * 256 / H;
        int r = 10 + t * 8 / 256;
        int g = 16 + t * 24 / 256;
        int b = 32 + t * 40 / 256;
        rect(0, y, W, 1, (r << 16) | (g << 8) | b);
    }
    rect(0, 0, W, 13 * S, C_BAR);
    rect(0, 13 * S, W, T, C_LIME);
    text(8 * S, (13 * S - 7 * TS) / 2, TS, "PCBOX360", C_TEXT);
    text(8 * S, 17 * S, SS, "STREAMING DO PC PARA O XBOX 360", C_DIM);
}

static void button(int x, int y, int w, int h, const char *label, int focus)
{
    rect(x, y, w, h, focus ? C_GREEN : C_BTN);
    frame(x, y, w, h, T, focus ? C_LIME : C_LINE);
    text(x + (w - text_w(label, S)) / 2, y + (h - 7 * S) / 2, S, label, C_TEXT);
}

/* st: 0 cinza, 1 amarelo (trabalhando), 2 verde (ok), 3 vermelho (erro) */
static void draw_ui(const char *msg, int st)
{
    /* cartao do IP */
    int cx = 8 * S, cy = 26 * S, cw = W - 16 * S, ch = 40 * S;
    rect(cx, cy, cw, ch, C_CARD);
    frame(cx, cy, cw, ch, T, row == 0 ? C_LIME : C_LINE);
    text(cx + 6 * S, cy + 3 * S, SS, "IP DO PC (SUNSHINE)", C_DIM);

    for (int i = 0; i < 4; i++) {
        int bx = cx + 6 * S + i * 32 * S, by = cy + 12 * S;
        int bw = 24 * S, bh = 14 * S;
        int on = (row == 0 && sel == i);
        rect(bx, by, bw, bh, C_BOX);
        frame(bx, by, bw, bh, T, on ? (editing ? C_ORANGE : C_LIME) : C_LINE);
        char n[8];
        snprintf(n, sizeof(n), "%d", ip[i]);
        text(bx + (bw - text_w(n, S)) / 2, by + (bh - 7 * S) / 2, S, n, C_TEXT);
        if (i < 3)
            text(bx + bw + (8 * S - 5 * S) / 2, by + (bh - 7 * S) / 2, S, ".", C_DIM);
    }
    text(cx + 6 * S, cy + 30 * S, SS,
         editing ? "CIMA/BAIXO: +1/-1   ESQ/DIR: +10/-10   A OU B: OK"
                 : "ESQ/DIR: CAMPO   A: EDITAR   CIMA/BAIXO: MENU", C_DIM);

    /* botoes */
    button(8 * S, 72 * S, 100 * S, 14 * S, "TESTAR CONEXAO", row == 1);
    button(8 * S, 90 * S, 100 * S, 14 * S, "SAIR", row == 2);

    /* barra de status */
    int sy = H - 20 * S, sh = 16 * S;
    rect(0, sy, W, sh, C_BAR);
    rect(0, sy, W, T / 2 ? T / 2 : 1, C_LINE);
    int col = st == 1 ? 0xFFC83D : st == 2 ? C_LIME : st == 3 ? 0xFF4D4D : 0x6B7C99;
    rect(8 * S, sy + (sh - 6 * S) / 2, 6 * S, 6 * S, col);
    text(18 * S, sy + (sh - 7 * SS) / 2, SS, msg, C_TEXT);
    const char *hint = "START: SAIR";
    text(W - 8 * S - text_w(hint, SS), sy + (sh - 7 * SS) / 2, SS, hint, C_DIM);
}

static int net_ready = 0; /* 1 depois do network_init() */

#define PRESS(f) (c.f && !old.f)

static int ui_main(void)
{
    xenon_make_it_faster(XENON_SPEED_FULL);
    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    printf("[1] VIDEO OK\n");
    usb_init();
    usb_do_poll();
    printf("[2] CONTROLE OK\n");
    /* A rede so inicia quando voce testar a conexao (mais abaixo). */

    layout_init();
    printf("[3] TELA %dx%d - DESENHANDO...\n", W, H);
    draw_static();

    static char msgbuf[64];
    const char *msg = "PRONTO. ESCOLHA O IP E TESTE A CONEXAO.";
    int st = 0;
    draw_ui(msg, st);

    struct controller_data_s old, c;
    memset(&old, 0, sizeof(old));

    for (;;) {
        usb_do_poll();
        if (net_ready) network_poll();

        if (get_controller_data(&c, 0)) {
            int dirty = 0;

            if (PRESS(start)) break;

            if (editing) {
                if (PRESS(up))    { ip[sel] = (ip[sel] + 1) % 256; dirty = 1; }
                if (PRESS(down))  { ip[sel] = (ip[sel] + 255) % 256; dirty = 1; }
                if (PRESS(right)) { ip[sel] = (ip[sel] + 10) % 256; dirty = 1; }
                if (PRESS(left))  { ip[sel] = (ip[sel] + 246) % 256; dirty = 1; }
                if (PRESS(a) || PRESS(b)) { editing = 0; dirty = 1; }
            } else {
                if (PRESS(down) && row < 2) { row++; dirty = 1; }
                if (PRESS(up) && row > 0)   { row--; dirty = 1; }
                if (row == 0) {
                    if (PRESS(right) && sel < 3) { sel++; dirty = 1; }
                    if (PRESS(left) && sel > 0)  { sel--; dirty = 1; }
                    if (PRESS(a)) { editing = 1; dirty = 1; }
                } else if (row == 1 && PRESS(a)) {
                    char host[32];
                    snprintf(host, sizeof(host), "%d.%d.%d.%d",
                             ip[0], ip[1], ip[2], ip[3]);
                    if (!net_ready) {
                        draw_ui("INICIANDO A REDE...", 1);
                        network_init();
                        net_ready = 1;
                    }
                    draw_ui("CONECTANDO...", 1);
                    int r = pcbox_connect(host);
                    if (r == 0) {
                        char name[32];
                        int paired = 0;
                        if (pcbox_serverinfo(host, name, sizeof(name), &paired) == 0)
                            snprintf(msgbuf, sizeof(msgbuf), "%s: %s", name,
                                     paired ? "PAREADO" : "AINDA NAO PAREADO");
                        else
                            snprintf(msgbuf, sizeof(msgbuf),
                                     "SUNSHINE ENCONTRADO (SEM DETALHES).");
                        msg = msgbuf;
                    } else {
                        msg = "FALHOU. CONFIRA O IP E O SUNSHINE.";
                    }
                    st = r == 0 ? 2 : 3;
                    dirty = 1;
                } else if (row == 2 && PRESS(a)) {
                    break;
                }
            }

            input_send(&c);
            old = c;
            if (dirty) draw_ui(msg, st);
        }
        mdelay(30);
    }
    return 0;
}

/* ---------- MODO SEGURO: so texto, no estilo da versao 1 ---------- */
static void safe_draw(const char *msg)
{
    console_clrscr();
    printf("\n  === PCBOX360 (MODO SEGURO) ===\n\n  IP DO PC:  ");
    for (int i = 0; i < 4; i++) {
        printf(i == sel ? "[%d]" : " %d ", ip[i]);
        if (i < 3) printf(".");
    }
    printf("\n\n  ESQ/DIR = CAMPO   CIMA/BAIXO = VALOR\n");
    printf("  A = TESTAR   START = SAIR\n\n  %s\n", msg);
}

static int safe_main(void)
{
    xenon_make_it_faster(XENON_SPEED_FULL);
    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    usb_init();
    usb_do_poll();

    static char msgbuf[64];
    const char *msg = "PRONTO.";
    safe_draw(msg);

    struct controller_data_s old, c;
    memset(&old, 0, sizeof(old));

    for (;;) {
        usb_do_poll();
        if (net_ready) network_poll();

        if (get_controller_data(&c, 0)) {
            if (PRESS(start)) break;
            if (PRESS(right) && sel < 3) sel++;
            if (PRESS(left) && sel > 0) sel--;
            if (PRESS(up)) ip[sel] = (ip[sel] + 1) % 256;
            if (PRESS(down)) ip[sel] = (ip[sel] + 255) % 256;
            if (PRESS(a)) {
                char host[32];
                snprintf(host, sizeof(host), "%d.%d.%d.%d",
                         ip[0], ip[1], ip[2], ip[3]);
                if (!net_ready) {
                    safe_draw("INICIANDO A REDE...");
                    network_init();
                    net_ready = 1;
                }
                safe_draw("CONECTANDO...");
                if (pcbox_connect(host) == 0) {
                    char name[32];
                    int paired = 0;
                    if (pcbox_serverinfo(host, name, sizeof(name), &paired) == 0)
                        snprintf(msgbuf, sizeof(msgbuf), "%s: %s", name,
                                 paired ? "PAREADO" : "AINDA NAO PAREADO");
                    else
                        snprintf(msgbuf, sizeof(msgbuf), "SUNSHINE ENCONTRADO.");
                    msg = msgbuf;
                } else {
                    msg = "FALHOU. CONFIRA O IP E O SUNSHINE.";
                }
            }
            input_send(&c);
            old = c;
            safe_draw(msg);
        }
        mdelay(30);
    }
    return 0;
}

/* PCBOX_SAFE e definido so no pcbox360-seguro.elf32 (veja o Makefile) */
#ifdef PCBOX_SAFE
# define SAFE_BUILD 1
#else
# define SAFE_BUILD 0
#endif

int main(void)
{
    return SAFE_BUILD ? safe_main() : ui_main();
}
