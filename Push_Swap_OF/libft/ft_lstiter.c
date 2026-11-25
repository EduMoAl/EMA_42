/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 11:39:36 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 11:39:43 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!f)
		return ;
	while (lst)
	{
		f(lst->content);
		lst = lst->next;
	}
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

static void	upper(void *p)
{
	char	*s;

	s = p;
	while (*s)
	{
		*s = toupper(*s);
		s++;
	}
}

int	main(void)
{
	t_list	*l;

	l = NULL;
	ft_lstadd_back(&l, ft_lstnew(strdup("a")));
	ft_lstadd_back(&l, ft_lstnew(strdup("b")));
	ft_lstadd_back(&l, ft_lstnew(strdup("c")));
	ft_lstiter(l, upper);
	print_list("lista (esp. A B C)", l);
	ft_lstiter(NULL, upper);
	ft_lstclear(&l, del);
	return (0);
}
*/
