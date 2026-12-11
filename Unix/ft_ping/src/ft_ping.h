/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ping.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:32 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/11 05:23:53 by hoannguy         ###   ########.fr       */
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
#include <signal.h>
#include <unistd.h>
#include <float.h>
#include <math.h>

#define EXIT_USAGE 64
#define KEY_USAGE 256

#define TIMEOUT_S 2
#define TIMEOUT_US 0
#define INTERVAL_S 1
#define INTERVAL_US 0

#define SIG_RECEIVE 0
#define SIG_SEND 1
#define SIG_INTERRUPT 2

#define ICMP_TYPE 8
#define ICMP_SUBCODE 0
#define PAYLOAD_SIZE 56
#define PAYLOAD_MAX 65399
#define PAYLOAD_FILL 42
#define INTERVAL_MIN 0.2
#define INTERVAL_MAX 2147483.0
#define ICMP_HDR_SIZE 8

#define RECV_OK 0
#define RECV_NO_REPLY 1
#define RECV_ERROR (-1)
#define RECV_IGNORE (-2)

typedef struct s_config {
    char                *destination;
    bool                flag_verbose;
    bool                flag_help;
    struct sockaddr_in  addr;
    char                ip[INET_ADDRSTRLEN];
    int                 fd;
    u_int16_t           pid;
    size_t              payload_size;
    struct timeval      interval;
} t_config;

typedef struct s_packet {
    u_int8_t    type;
    u_int8_t    code;
    u_int16_t   checksum;
    u_int16_t   id;
    u_int16_t   sequence;
    char        payload[];
} t_packet;

typedef struct s_ip {
    u_int8_t    version_ihl;
    u_int8_t    tos;
    u_int16_t   packet_len;
    u_int32_t   id_flags_offset;
    u_int8_t    ttl;
    u_int8_t    protocol;
    u_int16_t   checksum;
    u_int32_t   src_addr;
    u_int32_t   des_addr;
} t_ip;

typedef struct  s_tally {
    size_t  packet_sent;
    size_t  packet_received;
    int     packet_lost;
    double  time_min;
    double  time_max;
    double  time_sum;
    double  time_sum_dev;
    double  time_avg;
    double  time_dev;
} t_tally;

typedef struct  s_stats {
    size_t      bytes;
    char        ip[INET_ADDRSTRLEN];
    size_t      sequence;
    u_int8_t    ttl;
    bool        has_time;
    double      time;
} t_stats;

extern volatile sig_atomic_t g_send;

int         parse_arg(int ac, char **av, t_config *config);
void        init_addrinfo(t_config *config);
void        init_socket(t_config *config);
void        init_signals(t_config *config);
void        start_timer(t_config *config);
void        send_package(t_config *config, t_packet *packet);
int         receive_package(t_config *config, t_stats *stats);
void        update_tally(t_tally *tally, t_stats *stats);
void        calculate_tally(t_tally *tally);

t_packet    *build_packet(t_config *config, size_t sequence);
u_int16_t   build_checksum(void *packet, size_t len);

void        print_error_exit(t_config *config, char *message, int code);
void        print_start(t_config *config);
void        print_stats(t_stats *stats);
void        print_tally(t_config *config, t_tally *tally);
void        cleanup(t_config *config);

#endif
