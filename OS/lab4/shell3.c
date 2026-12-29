#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX 64
#define MAX_PATH 1024

char PATH_VAR[MAX_PATH] = "/usr/bin:/bin";


int tokenize(char *line, char *argv[])
{
    int argc = 0;
    char *p = line;

    while (*p != '\0' && argc < MAX - 1)
    {
       
        while (*p == ' ' || *p == '\t' || *p == '\n')
            p++;

        if (*p == '\0')
            break;

        if (*p == '|')
        {
            argv[argc++] = p;
            p++;
            argv[argc - 1][1] = '\0';
            continue;
        }

        argv[argc++] = p;

        while (*p != '\0' &&
               *p != ' ' &&
               *p != '\t' &&
               *p != '\n' &&
               *p != '|')
        {
            p++;
        }

        if (*p == '|')
        {
            *p = '\0';
            p++;
        }
        else if (*p != '\0')
        {
            *p = '\0';
            p++;
        }
    }

    argv[argc] = NULL;
    return argc;
}

void executing(char *argv[])
{
    char path_copy[MAX_PATH];
    strcpy(path_copy, PATH_VAR);

    char *dir = strtok(path_copy, ":");

    while (dir != NULL)
    {
        char fullpath[MAX_PATH];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", dir, argv[0]);

        execv(fullpath, argv);  

        dir = strtok(NULL, ":");
    }

    printf("Command not found: %s\n", argv[0]);
    exit(1);
}


void redirection(int *argc, char *argv[])
{
    char *input_file = NULL;
    char *output_file = NULL;
    int new_argc = 0;

    for (int i = 0; i < *argc; i++)
    {
        if (strcmp(argv[i], "<") == 0)
        {
            if (i + 1 >= *argc)
            {
                printf("Missing input file\n");
                exit(1);
            }
            input_file = argv[i + 1];
            i++;               
        }
        else if (strcmp(argv[i], ">") == 0)
        {
            if (i + 1 >= *argc)
            {
                printf("Missing output file\n");
                exit(1);
            }
            output_file = argv[i + 1];
            i++;               
        }
        else
        {
            argv[new_argc++] = argv[i];
        }
    }
    argv[new_argc] = NULL;
    *argc = new_argc;

 
    if (input_file != NULL)
    {
        int fd = open(input_file, O_RDONLY);
        if (fd < 0)
        {
            printf("No such input file: %s\n", input_file);
            exit(1);
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }

    
    if (output_file != NULL)
    {
        int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0)
        {
            printf("Could not open output file: %s\n", output_file);
            exit(1);
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
}

void run_single(int argc, char *argv[])
{
    pid_t pid = fork();

    if (pid < 0)
    {
        printf("fork failed\n");
        return;
    }

    if (pid == 0)  
    {
        redirection(&argc, argv);
        executing(argv);
        exit(1);   
    }
    else           
    {
        int status;
        waitpid(pid, &status, 0);
    }
}


void run_pipeline(char *argv[], int argc)
{
    int command_cnt = 1;

    for (int i = 0; i < argc; i++)
        if (strcmp(argv[i], "|") == 0)
            command_cnt++;

    char *commands[MAX];
    int cmd_index = 0;

    commands[cmd_index++] = argv[0];

    for (int i = 0; i < argc; i++)
    {
        if (strcmp(argv[i], "|") == 0)
        {
            argv[i] = NULL;
            if (i + 1 < argc)
                commands[cmd_index++] = argv[i + 1];
        }
    }

    int prev_pipe_read = -1;
    pid_t pids[MAX];

    for (int i = 0; i < command_cnt; i++)
    {
        int pipefd[2];

        if (i < command_cnt - 1)
        {
            if (pipe(pipefd) < 0)
            {
                printf("pipe failed\n");
                return;
            }
        }

        pid_t pid = fork();
        if (pid < 0)
        {
            printf("fork failed\n");
            return;
        }

        if (pid == 0) 
        {
            if (prev_pipe_read != -1)
            {
                dup2(prev_pipe_read, STDIN_FILENO);
                close(prev_pipe_read);
            }

            if (i < command_cnt - 1)
            {
                close(pipefd[0]);
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);
            }

            executing(&commands[i]);
            exit(1);
        }

       
        pids[i] = pid;

        if (prev_pipe_read != -1)
            close(prev_pipe_read);

        if (i < command_cnt - 1)
        {
            close(pipefd[1]);
            prev_pipe_read = pipefd[0];
        }
    }

    if (prev_pipe_read != -1)
        close(prev_pipe_read);

    for (int i = 0; i < command_cnt; i++)
        waitpid(pids[i], NULL, 0);
}

void run(int argc, char *argv[])
{
    int has_pipe = 0;

    for (int i = 0; i < argc; i++)
    {
        if (strcmp(argv[i], "|") == 0)
        {
            has_pipe = 1;
            break;
        }
    }

    if (has_pipe)
        run_pipeline(argv, argc);
    else
        run_single(argc, argv);
}


void cd(int argc, char* argv[]){
	char* dir;
	if(argc > 1){
		dir = argv[1];
	}
	else{
		dir = "/";
	}
	int cd_dir = chdir(dir);
	if(cd_dir != 0){
		printf("No such dir found\n");
		return;
	}


}
int main()
{
	char *argv[MAX];
	while(1){
		
		//printf("prompt");
		char cwd[1024];
		char prompt[1030];

		if (getcwd(cwd, sizeof(cwd)) != NULL) {
    			snprintf(prompt, sizeof(prompt), "%s$", cwd);
		} else {
    			snprintf(prompt, sizeof(prompt), "shell$");
		}
		char* line = readline(prompt);
		//for ctrl+D
		if(line == NULL){
			break;
		}
		if(strncmp(line, "PATH=", 5) == 0){
			strcpy(PATH_VAR, line + 5);
			continue;
		}
		int argc = tokenize(line,argv);
		if(argc == 0){
			continue;
		}
		if(strcmp(argv[0],"exit") == 0){
			break;
		}
		if(strcmp(argv[0], "cd") == 0){
			cd(argc,argv);
		}
		else{
			run(argc,argv);
		}
		

	
	}
	//printf("...");
	return 0;


}