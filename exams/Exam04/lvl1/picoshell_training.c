#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <sys/wait.h>

int    picoshell(char **cmds[])
{
	int		fd[2];
	int		prev_fd = STDIN_FILENO;
	pid_t	pid;

	for (int i = 0; cmds[i]; i++)
	{
		if (cmds[i + 1])
		{
			if (pipe(fd) == -1)
				return (1);
		}
		else
		{
			fd[0] = -1;
			fd[1] = -1;
		}

		pid = fork();
		if (pid < 0)
			return (1);
		if (pid == 0)
		{
			if (fd[0] != -1)
				close(fd[0]);
			if (prev_fd != STDIN_FILENO)
			{
				if (dup2(prev_fd, STDIN_FILENO) == -1)
					exit(1);
				close(prev_fd);
			}
			if (fd[1] != -1 && fd[1] != STDOUT_FILENO)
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

int		main(void)
{
	char	*cmd1[] = {"ls", "hello world", NULL};
	char	*cmd2[] = {"grep", "hello", NULL};
	char	*cmd3[] = {"wc", "-l", NULL};

	char	**cmds[] = {cmd1, cmd2, cmd3, NULL};
	if (picoshell(cmds) == 1)
		return (1);
	return (0);
}