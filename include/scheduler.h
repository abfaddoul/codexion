/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 12:08:37 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 12:08:39 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCHEDULER_H
# define SCHEDULER_H

# include "codexion.h"
# include "config.h"
# include "request.h"

typedef struct s_scheduler
{
	t_sched_policy	policy;
	t_request		*queue;
	int				size;
	int				capacity;
	long			next_sequence;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}	t_scheduler;

int			compare_requests(t_scheduler *scheduler, t_request *a,
				t_request *b);
int			heap_push(t_scheduler *sched, t_request req);
int			heap_pop(t_scheduler *sched, t_request *out);
int			heap_peek(t_scheduler *sched, t_request *out);
int			queue_push(t_scheduler *sched, t_request req);
int			queue_pop(t_scheduler *sched, t_request *out);
int			queue_peek(t_scheduler *sched, t_request *out);

typedef struct s_coder	t_coder;

t_request	create_request(t_coder *coder);
int			enqueue_request(t_scheduler *sched, t_request req);
int			dequeue_request(t_scheduler *sched, t_request *out);
int			peek_request(t_scheduler *sched, t_request *out);
int			pop_if_top_is_coder(t_scheduler *sched, t_coder *coder,
				t_request *out);

#endif
