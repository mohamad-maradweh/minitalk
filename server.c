#include "minitalk42.h"

volatile sig_atomic_t flag = 0;
static char character;
void handler(int signumber)
{
    static int bit_index = 0;
   if(signumber == SIGUSR1)
         character |= (1 << bit_index);
    else if(signumber == SIGUSR2)
         character &= ~(1 << bit_index);
    bit_index++;
    if (bit_index == 8) 
    {
        write(1, &character, 1);
        bit_index = 0;
        character = 0;
    }

}
int main()
{
    int chech;

    check = 0
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = &handler;
    sa.sa_flags = SA_RESTART;
    check =sigaction(SIGUSR1, &sa, NULL);
    check =sigaction(SIGUSR2, &sa, NULL);
    check = sigaction(SA_SIGINFO, &sa, NULL);
    if(check == -1)
    {
        write(2, "Error setting up signal handlers\n", 34);
        return 1;
    }
    while (1)
        pause(); // Wait for signals
    
    
}