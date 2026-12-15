/*
==================================================
Assignment name  : ft_popen
Expected files   : ft_popen.c
Allowed functions: pipe, fork, dup2, execvp, close, exit
--------------------------------------------------------------------------------------

Write the following function:

int ft_popen(const char *file, char *const argv[], char type);

The function must launch the executable file with the arguments argv (using execvp).
If type is 'r' the function must return a file descriptor connected to the output of the command.
If type is 'w' the function must return a file descriptor connected to the input of the command.
In case of error or invalid parameter the function must return -1.

For example, the function could be used like that:

int main()
{
    int  fd;
    char *line;

    fd = ft_popen("ls", (char *const []){"ls", NULL}, 'r');
    while ((line = get_next_line(fd)))
        ft_putstr(line);
    return (0);
}


int     main() {
        int     fd = ft_popen("ls", (char *const []){"ls", NULL}, 'r');
        dup2(fd, 0);
        fd = ft_popen("grep", (char *const []){"grep", "c", NULL}, 'r');
        char    *line;
        while ((line = get_next_line(fd)))
                printf("%s", line);
}


Hints:
Do not leak file descriptors!
This exercise is inspired by the libc's popen().
==================================================
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int ft_popen(const char *file, char *const argv[], char type)
{
	int		fd[2];
	pid_t	pid;

	if (!file || !argv || !argv[0] || (type != 'r' && type != 'w'))
		return (-1);
	if (pipe(fd) == -1)
		return (-1);
	
	pid = fork();
	if (pid < 0)
	{
		close(fd[0]);
		close(fd[1]);
		return (-1);
	}
	if (pid == 0)
	{
		if (type == 'r')
		{
			close(fd[0]);
			if (dup2(fd[1], 1) == -1)
				exit(-1);
			close(fd[1]);
		}
		else
		{
			close(fd[1]);
			if (dup2(fd[0], 0) == -1)
				exit(-1);
			close(fd[0]);
		}
		execvp(file, argv);
		exit(-1);
	}

	if (type == 'r')
	{
		close(fd[1]);
		return (fd[0]);
	}
	close(fd[0]);
	return (fd[1]);
}

int		main(void)
{
	char	line[1001];
	int		fd = ft_popen("rm", (char *const []){"rm", "popen", NULL}, 'r');
	int		len = read(fd, line, 1000);

	line[len] = '\0';
	write(1, line, strlen(line));
	close(fd);
	return (0);
}