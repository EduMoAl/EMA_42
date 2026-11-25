/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 10:32:50 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 10:35:18 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (lst);
	while (1)
	{
		if (!lst->next)
			return (lst);
		lst = lst->next;
	}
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
	printf("vacia: %p (esp. (nil))\n", (void *)ft_lstlast(l));
	ft_lstadd_front(&l, ft_lstnew(strdup("c")));
	ft_lstadd_front(&l, ft_lstnew(strdup("b")));
	ft_lstadd_front(&l, ft_lstnew(strdup("a")));
	printf("ultimo: %s (esp. c)\n", (char *)ft_lstlast(l)->content);
	ft_lstclear(&l, del);
	return (0);
}
*/
