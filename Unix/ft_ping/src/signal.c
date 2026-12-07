/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 05:51:25 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/07 16:21:32 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

static void interval_handler(int sig) {
    (void)sig;
    if (!g_send) {
        g_send = SIG_SEND;
    }
}

static void end_handler(int sig) {
    (void)sig;
    g_send = SIG_INTERRUPT;
}

void init_signals(t_config *config) {
    struct sigaction    interval_sig;
    struct sigaction    end_sig;

    memset(&interval_sig, 0, sizeof(struct sigaction));
    sigemptyset(&interval_sig.sa_mask);
    sigaddset(&interval_sig.sa_mask, SIGINT);
    interval_sig.sa_handler = interval_handler;
    interval_sig.sa_flags = 0;
    if (sigaction(SIGALRM, &interval_sig, NULL) < 0) {
        print_error_exit(config, strerror(errno), 1);
    }

    memset(&end_sig, 0, sizeof(struct sigaction));
    sigemptyset(&end_sig.sa_mask);
    end_sig.sa_handler = end_handler;
    end_sig.sa_flags = 0;
    if (sigaction(SIGINT, &end_sig, NULL) < 0) {
        print_error_exit(config, strerror(errno), 1);
    }
}

void start_timer(t_config *config) {
    struct itimerval    timer;
    struct timeval      start;

    start.tv_sec = 0;
    start.tv_usec = 100;
    timer.it_interval = config->interval;
    timer.it_value = start;
    if (setitimer(ITIMER_REAL, &timer, NULL) < 0) {
        print_error_exit(config, strerror(errno), 1);
    }
}
