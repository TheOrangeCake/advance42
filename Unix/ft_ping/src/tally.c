/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tally.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 04:48:10 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/11 05:24:22 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

void update_tally(t_tally *tally, t_stats *stats) {
    tally->packet_received++;
    if (stats->has_time) {
        if (stats->time < tally->time_min) {
            tally->time_min = stats->time;
        }
        if (stats->time > tally->time_max) {
            tally->time_max = stats->time;
        }
        tally->time_sum += stats->time;
        tally->time_sum_dev += stats->time * stats->time;
    }
}

void calculate_tally(t_tally *tally) {
    double  variance;

    variance = 0;
    tally->packet_lost = (tally->packet_sent - tally->packet_received) * 100 / tally->packet_sent;
    if (!tally->time_sum) {
        return;
    }
    if (tally->packet_received) {
        tally->time_avg = tally->time_sum / tally->packet_received;
        variance = tally->time_sum_dev / tally->packet_received - tally->time_avg * tally->time_avg;
        if (variance < 0) {
            variance = 0;
        }
        tally->time_dev = sqrt(variance);
    }
}
