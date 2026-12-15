/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:10:58 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/27 10:17:18 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h> /* INT_MAX W INT_MIN */
#include "../src/DPrintf/ft_dprintf.h"
#include "../src/Printf/ft_printf.h"
#include "../src/Libft/libft.h"

/* Node */
typedef struct s_node
{
    int				value;
    int				index;
    struct s_node	*next;
    struct s_node	*prev;
}   t_node;

/* Stack */
typedef struct s_stack
{
    t_node	*top;
	t_node	*bottom;  /* NEW */
    int		size;
}   t_stack;

/* Statistics */
typedef struct s_stats
{
    int sa;
    int sb;
    int ss;
    int pa;
    int pb;
    int ra;
    int rb;
    int rr;
    int rra;
    int rrb;
    int rrr;
}   t_stats;

/* Strategies */
typedef enum e_strategy
{
    SIMPLE,
    MEDIUM,
    COMPLEX,
    ADAPTIVE
}   t_strategy;

/* Main Context */
typedef struct s_ps
{
    t_stack		a;
    t_stack		b;
    t_stats		stats;
    t_strategy	strategy;
    double		disorder;
    int			bench;
    int			print_ops;
}   t_ps;

/* Parsing */
int     parse_args(int argc, char **argv, t_ps *ps);
int     parse_number(const char *str, int *result);
int     validate_duplicates(t_stack *a);
int     validate_input(t_stack *a);

/* utils */
void    print_error(void);
void	error_cleanup(t_ps *ps);                              /* NEW */

/* Stack */
void    stack_init(t_stack *stack);
void    ps_init(t_ps *ps);                                    /* NEW */
t_node  *stack_new_node(int value);
void    stack_add_top(t_stack *stack, t_node *node);
void    stack_add_bottom(t_stack *stack, t_node *node);       /* NEW */
t_node  *stack_remove_top(t_stack *stack);
t_node  *stack_remove_bottom(t_stack *stack);                 /* NEW */
t_node  *stack_get_at(t_stack *stack, int position);
void    stack_clear(t_stack *stack);
void    free_tokens(char **tokens);                           /* NEW */

/* Operations */
void    op_sa(t_ps *ps);
void    op_sb(t_ps *ps);
void    op_ss(t_ps *ps);
void    op_pa(t_ps *ps);
void    op_pb(t_ps *ps);
void    op_ra(t_ps *ps);
void    op_rb(t_ps *ps);
void    op_rr(t_ps *ps);
void    op_rra(t_ps *ps);
void    op_rrb(t_ps *ps);
void    op_rrr(t_ps *ps);

/* Algorithms */
void    simple_sort(t_ps *ps);
void    medium_sort(t_ps *ps);
void    complex_sort(t_ps *ps);
void    adaptive_sort(t_ps *ps);

/* Analysis */
double  calculate_disorder(t_stack *a);
void    coordinate_compression(t_stack *a);

/* Utilities */
int     is_sorted(t_stack *stack);
int	found_max_or_min(t_stack stack, int min_or_max); // min = 0 | max = 1

/* Benchmark */
void    reset_stats(t_stats *stats);
int     get_total_operations(t_stats *stats);
void    print_benchmark(t_ps *ps);
char    *get_strategy_name(t_strategy strategy);

#endif
