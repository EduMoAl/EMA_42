/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 11:15:27 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 11:22:23 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

static void	recursive_lstdel(t_list *lst, void (*del)(void *))
{
	if (!(lst->next))
	{
		ft_lstdelone(lst, del);
		return ;
	}
	recursive_lstdel(lst->next, del);
	ft_lstdelone(lst, del);
}

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	if (!lst || !*lst)
		return ;
	recursive_lstdel(*lst, del);
	*lst = NULL;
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
	ft_lstadd_back(&l, ft_lstnew(strdup("a")));
	ft_lstadd_back(&l, ft_lstnew(strdup("b")));
	ft_lstadd_back(&l, ft_lstnew(strdup("c")));
	ft_lstclear(&l, del);
	printf("l tras clear: %p (esp. (nil))\n", (void *)l);
	ft_lstclear(&l, del);
	printf("clear de lista vacia: OK\n");
	return (0);
}
*/
