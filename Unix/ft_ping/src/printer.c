/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:43:45 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/03 04:42:11 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

void print_error_exit(t_config *config, char *message, int code) {
    fprintf(stderr, "ft_ping: %s\n", message);
    cleanup(config);
    exit(code);
}
