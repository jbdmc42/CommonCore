/* 
Your subject: picoshell
==================================================
Assignment name:        picoshell
Expected files:         picoshell.c
Allowed functions:      close, fork, wait, exit, execvp, dup2, pipe
___________________________________________________________________

Write the following function:

int    picoshell(char **cmds[]);

The goal of this function is to execute a pipeline. It must execute each
commands of cmds and connect the output of one to the input of the
next command (just like a shell).
e
Cmds contains a null-terminated list of valid commands. Each rows
of cmds are an argv array directly usable for a call to execvp. The first
arguments of each command is the command name or path and can be passed
directly as the first argument of execvp.

If any error occur, The function must return 1 (you must of course
close all the open fds before). otherwise the function must wait all child
processes and return 0. You will find in this directory a file main.c which
contain something to help you test your function.


Examples:
./picoshell /bin/ls "|" /usr/bin/grep picoshell
picoshell
./picoshell echo 'squalala' "|" cat "|" sed 's/a/b/g'
squblblb

___________________________________________________________________

Old summary by a student:
You are given a main function. It converts received arguments into cmds array
of strings. When there is a pipe the commands after the pipe are in the next
array of strings. You have to create a pipeline using the cmds you receive from
the main, and execute them. If there is any error the function should return 1.
Close all FFS before returning. If the cmds executed successfully wait all
child processes and return 0.
==================================================
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <sys/wait.h>
#include <string.h>

/* ========== PICOSHELL ==========
**
*/
int    picoshell(char **cmds[])
{
	int		fd[2];
	int		prev_fd = STDIN_FILENO;
	pid_t	pid;

	/* Execute through all commands in cmds[] 
	**	Could also be done as:
	**
	** int i = 0;
	** while (cmds[i])
	** {
	** 		...
	**		i++;
	** }
	*/
	for (int i = 0; cmds[i]; i++)
	{
		if (cmds[i + 1])	// checks whether there are any more commands after the current one
		{
			if (pipe(fd) == -1)	// tries to pipe one command to the other using pipe() and protects it
				return (1);
		}
		else				// if it is the last command, set the fds to an invalid value so the iteration stops
		{
			fd[0] = -1;
			fd[1] = -1;
		}
		
		pid = fork();
		if (pid < 0)		// in case of a problem creating a fork
			return (1);
		if (pid == 0)		// fork was successful
		{
			if (fd[0] != -1)
				close(fd[0]);
			if (prev_fd != STDIN_FILENO)
			{
				if (dup2(prev_fd, STDIN_FILENO) == -1)
					exit(1);
				close(prev_fd);
			}
			if (fd[1] != -1 && fd != STDOUT_FILENO)
			{
				if (dup2(fd[1], STDOUT_FILENO) == -1)
					exit(1);
				close(fd[1]);
			}
			execvp(cmds[i][0], cmds[i]);
			exit(1);
		}
		if (prev_fd != STDIN_FILENO)
			close(prev_fd);
		if (fd[1] != -1)
			close(fd[1]);
		prev_fd = fd[0];
	}
	while (wait(NULL) > 0)
		;
	return (0);
}

/* ========== TESTING MAIN ==========
**
*/
int		main(void)
{
	char	*cmd1[] = {"ls", "hello world", NULL};
	char	*cmd2[] = {"grep", "hello", NULL};
	char	*cmd3[] = {"wc", "-c", NULL};

	char	**cmds[] = {cmd1, cmd2, cmd3, NULL};

	if (picoshell(cmds) == 1)
		return (1);
	return (0);
}
