/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   network.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:56:07 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/11 04:23:16 by hoannguy         ###   ########.fr       */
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

void send_package(t_config *config, t_packet *packet) {
    size_t      packet_size;
    ssize_t     sent;

    packet_size = sizeof(t_packet) + config->payload_size;
    sent = sendto(
        config->fd,
        packet,
        packet_size,
        0,
        (struct sockaddr*)&config->addr,
        sizeof(config->addr)
    );

    if (sent < 0) {
        fprintf(stderr, "ft_ping: sending packet: %s\n", strerror(errno));
        free(packet);
        cleanup(config);
        exit(EXIT_FAILURE);
    }
    if ((size_t)sent != packet_size) {
        fprintf(stderr, "ft_ping: wrote %s %zu chars, ret=%zd\n",
                config->destination, packet_size, sent);
    }
}

static double time_diff_ms(struct timeval *start, struct timeval *end) {
    return (end->tv_sec - start->tv_sec) * 1000.0
        + (end->tv_usec - start->tv_usec) / 1000.0;
}

static int populate_stats(t_config *config, u_int8_t *buffer, t_stats *stats, ssize_t received) {
    struct timeval      current;
    struct timeval      sent;
    t_ip                *ip;
    ssize_t             ihl;
    t_packet            *packet;

    gettimeofday(&current, NULL);
    ip = (t_ip *)buffer;
    
    // Check version
    if (ip->version_ihl >> 4 != 4) {
        return RECV_IGNORE;
    }

    // Check header size
    ihl = (ip->version_ihl & 0x0F) * 4;
    if (ihl < 20) {
        return RECV_IGNORE;
    }
    if (received < ihl + ICMP_HDR_SIZE) {
        return RECV_IGNORE;
    }
    
    packet = (t_packet*)(buffer + ihl);
    // Check packet type 0 for reply and is our program pid
    if (packet->type != 0 || packet->id != config->pid) {
        return RECV_IGNORE;
    }

    // Check checksum
    if (build_checksum(packet, received - ihl)) {
        return RECV_IGNORE;
    }

    stats->bytes = received - ihl;
    if (!inet_ntop(AF_INET, &ip->src_addr, stats->ip, sizeof(stats->ip))) {
        return RECV_IGNORE;
    }
    stats->sequence = ntohs(packet->sequence);
    stats->ttl = ip->ttl;

    stats->has_time = false;
    if (config->payload_size >= sizeof(struct timeval)
        && received - ihl - ICMP_HDR_SIZE >= (ssize_t)sizeof(struct timeval)) {
        memcpy(&sent, packet->payload, sizeof(sent));
        stats->time = time_diff_ms(&sent, &current);
        stats->has_time = true;
    }

    return RECV_OK;
}

int receive_package(t_config *config, t_stats *stats) {
    ssize_t             received;
    u_int8_t            buffer[IP_MAXPACKET];
    struct sockaddr_in  src_addr;
    socklen_t           addr_len;

    addr_len = sizeof(src_addr);

    while (true) {
        received = recvfrom(
            config->fd,
            buffer,
            sizeof(buffer),
            0,
            (struct sockaddr*)&src_addr,
            &addr_len
        );
        if (received < 0) {
            // EINTR is returned when a signal arrived
            if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) {
                return RECV_NO_REPLY;
            }
            fprintf(stderr, "ft_ping: receive packet: %s\n", strerror(errno));
            return RECV_ERROR;
        }
        
        if (populate_stats(config, buffer, stats, received) == RECV_OK) {
            break;
        }
    }

    return RECV_OK;
}

void calculate_tally(t_tally *tally) {
    tally->packet_lost = (tally->packet_sent - tally->packet_received) * 100 / tally->packet_sent;
    if (!tally->time_sum) {
        return;
    }
    if (tally->packet_received) {
        tally->time_avg = tally->time_sum / tally->packet_received;
    }
}
