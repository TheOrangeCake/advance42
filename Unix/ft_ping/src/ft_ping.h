/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ping.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:32 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/03 04:43:25 by hoannguy         ###   ########.fr       */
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
#include <arpa/inet.h>
#include <sys/time.h>
#include <unistd.h>

#define EXIT_USAGE 64
#define KEY_USAGE 256

#define TIMEOUT_S 2
#define TIMEOUT_US 0

typedef struct s_config {
    char                *destination;
    bool                flag_verbose;
    bool                flag_help;
    struct sockaddr_in  addr;
    char                ip[INET_ADDRSTRLEN];
    int                 fd;
} t_config;

int     parse_arg(int ac, char **av, t_config *config);
void    init_addrinfo(t_config *config);
void    init_socket(t_config *config);

void    print_error_exit(t_config *config, char *message, int code);
void    cleanup(t_config *config);

#endif
