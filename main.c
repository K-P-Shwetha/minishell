
/*
	This project implements a Mini Shell in C that supports the execution of internal and external Linux commands. It provides features such as command parsing, piping, foreground/background process management, job control, signal handling, and customizable shell prompts. The shell uses system calls like `fork()`, `execvp()`, `waitpid()`, `pipe()`, and `dup2()` to create a simplified command-line environment similar to a Linux terminal.
	
 */


#include"mini.h"
pid_t pid;
char prompt_str[25]="minishell:~",input_str[25],dir[100];
struct input *head=NULL;

void main()
{
	prompt(prompt_str,input_str);
}

// Function to handle the signals in parent 
void signal_handler(int signum)
{
	if(signum == 2)
	{
		printf("\n");
	}
	else if(signum == 20)
	{
		printf("\n");
	}
}

// Function to run minishell, and execute commands
void prompt(char *str,char *i_str)
{
	while(1)
	{
		signal(SIGINT,signal_handler);
		signal(SIGTSTP,signal_handler);
		printf(ANSI_COLOR_GREEN"%s"ANSI_COLOR_RESET,str);
		printf(ANSI_COLOR_BLUE"%s $"ANSI_COLOR_RESET,dir); 
		scanf("%[^\n]",i_str);
		getchar();
		if(!strncmp(i_str,"PS1=",4))
		{
			if(i_str[4]!= ' ')
			{
				strcpy(str,&i_str[4]);
			}
			else
			{
				printf("Prompt name out of order\n");
				return 0;
			}
		}
		else
		{
			char *cmd=get_command(i_str);
		//	printf("%s\n",cmd);
			int ret=check_command_type(cmd);
			if (ret == BUILTIN)
		   	{
				execute_internal_commands(input_str);	
		   	}
		   	else if(ret == EXTERNAL)
		   	{
				pid=fork();
				int status;
				if(pid>0)
				{
					waitpid(pid,&status,WUNTRACED);
					if(WSTOPSIG(status)==SIGTSTP)
					{
						struct input *new=malloc(1*sizeof(struct input));
						strcpy(new->command,input_str);
						new->pid=pid;
						new->link=head;
						head=new;
						printf("[%d] ",new->pid);
						printf("%s \n",new->command);
					}
				}
				else if(pid==0)
				{
					signal(SIGINT,SIG_DFL);
					signal(SIGTSTP,SIG_DFL);
					execute_external_commands(input_str);
					exit(0);
				}
		  	}
			else
				printf("Command '%s' not found\n",cmd);
		}
		i_str[0]=0;
		
	}
}
