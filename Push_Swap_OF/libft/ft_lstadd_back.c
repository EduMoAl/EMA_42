/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 10:37:05 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 10:40:55 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*ele;

	if (!lst || !new)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	ele = *lst;
	while (ele->next)
		ele = ele->next;
	ele->next = new;
}

/*
static void	del(void *p)
{
	free(p);
}

static void	print_list(char *name, t_list *l)
{
	printf("%s:", name);
	while (l)
	{
		printf(" %s", (char *)l->content);
		l = l->next;
	}
	printf("\n");
}

int	main(void)
{
	t_list	*l;

	l = NULL;
	ft_lstadd_back(&l, ft_lstnew(strdup("a")));
	print_list("lista vacia + a (esp. a)", l);
	ft_lstadd_back(&l, ft_lstnew(strdup("b")));
	ft_lstadd_back(&l, ft_lstnew(strdup("c")));
	print_list("lista (esp. a b c)", l);
	ft_lstclear(&l, del);
	return (0);
}
*/
