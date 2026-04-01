/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 15:47:56 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 15:47:58 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "codexion.h"

int	parse_args(t_config *config, int argc, char **argv)
{
	if (!config)
		return (0);
	if (!validate_args(argc, argv))
		return (0);
	config->num_coders = atoi(argv[1]);
	config->time_to_burnout = atoi(argv[2]);
	config->time_to_compile = atoi(argv[3]);
	config->time_to_debug = atoi(argv[4]);
	config->time_to_refactor = atoi(argv[5]);
	config->required_compiles = atoi(argv[6]);
	config->dongle_cooldown = atoi(argv[7]);
	if (!parse_scheduler_policy(argv[8], &config->scheduling_policy))
		return (0);
	return (1);
}
