#include"mini.h"
char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
		    "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
		    "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help","jobs","fg","bg", NULL};
char cmd[25];
char *external[155];
int status;

// Extract external commands from the file and store them in the external command list.
void extract_external_commands()
{
	FILE *f=fopen("external.txt","r");
	char str[25];int ch,i=0;
	while(1)
	{
		if(fscanf(f,"%s",str) == EOF)
			break;
		char *s=malloc(strlen(str)+1*sizeof(char));
		strcpy(s,str);
		external[i]=s;
		i++;
	}
	fclose(f);
	external[i]=NULL;
}

// Extract command from the input string
char *get_command(char *input_str)
{
	int i=0;
	while(input_str[i] != ' ' && input_str[i] != 0)
	{
		cmd[i]=input_str[i];
		i++;
	}
	cmd[i]=0;
	printf("%s\n",cmd);
	return cmd;
}

// Check if the command read is internal or external
int check_command_type(char *cmd)
{
	int i=0;
	while(builtins[i] != NULL)
	{
		if(!strcmp(cmd,builtins[i]))
		{
			return BUILTIN;
		}
		i++;
	}
	extract_external_commands();
	i=0;
	while(external[i] != NULL)
	{
		if(!strcmp(cmd,external[i]))
		{
			return EXTERNAL;
		}
		i++;
	}
	return NO_COMMAND;
}

// Function to implement internal commands
void execute_internal_commands(char *str)
{
	char buf[200];
	if(strstr(str,"cd"))
		chdir(str+3);
	else if(strstr(str,"pwd"))
	{
	
		if (getcwd(buf, sizeof(buf)) == NULL)
    			perror("getcwd");
		else
		{
			printf("Current Directory:%s\n",buf);
			strcpy(dir,prompt_str);
			strcat(dir,buf);
		}

	}
	else if(strstr(str,"exit"))
		exit(0);

	else if(strstr(str,"echo $$"))
	{
		printf("%lu\n",getpid());
	}
	
	else if(strstr(str,"echo $?"))
	{
		printf("%d\n",WEXITSTATUS(status));
	}
	
	else if(strstr(str,"echo $SHELL"))
	{
		char *ch=getenv("SHELL");
		printf("%s\n",ch);
	}
	
	else if(strstr(str,"jobs"))
	{
		print_list();
	}
	
	else if(strstr(str,"fg"))
	{
		kill(head->pid,SIGCONT);
		waitpid(head->pid,&status,WUNTRACED);
		if (WIFEXITED(status) || WIFSIGNALED(status))
		{
    			delete_first();
		}
	}
	
	else if(strstr(str,"bg"))
	{
		kill(head->pid,SIGCONT);
    		delete_first();
	}

	else
	{
		printf("Command not supported\n");
	}
}

// Function execute external commands using n_pipe
void execute_external_commands(char *str)
{
	
	int argc=0,pipe_flag=0;
	int std_in=dup(0);
	int std_out=dup(1);
	if(str[0] == ' ' && str[1]=='|' || (str[0]=='|'))
	{
		printf("Syntax error\n");
		exit(0);
	}
	while(str[argc] != 0)
	{
			if(str[argc] == '|')
			{
				pipe_flag=1;
    				argc++;
			}

    			while(str[argc] == ' ')
        			argc++;
	
    			if(str[argc] == '|')
    			{
        			printf("Syntax error\n");
       				exit(0);
    			}

   	 		if(str[argc] == '\0')
    			{
        			printf("Syntax error\n");
        			exit(0);
    			}
		argc++;
	}
	char *argv[20];
	char *token;
	argc=0;
	token = strtok(str," ");
	while(token != NULL)
	{
    		argv[argc] = token;
		printf("%s\n",argv[argc]);
    		token = strtok(NULL," ");
		argc++;
	}
	argv[argc] = NULL;
	if(pipe_flag ==1)
	{
		int i=0,cmd_c=0,j=1;int cmd_p[argc];
		cmd_p[0]=0;
		while(argv[i]!=NULL)
		{
			if(!strcmp(argv[i],"|"))
			{
				argv[i] =NULL;
				cmd_c++;
				cmd_p[j]=i+1;
				j++;
			}
		i++;
		}
		i=0;
		cmd_c+=1;
		argc=cmd_c;
		while(cmd_c-->0)
		{
			int fd[2];
			if(cmd_c >=1)
			{pipe(fd);}
			pid_t c_fd;
			c_fd=fork();
	
			if(c_fd >0)
			{
				if(cmd_c>=1)
				{
					close(fd[1]);
					dup2(fd[0],0);
					close(fd[0]);
					i++;
				}
				if(cmd_c == 0)
				{
					for(int i=0;i<argc;i++)
						wait(NULL);
				}
			}
			else if(c_fd == 0)
			{
				close(fd[0]);
				if(cmd_c>=1)	
				{
					dup2(fd[1],1);
				}
				close(fd[1]);
				execvp(argv[cmd_p[i]],argv+cmd_p[i]);	
			}
		}
	}
	else if(pipe_flag ==0)
	{
		pid_t pid = fork();

    		if(pid == 0)
    		{
        		execvp(argv[0], argv);
        		perror("execvp");
        		exit(1);
    		}
		else
			wait(NULL)
	}
	dup2(std_in,0);
	dup2(std_out,1);
}

// Function to print the stopped process list
void print_list()
{
	struct input *temp=head;
	    while (temp)		
	    {
		    printf("%d  ", temp -> pid);
		    printf("%s  \n", temp->command);
		    temp = temp -> link;
	    }	
}

// Function to delete the last stopped process
void delete_first()
{
	struct input *temp=NULL;
	if(head!=NULL)
	    {
		temp = head;
        	head = temp->link;
        	free(temp);
	    }
}
