/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 11:18:55 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 11:18:57 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODER_H
# define CODER_H

# include "codexion.h"

typedef struct s_simulation	t_simulation;

typedef enum e_coder_state
{
	WAITING,
	ACQUIRING,
	COMPILING,
	DEBUGGING,
	REFACTORING,
	DONE,
	BURNED_OUT
}	t_coder_state;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	int				compile_count;
	long			last_compile_start;
	t_coder_state	state;
	t_simulation	*sim;
	pthread_mutex_t	state_mutex;
}	t_coder;

void	coder_compile(t_coder *coder);
void	coder_debug(t_coder *coder);
void	coder_refactor(t_coder *coder);
void	update_coder_state(t_coder *coder, t_coder_state new_state,
			char *message);
void	*coder_routine(void *arg);

#endif
