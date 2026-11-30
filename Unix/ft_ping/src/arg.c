/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoannguy <hoannguy@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:13:38 by hoannguy          #+#    #+#             */
/*   Updated: 2026/11/30 13:18:32 by hoannguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ping.h"

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
    t_config    *config;
    
    config = state->input;
    switch(key){
        case 'v':
            config->flag_verbose = true;
            break;

        case ARGP_KEY_ARG:
            if (state->arg_num >= 1) {
                argp_error(state, "subject does not ask for multiple host");
            }
            config->destination = arg;
            break;

        case ARGP_KEY_END:
            if(state->arg_num < 1) {
                argp_error(state, "missing host operand");
            }
            break;

        default:
            return ARGP_ERR_UNKNOWN;
    }

    return 0;
}

void parse_arg(int ac, char **av, t_config *config) {
    struct argp_option options[] = {
        {0, 0, 0, 0, "Options valid for all request types:\n", 0},
        {"verbose", 'v', 0, 0, "verbose output", 0},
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

    argp_parse(&argp, ac, av, 0, 0, config);
}
