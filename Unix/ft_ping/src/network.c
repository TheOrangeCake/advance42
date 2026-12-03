/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   network.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:56:07 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/03 04:44:59 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

void init_addrinfo(t_config *config) {
    struct addrinfo hint;
    struct addrinfo *result;
    int             code;

    memset(&hint, 0, sizeof(struct addrinfo));
    hint.ai_family = AF_INET;
    hint.ai_socktype = SOCK_RAW;
    hint.ai_protocol = IPPROTO_ICMP;

    code = getaddrinfo(config->destination, NULL, &hint, &result);
    if (code) {
        print_error_exit(config, "unknown host", 1);
    }

    config->addr = *(struct sockaddr_in *)result->ai_addr;
    freeaddrinfo(result);

    if (!inet_ntop(AF_INET, &config->addr.sin_addr, config->ip, sizeof(config->ip))) {
        print_error_exit(config, strerror(errno), 1);
    }
}

void init_socket(t_config *config) {
    struct timeval  timeout;

    if ((config->fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) == -1) {
        print_error_exit(config, strerror(errno), 1);
    }

    timeout.tv_sec = TIMEOUT_S;
    timeout.tv_usec = TIMEOUT_US;
    if ((setsockopt(config->fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout)) < 0) {
        print_error_exit(config, strerror(errno), 1);
    }
}
