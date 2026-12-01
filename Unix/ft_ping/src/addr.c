/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   addr.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:56:07 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/01 18:16:56 by hoannguy         ###   ########.fr       */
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
        print_error_exit("unknown host", 1);
    }

    config->addr = *(struct sockaddr_in *)result->ai_addr;
    freeaddrinfo(result);

    if (!inet_ntop(AF_INET, &config->addr.sin_addr, config->ip, sizeof(config->ip))) {
        print_error_exit(strerror(errno), 1);
    }
}
