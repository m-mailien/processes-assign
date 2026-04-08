#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>
#include <cstring>

using namespace std;

int main()
{
    while (true)
    {
        string program;
        int count;
        char mode;

        cout << "Closh> ";
        cin >> program;

        cout << "Count> ";
        cin >> count;

        cout << "Parallel or Sequential (p/s)> ";
        cin >> mode;

        vector<pid_t> children;

        for (int i = 0; i < count; i++)
        {
            pid_t rc = fork(); 

            if (rc < 0) // error msg
            {
                cerr << "fork error" << endl;
                exit(1);
            }

            else if (rc == 0) //child
            {
                char *args[2];
                args[0] = strdup(program.c_str());
                args[1] = NULL;

                execvp(args[0], args);

                cerr << "execvp error" << endl; // if fail
                exit(1);
            }

            else //parent
            {
                if (mode == 's')
                { // wait
                    waitpid(rc, NULL, 0);
                }
                else
                { // store
                    children.push_back(rc);
                }
            }
        }
        if (mode == 'p')
        { // wait for all children
            for (pid_t child : children)
            {
                waitpid(child, NULL, 0);
            }
        }
    }
    return 0;
}