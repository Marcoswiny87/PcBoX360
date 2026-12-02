/* port/include/pcbox_net.h
   Tipos e prototipos de sockets estilo POSIX para o libxenon.
   O lwIP do libxenon NAO tem a API de sockets, entao estes cabecalhos
   so declaram as coisas. A implementacao (em cima do lwIP) vem depois,
   em port/pcbox_sockets.c. Os cabecalhos sys/socket.h, netinet/in.h etc.
   desta pasta apenas incluem este arquivo. */
#ifndef PCBOX_NET_H
#define PCBOX_NET_H

#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/time.h>

#if defined(__has_include)
# if __has_include(<sys/select.h>)
#  include <sys/select.h>
# endif
#endif

/* ---- select(): so define se o sistema nao tiver ---- */
#ifndef FD_SETSIZE
# define FD_SETSIZE 64
typedef struct { unsigned int fds_bits[(FD_SETSIZE + 31) / 32]; } fd_set;
# define FD_ZERO(s)   do { unsigned int _i; for (_i = 0; _i < sizeof((s)->fds_bits)/sizeof(unsigned int); _i++) (s)->fds_bits[_i] = 0; } while (0)
# define FD_SET(n, s)   ((s)->fds_bits[(n) / 32] |=  (1u << ((n) % 32)))
# define FD_CLR(n, s)   ((s)->fds_bits[(n) / 32] &= ~(1u << ((n) % 32)))
# define FD_ISSET(n, s) (((s)->fds_bits[(n) / 32] >> ((n) % 32)) & 1u)
int select(int, fd_set *, fd_set *, fd_set *, struct timeval *);
#endif

/* ---- tipos ---- */
typedef unsigned int   socklen_t;
typedef unsigned short sa_family_t;
typedef uint16_t       in_port_t;
typedef uint32_t       in_addr_t;

struct sockaddr {
    sa_family_t sa_family;
    char        sa_data[14];
};

struct in_addr  { in_addr_t s_addr; };

struct in6_addr {
    union { uint8_t __u8[16]; uint16_t __u16[8]; uint32_t __u32[4]; } __u6;
};
#define s6_addr __u6.__u8

struct sockaddr_in {
    sa_family_t    sin_family;
    in_port_t      sin_port;
    struct in_addr sin_addr;
    unsigned char  sin_zero[8];
};

struct sockaddr_in6 {
    sa_family_t     sin6_family;
    in_port_t       sin6_port;
    uint32_t        sin6_flowinfo;
    struct in6_addr sin6_addr;
    uint32_t        sin6_scope_id;
};

struct sockaddr_storage {
    sa_family_t ss_family;
    char        __pad[118];
    uint64_t    __align;
};

struct addrinfo {
    int              ai_flags;
    int              ai_family;
    int              ai_socktype;
    int              ai_protocol;
    socklen_t        ai_addrlen;
    struct sockaddr *ai_addr;
    char            *ai_canonname;
    struct addrinfo *ai_next;
};

#if !defined(__iovec_defined) && !defined(_SYS_UIO_H)
# define __iovec_defined 1
struct iovec { void *iov_base; size_t iov_len; };
#endif

struct msghdr {
    void         *msg_name;
    socklen_t     msg_namelen;
    struct iovec *msg_iov;
    int           msg_iovlen;
    void         *msg_control;
    socklen_t     msg_controllen;
    int           msg_flags;
};

struct cmsghdr { socklen_t cmsg_len; int cmsg_level; int cmsg_type; };
#define CMSG_ALIGN(len)   (((len) + sizeof(size_t) - 1) & ~(sizeof(size_t) - 1))
#define CMSG_LEN(len)     (CMSG_ALIGN(sizeof(struct cmsghdr)) + (len))
#define CMSG_SPACE(len)   (CMSG_ALIGN(sizeof(struct cmsghdr)) + CMSG_ALIGN(len))
#define CMSG_DATA(c)      ((unsigned char *)((struct cmsghdr *)(c) + 1))
#define CMSG_FIRSTHDR(m)  ((m)->msg_controllen >= sizeof(struct cmsghdr) ? \
                           (struct cmsghdr *)(m)->msg_control : (struct cmsghdr *)0)
static inline struct cmsghdr *pcbox_cmsg_next(struct msghdr *m, struct cmsghdr *c)
{
    unsigned char *next = (unsigned char *)c + CMSG_ALIGN(c->cmsg_len);
    if (next + sizeof(struct cmsghdr) > (unsigned char *)m->msg_control + m->msg_controllen)
        return (struct cmsghdr *)0;
    return (struct cmsghdr *)next;
}
#define CMSG_NXTHDR(m, c) pcbox_cmsg_next((m), (c))

struct pollfd { int fd; short events; short revents; };
typedef unsigned long nfds_t;

struct linger { int l_onoff; int l_linger; };

/* ---- constantes ---- */
#define AF_UNSPEC 0
#define AF_INET   2
#define AF_INET6  10
#define PF_UNSPEC AF_UNSPEC
#define PF_INET   AF_INET
#define PF_INET6  AF_INET6

#define SOCK_STREAM 1
#define SOCK_DGRAM  2

#define IPPROTO_IP   0
#define IPPROTO_TCP  6
#define IPPROTO_UDP  17
#define IPPROTO_IPV6 41

#define SOL_SOCKET   0xfff
#define SO_REUSEADDR 0x0004
#define SO_KEEPALIVE 0x0008
#define SO_BROADCAST 0x0020
#define SO_LINGER    0x0080
#define SO_SNDBUF    0x1001
#define SO_RCVBUF    0x1002
#define SO_SNDTIMEO  0x1005
#define SO_RCVTIMEO  0x1006
#define SO_ERROR     0x1007
#define SO_TYPE      0x1008

#define TCP_NODELAY  0x01
#define TCP_KEEPALIVE 0x02

#define IP_TOS       1
#define IP_TTL       2
#define IPV6_V6ONLY  27
#define IPV6_TCLASS  67

#define MSG_PEEK     0x02
#define MSG_TRUNC    0x20
#define MSG_WAITALL  0x100
#define MSG_DONTWAIT 0x08
#define MSG_NOSIGNAL 0x4000
#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2
#define SOMAXCONN 8

#define INADDR_ANY       ((in_addr_t)0x00000000)
#define INADDR_LOOPBACK  ((in_addr_t)0x7f000001)
#define INADDR_BROADCAST ((in_addr_t)0xffffffff)
#define INADDR_NONE      ((in_addr_t)0xffffffff)
#define INET_ADDRSTRLEN  16
#define INET6_ADDRSTRLEN 46

#define AI_PASSIVE     0x01
#define AI_CANONNAME   0x02
#define AI_NUMERICHOST 0x04
#define AI_NUMERICSERV 0x400
#define AI_ADDRCONFIG  0x20
#define AI_V4MAPPED    0x08
#define EAI_FAIL    (-4)
#define EAI_NONAME  (-2)
#define NI_NUMERICHOST 1
#define NI_NUMERICSERV 2
#define NI_MAXHOST 1025
#define NI_MAXSERV 32

#define POLLIN   0x001
#define POLLPRI  0x002
#define POLLOUT  0x004
#define POLLERR  0x008
#define POLLHUP  0x010
#define POLLNVAL 0x020

#define FIONREAD 0x4004667f
#define FIONBIO  0x8004667e

/* ---- ordem dos bytes (o Xbox 360 e big-endian) ---- */
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
# define htons(x) ((uint16_t)(x))
# define ntohs(x) ((uint16_t)(x))
# define htonl(x) ((uint32_t)(x))
# define ntohl(x) ((uint32_t)(x))
#else
# define htons(x) ((uint16_t)__builtin_bswap16((uint16_t)(x)))
# define ntohs(x) ((uint16_t)__builtin_bswap16((uint16_t)(x)))
# define htonl(x) ((uint32_t)__builtin_bswap32((uint32_t)(x)))
# define ntohl(x) ((uint32_t)__builtin_bswap32((uint32_t)(x)))
#endif

extern const struct in6_addr in6addr_any;

/* ---- funcoes (implementadas depois em port/pcbox_sockets.c) ---- */
int socket(int domain, int type, int protocol);
int connect(int fd, const struct sockaddr *addr, socklen_t len);
int bind(int fd, const struct sockaddr *addr, socklen_t len);
int listen(int fd, int backlog);
int accept(int fd, struct sockaddr *addr, socklen_t *len);
ssize_t send(int fd, const void *buf, size_t len, int flags);
ssize_t recv(int fd, void *buf, size_t len, int flags);
ssize_t sendto(int fd, const void *buf, size_t len, int flags,
               const struct sockaddr *to, socklen_t tolen);
ssize_t recvfrom(int fd, void *buf, size_t len, int flags,
                 struct sockaddr *from, socklen_t *fromlen);
ssize_t sendmsg(int fd, const struct msghdr *msg, int flags);
ssize_t recvmsg(int fd, struct msghdr *msg, int flags);
int shutdown(int fd, int how);
int setsockopt(int fd, int level, int name, const void *val, socklen_t len);
int getsockopt(int fd, int level, int name, void *val, socklen_t *len);
int getsockname(int fd, struct sockaddr *addr, socklen_t *len);
int getpeername(int fd, struct sockaddr *addr, socklen_t *len);
int poll(struct pollfd *fds, nfds_t nfds, int timeout);
int ioctl(int fd, unsigned long req, ...);
int getaddrinfo(const char *node, const char *service,
                const struct addrinfo *hints, struct addrinfo **res);
void freeaddrinfo(struct addrinfo *res);
int getnameinfo(const struct sockaddr *sa, socklen_t salen, char *host,
                socklen_t hostlen, char *serv, socklen_t servlen, int flags);
const char *gai_strerror(int code);
const char *inet_ntop(int af, const void *src, char *dst, socklen_t size);
int inet_pton(int af, const char *src, void *dst);
in_addr_t inet_addr(const char *cp);
char *inet_ntoa(struct in_addr in);

#endif
