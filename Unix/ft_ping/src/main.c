/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:21 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/03 04:42:41 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

static void init(t_config *config) {
    config->destination = NULL;
    config->flag_verbose = false;
    config->flag_help = false;
    memset(&config->addr, 0, sizeof(config->addr));
    config->ip[0] = '\0';
    config->fd = -1;
}

int main(int ac, char** av) {
    t_config        config;

    init(&config);

    if (parse_arg(ac, av, &config)) {
        if (config.flag_help) {
            return 0;
        }
        return EXIT_USAGE;
    }

    init_addrinfo(&config);
    init_socket(&config);

    cleanup(&config);
    return 0;
}
