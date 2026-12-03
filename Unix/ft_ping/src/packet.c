/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   packet.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 04:45:15 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/03 07:25:04 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

t_packet *build_packet(t_config *config, int sequence) {
    t_packet  *packet;
    struct timeval  current;

    if (!(packet = malloc(sizeof(t_packet)))) {
        print_error_exit(config, "malloc error", 1);
    }
    memset(packet, 0, sizeof(t_packet));

    packet->type = ICMP_TYPE;
    packet->code = ICMP_SUBCODE;
    packet->id = config->pid;
    packet->sequence = htons(sequence);

    gettimeofday(&current, NULL);
    memcpy(packet->payload, &current, sizeof(current));
    memset(packet->payload + sizeof(current), PAYLOAD_FILL,
           PAYLOAD_SIZE - sizeof(current));
    packet->payload[PAYLOAD_SIZE] = 0;
    // TODO: build checksum

    return packet;
}

