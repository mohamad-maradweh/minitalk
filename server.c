#include <iostream>
#include <signal.h>

void handler(int signum)
{
    // Handle the signal (e.g., print a message or update state)
    std::cout << "Received signal: " << signum << std::endl;
}
int main()
{
    
}