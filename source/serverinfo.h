/* source/serverinfo.h - Pergunta ao Sunshine quem ele e (HTTP, porta 47989) */
#ifndef PCBOX_SERVERINFO_H
#define PCBOX_SERVERINFO_H

/* Retorna 0 se deu certo.
   name   = nome do PC (texto)
   paired = 1 se este Xbox ja esta pareado, 0 se nao */
int pcbox_serverinfo(const char *host, char *name, int name_len, int *paired);

#endif
