#include "minitalk42.h"
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

volatile sig_atomic_t flag = 0;
static void handler(int signumber)
{
    static int bit_count = 0;
    static char current_char = 0;

    if (signumber == SIGUSR1)
    {
        current_char = (current_char << 1) | 1; // Set bit to 1
    }
    else if (signumber == SIGUSR2)
    {
        current_char = (current_char << 1); // Set bit to 0
    }
    bit_count++;

    if (bit_count == 8)
    {
        write(1, &current_char, 1); // Output the character
        bit_count = 0;
        current_char = 0;
    }
}
static void ft_putnbr(int n, int fd)
{
    char c;
    if(n >= 10)
    {
        ft_putnbr_fd(n / 10, fd);
    }
    c = (n % 10) + '0';
    write(fd, &c, 1);
}
int main()
{
    write(1, "Server PID: ", 13);
    ft_putnbr_fd(getpid(), 1);
    write(1, "\n", 1);
    struct sigaction sa;
    sa.sa_handler = &handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL); //dont care about old action
    sigaction (SA_SIGINFO, &sa, NULL);
    while (1)
    {
        pause(); //wait for signal
    }

}