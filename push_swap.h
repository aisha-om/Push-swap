/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   push_swap.h                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/23 20:55:53 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 23:07:59 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
# include "ft_printf/ft_printf.h"

# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
	struct s_stack	*prev;
}	t_stack;

typedef struct s_bench
{
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
	int		total;
	char	*algo;
	float	disorder;
}	t_bench;

float	compute_disorder(t_stack **a);
int		stack_size(t_stack *stack);
void	adaptive_sort(t_stack **a, t_stack **b, t_bench *bench, float dis);
void	simple_sort(t_stack **a, t_stack **b, t_bench *bench);
void	medium_sort(t_stack **a, t_stack **b, int n, t_bench *bench);
void	complex_sort(t_stack **a, t_stack **b, t_bench *bench);
int		ft_strcmp(const char *s1, const char *s2);
t_stack	*ft_new_lst(int value, int i);
t_stack	*ft_lstlast(t_stack *lst);
void	ft_lstclear(t_stack **lst);
void	*in_lst(int num, t_stack **lst);
int		get_nums(char **n, t_stack **lst);
void	sort_small(t_stack **a, t_stack **b, t_bench *bench);
int		stack_sorted(t_stack *stack);
void	assign_indices(t_stack *a);
void	sa(t_stack **a, t_bench *bench);
void	sb(t_stack **b, t_bench *bench);
void	ss(t_stack **a, t_stack **b, t_bench *bench);
void	pa(t_stack **a, t_stack **b, t_bench *bench);
void	pb(t_stack **a, t_stack **b, t_bench *bench);
void	rb(t_stack **b, t_bench *bench);
void	ra(t_stack **a, t_bench *bench);
void	rr(t_stack **a, t_stack **b, t_bench *bench);
void	rra(t_stack **a, t_bench *bench);
void	rrb(t_stack **b, t_bench *bench);
void	rrr(t_stack **a, t_stack **b, t_bench *bench);
void	ft_bzero(void *s, size_t n);
void	output(t_bench *bench);
void	dispatch(int bench, char type, t_stack **a);

#endif
