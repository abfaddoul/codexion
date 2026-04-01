/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_access.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:49:09 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 16:19:18 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SAFE_ACCESS_H
# define SAFE_ACCESS_H

# include "simulation.h"
# include "coder.h"

/* stop flag */
int				get_stop(t_simulation *sim);
void			set_stop(t_simulation *sim, int value);

/* finished coders */
int				get_finished_coders(t_simulation *sim);
void			increment_finished_coders(t_simulation *sim);

/* coder last compile */
long			get_last_compile_start(t_coder *coder);
void			set_last_compile_start(t_coder *coder, long value);

/* coder state */
void			set_coder_state(t_coder *coder, t_coder_state state);

/* compile count */
int				get_compile_count(t_coder *coder);
void			increment_compile_count(t_coder *coder);

/* coder state*/
t_coder_state	get_coder_state(t_coder *coder);

#endif
