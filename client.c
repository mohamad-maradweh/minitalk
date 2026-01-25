#include "minitalk42.h"


volatile sig_atomic_t flag = 0;
int ft_atoi(const char* str)
{
    int i = 0;
    int sign = 1;
    int result = 0;

    while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
        i++;
    if (str[i] == '-' || str[i] == '+') {
        if (str[i] == '-')
            sign = -1;
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result * sign;
}

int main(int argc,char* argv[]) 
{
    if(argc != 3)
    {
       write(2, "Invalid num arguments\n", 34);
        return 1;
    }
    pid_t PID =  ft_atoi(argv[1]);
    if(PID <= 0)
    {
        write(2, "Invalid PID\n", 13);
        return 1;
    }
    int i ;

    i = 0;
    while (message[i]) 
    {
        char bit ;
        int check = 0;
        flag = 0;
        bit = (message[i] >> i) & 1;
        if (bit == 1)
            check = kill(PID, SIGUSR1);
        else
            check = kill(PID, SIGUSR2);
        if(check == -1)
        {
            write(2, "Error sending signal\n", 21);
            return 1;
        }
        usleep(500);
        if(flage == 0)
            pause();
        i++;
    }
    return 0;
}
