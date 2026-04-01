/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 11:57:49 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 11:57:50 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INIT_H
# define INIT_H

# include "config.h"
# include "simulation.h"

int	init_simulation(t_simulation *sim, t_config *config);
int	init_coders(t_simulation *sim);
int	init_dongles(t_simulation *sim);
int	init_scheduler(t_simulation *sim);

#endif
