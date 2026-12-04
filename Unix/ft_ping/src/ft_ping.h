/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ping.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:32 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/04 17:52:03 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PING_H
#define FT_PING_H
#include <argp.h>
#include <errno.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <unistd.h>

#define EXIT_USAGE 64
#define KEY_USAGE 256

#define TIMEOUT_S 2
#define TIMEOUT_US 0

#define ICMP_TYPE 8
#define ICMP_SUBCODE 0
#define PAYLOAD_SIZE 56
#define PAYLOAD_MAX 65399
#define PAYLOAD_FILL 42

#define RECV_OK 0
#define RECV_NO_REPLY 1
#define RECV_ERROR (-1)

typedef struct s_config {
    char                *destination;
    bool                flag_verbose;
    bool                flag_help;
    struct sockaddr_in  addr;
    char                ip[INET_ADDRSTRLEN];
    int                 fd;
    u_int16_t           pid;
    size_t              payload_size;
} t_config;

typedef struct s_packet {
    u_int8_t    type;
    u_int8_t    code;
    u_int16_t   checksum;
    u_int16_t   id;
    u_int16_t   sequence;
    char        payload[];
} t_packet;

typedef struct s_iphdr {
    
} t_iphdr;

int         parse_arg(int ac, char **av, t_config *config);
void        init_addrinfo(t_config *config);
void        init_socket(t_config *config);
void        send_package(t_config *config, t_packet *packet);

t_packet    *build_packet(t_config *config, int sequence);
u_int16_t   build_checksum(void *packet, size_t len);

void        print_error_exit(t_config *config, char *message, int code);
void        cleanup(t_config *config);

#endif
