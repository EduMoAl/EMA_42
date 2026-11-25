/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 10:22:35 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 10:28:35 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

unsigned int	ft_lstsize(t_list *lst)
{
	unsigned int	i;

	if (!lst)
		return (0);
	i = 1;
	while (lst->next)
	{
		i++;
		lst = lst->next;
	}
	return (i);
}

/*
static void	del(void *p)
{
	free(p);
}

int	main(void)
{
	t_list	*l;

	l = NULL;
	printf("vacia: %u (esp. 0)\n", ft_lstsize(l));
	ft_lstadd_front(&l, ft_lstnew(strdup("a")));
	ft_lstadd_front(&l, ft_lstnew(strdup("b")));
	ft_lstadd_front(&l, ft_lstnew(strdup("c")));
	printf("tres: %u (esp. 3)\n", ft_lstsize(l));
	ft_lstclear(&l, del);
	return (0);
}
*/
