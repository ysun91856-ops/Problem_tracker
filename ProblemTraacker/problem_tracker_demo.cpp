#include "menu.h"

int main()
{
    Problem_Tracker tracker;
    tracker.Load_File();
    tracker.Load_Categories();

    Run_Menu(tracker);
    return 0;
}

