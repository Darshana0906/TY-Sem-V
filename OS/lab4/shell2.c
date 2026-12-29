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


int tokenize(char *line, char *argv[]){
	int argc = 0;
	char *tok = strtok(line, " \t\n");
	while(tok != NULL && argc < MAX-1){
		argv[argc++] = tok;
		tok = strtok(NULL, " \t\n");
	}
	argv[argc] = NULL;
	return argc;

}
void executing(int argc, char *argv[])
{
    char path_copy[1024];
    strcpy(path_copy, PATH_VAR);

    char *dir = strtok(path_copy, ":");

    while(dir != NULL)
    {
        char fullpath[1024];

        sprintf(fullpath, "%s/%s", dir, argv[0]);

        execl(fullpath,
              argv[0],argv[1],argv[2],argv[3],argv[4],argv[5],argv[6],argv[7],argv[8], argv[9],NULL);

        // If execl() succeeds...control never reaches here
        // If I am  here, execl() failed...so trying the next dir
        dir = strtok(NULL, ":");
    }
    printf("Command not found\n");
    exit(1);
}
void run(int argc, char* argv[]){
	char *input_file = NULL;
    char *output_file = NULL;

    // Parse the command
    for(int i = 0; i < argc; i++)
    {
        if(strcmp(argv[i], "<") == 0)
        {
            if(i + 1 >= argc)
            {
                printf("Missing input file\n");
                return;
            }

            input_file = argv[i + 1];
	   // printf("%s\n",input_file);
            argv[i] = NULL;
        }
        else if(strcmp(argv[i], ">") == 0)
        {
            if(i + 1 >= argc)
            {
                printf("Missing output file\n");
                return;
            }

            output_file = argv[i + 1];
	    //printf("%s\n",output_file);
            argv[i] = NULL;
        }
    }
	int pid = fork();
	if(pid == 0)
	{
		if(input_file != NULL)
		{
			int fd = open(input_file, O_RDONLY);

			if(fd < 0)
			{
				printf("no such file found\n");
				exit(1);
			}

			dup2(fd, 0);
			close(fd);
		}

		if(output_file != NULL)
		{
			int fd = open(output_file,
						O_WRONLY | O_CREAT | O_TRUNC,
						0644);

			if(fd < 0)
			{
				prinf("no such file found\n");
				exit(1);
			}

			dup2(fd, 1);
			close(fd);
		}

		executing(argc, argv);

		printf("incorrect command\n");
		exit(1);
	}
	else{
		int st;
		wait(&st);
	}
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
