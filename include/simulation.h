/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 10:43:24 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 10:43:27 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include "codexion.h"
# include "config.h"
# include "scheduler.h"

typedef struct s_coder		t_coder;
typedef struct s_dongle		t_dongle;

typedef struct s_simulation
{
	t_config		config;
	long			start_time;
	int				stop;
	int				finished_coders;
	t_coder			*coders;
	t_dongle		*dongles;
	t_scheduler		scheduler;
	pthread_t		monitor_thread;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	finished_mutex;
}	t_simulation;

#endif
