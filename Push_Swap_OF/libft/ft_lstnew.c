/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 09:26:18 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 09:31:16 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

t_list	*ft_lstnew(void *content)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (!new)
		return (NULL);
	new->content = content;
	new->next = NULL;
	return (new);
}

/*
static void	del(void *p)
{
	free(p);
}

int	main(void)
{
	t_list	*n;

	n = ft_lstnew(strdup("hola"));
	printf("content=%s next=%p (esp. hola, (nil))\n", (char *)n->content,
		(void *)n->next);
	ft_lstdelone(n, del);
	n = ft_lstnew(NULL);
	printf("content NULL: %s\n", n->content == NULL ? "OK" : "KO");
	free(n);
	return (0);
}
*/
