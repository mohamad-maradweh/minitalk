#include "minitalk42.h"

volatile sig_atomic_t flag = 0;

static	int ft_atoi(const char *str)
{
	long	res;
	long	i;
	long	sign;

	res = 0;
	i = 0;
	sign = 1;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = sign * -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = (res * 10) + (str[i] - '0');
		i++;
	}
	return (sign * res);
}
static void handler(int signumber)
{
    if(signumber == SIGUSR1 || signumber == SIGUSR2)
    {
        flag = 1;
    }
}

int main(int argc,char* argv[]) 
{
    if(argc != 3)
    {
       write(2, "Invalid num arguments\n", 34);
        return 1;
    }
    int PID =  ft_atoi(argv[1]);
    if(PID <= 0)
    {
        write(2, "Invalid PID\n", 13);
        return 1;
    }
    int i ;

    char* message = argv[2];
    i = 0;
    while (message[i]) 
    {
        int  j;

        j = 0;
        while(j < 8)
        {
        char bit;
        int check;
        
        check= 0;
        flag = 0;
        bit = (message[i] << j) & 1;
        if (bit == 1)
            check = kill(PID, SIGUSR1);
        else
            check = kill(PID, SIGUSR2);
        if(check == -1)
        {
            write(2, "Error sending signal\n", 21);
            return 1;
        }
        signal(SIGUSR1, handler);
        signal(SIGUSR2, handler);
        usleep(500);
        if(flag == 0)
            pause();
        j++;
        }
        i++;
    }
    return 0;
}

