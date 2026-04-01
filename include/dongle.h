/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 11:30:17 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 17:03:37 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DONGLE_H
# define DONGLE_H

# include "codexion.h"
# include "request.h"
# include "scheduler.h"

typedef struct s_simulation	t_simulation;
typedef struct s_coder		t_coder;

typedef struct s_dongle
{
	int				id;
	int				in_use;
	long			last_release_time;
	pthread_mutex_t	mutex;
}	t_dongle;

int			dongle_is_available(t_dongle *dongle, t_simulation *sim);
int			dongle_ready(t_dongle *dongle, t_simulation *sim);
void		release_dongle(t_dongle *dongle);
void		release_both_dongles(t_dongle *left, t_dongle *right);
void		acquire_dongles(t_coder *coder);
t_dongle	*get_left_dongle(t_coder *coder);
t_dongle	*get_right_dongle(t_coder *coder);
int			try_claim_dongles(t_coder *coder);
int			wait_for_turn(t_coder *coder, t_scheduler *sched);
void		wait_briefly(t_scheduler *sched);
int			enqueue_request_locked(t_scheduler *sched, t_request req);

#endif