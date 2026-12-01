/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ping.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:32 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/01 18:16:55 by hoannguy         ###   ########.fr       */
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

#define EXIT_USAGE 64
#define KEY_USAGE 256

typedef struct s_config {
    char                *destination;
    bool                flag_verbose;
    bool                flag_help;
    struct sockaddr_in  addr;
    char                ip[INET_ADDRSTRLEN];
} t_config;

int     parse_arg(int ac, char **av, t_config *config);
void    init_addrinfo(t_config *config);

void    print_error_exit(char *message, int code);

#endif
