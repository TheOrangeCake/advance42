/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:13:38 by hoannguy          #+#    #+#             */
/*   Updated: 2026/12/06 05:48:37 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

static int parse_size(char *arg, size_t *size, struct argp_state *state) {
    char    *end;
    long    value;

    errno = 0;
    value = strtol(arg, &end, 10);
    if (*end != '\0') {
        argp_failure(state, EXIT_FAILURE, 0,
                     "invalid value (`%s' near `%s')", arg, end);
        return 1;
    }
    if (errno == ERANGE || value < 0 || value > PAYLOAD_MAX) {
        argp_failure(state, EXIT_FAILURE, 0,
                     "option value too big: %s", arg);
        return 1;
    }
    *size = (size_t)value;
    return 0;
}

static int parse_interval(char *arg, struct timeval *interval, struct argp_state *state) {
    char    *end;
    double  value;
    long    usec;

    errno = 0;
    value = strtod(arg, &end);
    if (*end != '\0') {
        argp_failure(state, EXIT_FAILURE, 0,
                     "invalid value (`%s' near `%s')", arg, end);
        return 1;
    }
    if (!(value >= INTERVAL_MIN)) {
        argp_failure(state, EXIT_FAILURE, 0,
                     "option value too small: %s", arg);
        return 1;
    }
    if (errno == ERANGE || !(value <= INTERVAL_MAX)) {
        argp_failure(state, EXIT_FAILURE, 0,
                     "option value too big: %s", arg);
        return 1;
    }
    interval->tv_sec = (time_t)value;
    usec = (long)((value - interval->tv_sec) * 1000000 + 0.5);
    if (usec >= 1000000) {
        interval->tv_sec++;
        usec -= 1000000;
    }
    interval->tv_usec = usec;
    return 0;
}

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
    t_config    *config;
    
    config = state->input;
    switch(key){
        case 'v':
            config->flag_verbose = true;
            break;

        case 's':
            if (parse_size(arg, &config->payload_size, state)) {
                return EXIT_FAILURE;
            }
            break;

        case 'i':
            if (parse_interval(arg, &config->interval, state)) {
                return EXIT_FAILURE;
            }
            break;

        case '?':
            argp_state_help(state, stdout, ARGP_HELP_STD_HELP);
            config->flag_help = true;
            return ECANCELED;

        case KEY_USAGE:
            argp_state_help(state, stdout, ARGP_HELP_USAGE);
            config->flag_help = true;
            return ECANCELED;

        case ARGP_KEY_ARG:
            if (state->arg_num >= 1) {
                argp_error(state, "subject does not ask for multiple host");
                return EXIT_USAGE;
            }
            config->destination = arg;
            break;

        case ARGP_KEY_END:
            if(state->arg_num < 1) {
                argp_error(state, "missing host operand");
                return EXIT_USAGE;
            }
            break;

        default:
            return ARGP_ERR_UNKNOWN;
    }

    return 0;
}

int parse_arg(int ac, char **av, t_config *config) {
    struct argp_option options[] = {
        {0, 0, 0, 0, "Options valid for all request types:\n", 0},
        {"interval", 'i', "NUMBER", 0, "wait NUMBER seconds between sending each packet", 0},
        {"verbose", 'v', 0, 0, "verbose output", 0},
        {0, 0, 0, 0, "Options valid for --echo requests:\n", 0},
        {"size", 's', "NUMBER", 0, "send NUMBER data octets", 0},
        {"help", '?', 0, 0, "give this help list", -1},
        {"usage", KEY_USAGE, 0, 0, "give a short usage message", -1},
        { 0 }
    };
    char *args_doc = "HOST ...";
    char *doc = "Send ICMP ECHO_REQUEST packets to network hosts.";
    struct argp argp = {
        options,
        parse_opt,
        args_doc,
        doc,
        0,
        0,
        0
    };

    return argp_parse(&argp, ac, av, ARGP_NO_EXIT | ARGP_NO_HELP, 0, config);
}
