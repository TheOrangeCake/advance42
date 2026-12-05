/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   packet.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 04:45:15 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/05 16:42:31 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

u_int16_t build_checksum(void *packet, size_t len) {
    u_int16_t   *packet_bits_16;
    u_int8_t   *packet_bits_8;
    u_int32_t   sum;

    packet_bits_16 = (u_int16_t*)packet;
    sum = 0;
    for (size_t i = 0; i < len / 2; i++) {
        sum += packet_bits_16[i];
    }
    if (len % 2) {
        packet_bits_8 = (u_int8_t*)packet_bits_16;
        sum += packet_bits_8[len - 1];
    }

    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return (u_int16_t)~sum;
}

t_packet *build_packet(t_config *config, size_t sequence) {
    t_packet        *packet;
    struct timeval  current;
    size_t          total_size;

    total_size = sizeof(t_packet) + config->payload_size;
    if (!(packet = malloc(total_size))) {
        print_error_exit(config, "malloc error", 1);
    }
    memset(packet, 0, total_size);

    packet->type = ICMP_TYPE;
    packet->code = ICMP_SUBCODE;
    packet->id = config->pid;
    packet->sequence = htons(sequence);

    gettimeofday(&current, NULL);
    if (config->payload_size >= sizeof(current)) {
        memcpy(packet->payload, &current, sizeof(current));
        memset(packet->payload + sizeof(current), PAYLOAD_FILL,
                config->payload_size - sizeof(current));
    } else {
        memset(packet->payload, PAYLOAD_FILL, config->payload_size);
    }
    packet->checksum = build_checksum(packet, total_size);

    return packet;
}

