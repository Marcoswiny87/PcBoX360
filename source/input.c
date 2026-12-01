/* source/input.c - Converte o controle do Xbox 360 para o formato Moonlight */
#include "input.h"

/* Valores do Limelight.h (moonlight-common-c) */
#define A_FLAG 0x1000
#define B_FLAG 0x2000
#define X_FLAG 0x4000
#define Y_FLAG 0x8000
#define UP_FLAG 0x0001
#define DOWN_FLAG 0x0002
#define LEFT_FLAG 0x0004
#define RIGHT_FLAG 0x0008
#define PLAY_FLAG 0x0010
#define BACK_FLAG 0x0020
#define LS_CLK_FLAG 0x0040
#define RS_CLK_FLAG 0x0080
#define LB_FLAG 0x0100
#define RB_FLAG 0x0200

void input_send(struct controller_data_s *c)
{
    int f = 0;
    if (c->a) f |= A_FLAG;
    if (c->b) f |= B_FLAG;
    if (c->x) f |= X_FLAG;
    if (c->y) f |= Y_FLAG;
    if (c->up) f |= UP_FLAG;
    if (c->down) f |= DOWN_FLAG;
    if (c->left) f |= LEFT_FLAG;
    if (c->right) f |= RIGHT_FLAG;
    if (c->start) f |= PLAY_FLAG;
    if (c->back) f |= BACK_FLAG;
    if (c->s1_z) f |= LS_CLK_FLAG;
    if (c->s2_z) f |= RS_CLK_FLAG;
    if (c->lb) f |= LB_FLAG;
    if (c->rb) f |= RB_FLAG;

    /* TODO (quando o stream existir):
       LiSendControllerEvent(f, c->lt, c->rt,
                             c->s1_x, c->s1_y, c->s2_x, c->s2_y); */
    (void)f;
}
