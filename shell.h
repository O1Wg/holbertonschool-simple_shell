#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

int run_command(char *command, char *name, char *line);

/**
 * struct binary_tree_s - binary tree node
 * @n: integer stored in the node
 * @parent: pointer to the parent node
 * @left: pointer to the left child
 * @right: pointer to the right child
 */
struct binary_tree_s
{
	int n;
	struct binary_tree_s *parent;
	struct binary_tree_s *left;
	struct binary_tree_s *right;
};

typedef struct binary_tree_s binary_tree_t;

void run_command(char *command, char *name);
binary_tree_t *binary_tree_node(binary_tree_t *parent, int value);


#endif
