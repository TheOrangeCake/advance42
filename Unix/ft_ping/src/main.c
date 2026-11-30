/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:21 by hoannguy          #+#    #+#             */
/*   Updated: 2026/11/30 13:23:02 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

static void init(t_config *config) {
    config->destination = NULL;
    config->flag_verbose = false;
}

int main(int ac, char** av) {
    t_config    config;

    init(&config);
    parse_arg(ac, av, &config);

    if (config.destination)
        printf("%s\n", config.destination);

    return 0;
}
