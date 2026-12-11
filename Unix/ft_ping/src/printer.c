/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:43:45 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/11 04:47:11 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

void print_error_exit(t_config *config, char *message, int code) {
    fprintf(stderr, "ft_ping: %s\n", message);
    cleanup(config);
    exit(code);
}

void print_start(t_config *config) {
    printf("PING %s (%s): %zu data bytes\n", config->destination, config->ip, config->payload_size);
}

void print_stats(t_stats *stats) {
    if (stats->has_time) {
        printf(
            "%zu bytes from %s: icmp_seq=%zu ttl=%d time=%.3f ms\n",
            stats->bytes,
            stats->ip,
            stats->sequence,
            stats->ttl,
            stats->time
        );
    } else {
        printf(
            "%zu bytes from %s: icmp_seq=%zu ttl=%d\n",
            stats->bytes,
            stats->ip,
            stats->sequence,
            stats->ttl
        );
    }
}

void print_tally(t_config *config, t_tally *tally) {
    printf("--- %s ping statistics ---\n", config->destination);
    printf(
        "%zu packets transmitted, %zu packets received, %d%% packet loss\n",
        tally->packet_sent,
        tally->packet_received,
        tally->packet_lost
    );
    if (tally->time_sum) {
        printf(
            "round-trip min/avg/max/stddev = %.3lf/%.3lf/%.3lf/%.3lf ms\n",
            tally->time_min,
            tally->time_avg,
            tally->time_max,
            tally->time_dev
        );
    }
}
