/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 11:56:22 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 11:56:25 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "config.h"

int	parse_args(t_config *config, int argc, char **argv);
int	validate_args(int argc, char **argv);
int	parse_scheduler_policy(const char *arg, t_sched_policy *policy);

#endif