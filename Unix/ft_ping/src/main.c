/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:25:21 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/11 04:22:40 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

volatile sig_atomic_t g_send;

static void init_config(t_config *config) {
    config->destination = NULL;
    config->flag_verbose = false;
    config->flag_help = false;
    memset(&config->addr, 0, sizeof(config->addr));
    config->ip[0] = '\0';
    config->fd = -1;
    config->pid = htons(getpid() & 0xFFFF);
    config->payload_size = PAYLOAD_SIZE;
    config->interval.tv_sec = INTERVAL_S;
    config->interval.tv_usec = INTERVAL_US;
}

static void init_tally(t_tally *tally) {
    tally->packet_sent = 0;
    tally->packet_received = 0;
    tally->packet_lost = 0;
    tally->time_min = DBL_MAX;
    tally->time_max = 0;
    tally->time_sum = 0;
    tally->time_sum_dev = 0;
    tally->time_avg = 0;
    tally->time_dev = 0;
}

int main(int ac, char** av) {
    t_config    config;
    t_packet    *packet;
    t_tally     tally;
    t_stats     stats;
    size_t      sequence;
    int         status;

    init_config(&config);

    if ((status = parse_arg(ac, av, &config))) {
        if (config.flag_help) {
            return 0;
        }
        if (status == EXIT_FAILURE) {
            return EXIT_FAILURE;
        }
        return EXIT_USAGE;
    }

    init_addrinfo(&config);
    init_socket(&config);
    init_signals(&config);
    init_tally(&tally);

    print_start(&config);
    start_timer(&config);
    sequence = 0;
    while (true) {
        if (g_send == SIG_INTERRUPT) {
            break;
        }
        if (g_send) {
            g_send = SIG_RECEIVE;
            packet = build_packet(&config, sequence);
            send_package(&config, packet);
            free(packet);
            tally.packet_sent++;
            sequence++;
        }

        if (receive_package(&config, &stats) == RECV_OK) {    
            print_stats(&stats);
            tally.packet_received++;
            if (stats.has_time) {
                if (stats.time < tally.time_min) {
                    tally.time_min = stats.time;
                }
                if (stats.time > tally.time_max) {
                    tally.time_max = stats.time;
                }
                tally.time_sum += stats.time;
            }
        }
    }

    calculate_tally(&tally);
    print_tally(&config, &tally);
    cleanup(&config);
    return 0;
}
