/*
  ░██████     ░███    ░███    ░██ ░██████████░██████████     ░██████  ░██     ░██    ░███    ░█████████  ░██████████
 ░██   ░██   ░██░██   ░████   ░██     ░██        ░██        ░██   ░██ ░██     ░██   ░██░██   ░██     ░██     ░██    
░██         ░██  ░██  ░██░██  ░██     ░██        ░██       ░██        ░██     ░██  ░██  ░██  ░██     ░██     ░██    
░██  █████ ░█████████ ░██ ░██ ░██     ░██        ░██       ░██        ░██████████ ░█████████ ░█████████      ░██    
░██     ██ ░██    ░██ ░██  ░██░██     ░██        ░██       ░██        ░██     ░██ ░██    ░██ ░██   ░██       ░██    
 ░██  ░███ ░██    ░██ ░██   ░████     ░██        ░██        ░██   ░██ ░██     ░██ ░██    ░██ ░██    ░██      ░██    
  ░█████░█ ░██    ░██ ░██    ░███     ░██        ░██         ░██████  ░██     ░██ ░██    ░██ ░██     ░██     ░██    
                                                                                                                    
By: Izzah Malik and Nicholas Collary
Assignment 2 - Gantt Chart Generator
COMP10050 - 2026
*/

#include <stdio.h> // I/O library used for printf, scanf
#include <stdlib.h>// used for system() to clear the screen
#include <string.h>// used for strcmp, strcpy, strlen

#define MAX_TASKS 10 // maximum number of tasks the gantt chart can hold
#define MAX_NAME_LENGTH 50 // maximum number of characters a task name can be
#define MAX_DEPENDENCIES 10 // maximum number of dependencies a task can have

// enums for months to represent months as named constants instead of raw numbers
enum Month { // JAN = 1 means January is month 1, FEB = 2 automatically, and so on
    JAN = 1, FEB, MAR, APR, MAY, JUN,
    JUL, AUG, SEP, OCT, NOV, DEC
};

// struct to represent a single task in the gantt chart
typedef struct { // each task has a name, a start and end month, and a list of dependencies
    char name[MAX_NAME_LENGTH];
    int startMonth;
    int endMonth;
    int dependencies[MAX_DEPENDENCIES]; // array of task indices this task depends on
    int numDependencies; // how many dependencies this task actually has
} Task;

// preprocessor directive to define the correct screen clear command
#ifdef _WIN32//"cls" is used on Windows, "clear" is used on Mac/Linux
    #define CLEAR "cls"
#else
    #define CLEAR "clear"
#endif

// function declarations these tell the compiler what functions exist before they are defined
// this allows us to calll them in main()
void displayGantt(Task tasks[], int numTasks);
void displayMenu();
void getTestData(Task tasks[], int *numTasks);// loads premade test data
void getUserInput(Task tasks[], int *numTasks);// gets task daata from user
void editTask(Task tasks[], int numTasks);// edits an existing task
void testDependencies(Task tasks[], int numTasks, int taskId, int visited[]); // recursively tests for circular dependencies
int findTaskByName(Task tasks[], int numTasks, char *name); // finds a task by its name

int main(void) {
    Task tasks[MAX_TASKS];
    int numTasks = 0; // counter for how many tasks have been added, starts at 0
    char choice[10]; // stores the user's menu choice (edit, test, quit)
    char testChoice[10]; // stores whether the user wants test data or their own
    
    printf("Welcome to the Gantt Generator\n");
    printf("Would you like to use the test example or create your own Gantt from scratch? (yes or no)\n");
    scanf("%s", testChoice); // read user's answer into testChoice
    
    if (strcmp(testChoice, "yes") == 0) {// if the user typed "yes", load the premade test data
        getTestData(tasks, &numTasks);
    } else {// otherwise, ask the user to enter their own tasks
        getUserInput(tasks, &numTasks);
    }
    
    // main loop keeps the program running until the user types "quit"
    while (1) {
        system(CLEAR); // clear the screen before displaying the chart
        displayGantt(tasks, numTasks);
        displayMenu();
        scanf("%s", choice);
        
        if (strcmp(choice, "edit") == 0) { // if the user typed "edit", call the editTask function
            editTask(tasks, numTasks);
        } 
        else if (strcmp(choice, "test") == 0) {
            char taskName[MAX_NAME_LENGTH]; // stores the task name to test
            printf("Pls enter the task name to test\n");
            scanf("%s", taskName); // read the taask name from the user
            
            int taskId = findTaskByName(tasks, numTasks, taskName); // find the index of the task with the given name

            if (taskId != -1) { // if the task was found (findTaskByName returns -1 if not found)
                int visited[MAX_TASKS] = {0}; // array to track visited tasks, all set to 0 (unvisited)
                testDependencies(tasks, numTasks, taskId, visited); // recursively test for circular dependencies
                printf("\n");
            } else {
                printf("Task not found\n");
            }
            
            printf("\nPress Enter to continue");
            getchar(); //consume the newline character left in the buffer by scanf
            getchar();// wait for the user to press Enter
        } 
        else if (strcmp(choice, "quit") == 0) { // if the user typed quit then print goodbye and break out of the loop
            printf("Goodbye :)\n");
            break; // exit the while loop,ending the program
        }
    }
    
    return 0;// return 0 to indicate the program finished successfully
}

// display the gantt chart to the terminal

void displayGantt(Task tasks[], int numTasks) { // tasks[] is the array of all tasks, numTasks is how many tasks there are
    int i, j, k;
    
    printf("\n\t\t    | Jan | Feb | Mar | Apr | May | Jun | Jul | Aug | Sep | Oct | Nov | Dec | Dependencies\n");
    printf("-------------------------------------------------------------------------------------------------\n");
    
    for (i = 0; i < numTasks; i++) { // loop through each task and print its row
        // print task name
        printf("%s", tasks[i].name);
        
        // print spaces after the name to align all the month columns. 20 - the length of the name gives us the right amount of spae
        for (k = 0; k < (20 - strlen(tasks[i].name)); k++) {
            printf(" ");
        }
        printf("|");
        
        // loop through all 12 months
        for (j = 1; j <= 12; j++) {
            if (j >= tasks[i].startMonth && j <= tasks[i].endMonth) { // if this month is within the task's start and end month, print XXX
                printf(" XXX |");
            } else { // otherwise print empty space to show the task is not active this month
                printf("     |");
            }
        }
        
        //print the dependency numbers at the end of the row. we add 1 to convert from 0-indexed back to 1-indexed for display
        for (k = 0; k < tasks[i].numDependencies; k++) {
            printf(" %d", tasks[i].dependencies[k] + 1);
        }
        printf("\n");
    }
}

void displayMenu() { //displays the menu options to the user
    printf("\nIf you wish to edit the Gantt please type 'edit' / ");
    printf("If you wish to run a test, type 'test' or to exit type 'quit' ");
    printf("and then press enter to execute your option.\n");
}

// loads premade test data into the tasks array
void getTestData(Task tasks[], int *numTasks) {// tasks[] is the array to load into, *numTasks is a pointer so we can updatecount
    *numTasks = 10; //pointer to update the value
    
    strcpy(tasks[0].name, "Bins"); // strcpy copies the string into the name field (cant use = for strings in C)
    tasks[0].startMonth = JAN;
    tasks[0].endMonth = MAR;
    tasks[0].numDependencies = 0;
    
    strcpy(tasks[1].name, "Filing");
    tasks[1].startMonth = MAR;
    tasks[1].endMonth = APR;
    tasks[1].numDependencies = 1;
    tasks[1].dependencies[0] = 0;
    
    strcpy(tasks[2].name, "Printing");
    tasks[2].startMonth = APR;
    tasks[2].endMonth = MAY;
    tasks[2].numDependencies = 2;
    tasks[2].dependencies[0] = 0;
    tasks[2].dependencies[1] = 1;
    
    strcpy(tasks[3].name, "Washing");
    tasks[3].startMonth = MAY;
    tasks[3].endMonth = AUG;
    tasks[3].numDependencies = 1;
    tasks[3].dependencies[0] = 1;
    
    strcpy(tasks[4].name, "Hovering");
    tasks[4].startMonth = JUL;
    tasks[4].endMonth = AUG;
    tasks[4].numDependencies = 3;
    tasks[4].dependencies[0] = 0;
    tasks[4].dependencies[1] = 1;
    tasks[4].dependencies[2] = 2;
    
    strcpy(tasks[5].name, "Moping");
    tasks[5].startMonth = AUG;
    tasks[5].endMonth = SEP;
    tasks[5].numDependencies = 3;
    tasks[5].dependencies[0] = 0;
    tasks[5].dependencies[1] = 3;
    tasks[5].dependencies[2] = 4;
    
    strcpy(tasks[6].name, "Cleaning");
    tasks[6].startMonth = SEP;
    tasks[6].endMonth = OCT;
    tasks[6].numDependencies = 1;
    tasks[6].dependencies[0] = 5;
    
    strcpy(tasks[7].name, "Cooking");
    tasks[7].startMonth = OCT;
    tasks[7].endMonth = NOV;
    tasks[7].numDependencies = 4;
    tasks[7].dependencies[0] = 1;
    tasks[7].dependencies[1] = 2;
    tasks[7].dependencies[2] = 4;
    tasks[7].dependencies[3] = 6;
    
    strcpy(tasks[8].name, "Salting");
    tasks[8].startMonth = NOV;
    tasks[8].endMonth = DEC;
    tasks[8].numDependencies = 1;
    tasks[8].dependencies[0] = 7;
    
    strcpy(tasks[9].name, "Eating");
    tasks[9].startMonth = DEC;
    tasks[9].endMonth = DEC;
    tasks[9].numDependencies = 2;
    tasks[9].dependencies[0] = 7;
    tasks[9].dependencies[1] = 8;
}

//gets task data from the user n stores it in the tasks array
void getUserInput(Task tasks[], int *numTasks) { // tasks[] is the array to store tasks in, *numTasks is a pointer so we can update count
    int i, j; // loop counters - i for tasks, j for dependencies
    
    printf("How many tasks would you like to add? (1-10)\n");
    scanf("%d", numTasks); // read directly into numTasks pointer to update value
    
    for (i = 0; i < *numTasks; i++) {
        printf("\nPlease enter the task name\n");
        scanf("%s", tasks[i].name);
        
        printf("Start month (1-12):\n");
        scanf("%d", &tasks[i].startMonth);
        
        printf("End month (1-12):\n");
        scanf("%d", &tasks[i].endMonth);
        
        printf("Enter how many dependencies this task has\n");
        scanf("%d", &tasks[i].numDependencies);
        
        for (j = 0; j < tasks[i].numDependencies; j++) { // loop through each dependency and get the task number from the user
            printf("Enter dependent task number\n");
            scanf("%d", &tasks[i].dependencies[j]);
            tasks[i].dependencies[j]--;  // convert from 1indexed (user input) to 0indexed (array storage)
        }
    }
}

// edit  an existing task in the tasks array
void editTask(Task tasks[], int numTasks) { // tasks[] is the array of all tasks, numTasks is how many tasks there are
    char taskName[MAX_NAME_LENGTH];
    int taskIndex, i;//taskIndex is the index of the found task, i is a loop counter
    
    printf("\nPlease enter the task name you wish to change\n");
    scanf("%s", taskName);
    
    taskIndex = findTaskByName(tasks, numTasks, taskName); // find the index of the task with th given name
    
    if (taskIndex == -1) { //if the task was not found, print an error and return to the menu
        printf("task not in selection... try again\n");
        printf("\nPress Enter to continue");
        getchar();
        getchar();
        return;//exit function eearly, going back to the main loop
    }
    
    printf("\nPlease enter the new task name or write its old one\n");// task was found ,ask the user for the new details
    scanf("%s", tasks[taskIndex].name);
    
    printf("Start month (1-12):\n");
    scanf("%d", &tasks[taskIndex].startMonth);
    
    printf("End month (1-12):\n");
    scanf("%d", &tasks[taskIndex].endMonth);
    
    printf("Enter how many dependencies this task has\n");
    scanf("%d", &tasks[taskIndex].numDependencies);
    
    for (i = 0; i < tasks[taskIndex].numDependencies; i++) {
        printf("Enter dependency %d:\n", i + 1);
        scanf("%d", &tasks[taskIndex].dependencies[i]);
        tasks[taskIndex].dependencies[i]--;  // convert to 0-indexed
    }
    
    printf("\nTask updated!\n");
    printf("Press Enter to continue");
    getchar();
    getchar();
}



// recursive function to test for circular dependencies using depth first search (DFS)
// tasks[] is the array of all tasks, numTasks is how many tasks there are
// taskId is the index of the task currently being checked
// visited[] tracks which tasks have already been visited in the current chain

void testDependencies(Task tasks[], int numTasks, int taskId, int visited[]) {
    int i, dep; //i is loop counter, dep stores the current dependency index
    
    printf("%d -> ", taskId + 1); //print the current task number (add 1 to convert from 0indexed)
    visited[taskId] = 1;//mark this task as visited in the current chain
    
    // loop through each dependency of the current task
    for (i = 0; i < tasks[taskId].numDependencies; i++) {
        dep = tasks[taskId].dependencies[i]; // get the index of the dependency
        

        // if this dependency has already been visited in the current chain,
        // we have found a circular dependency -> print warning and stop
        if (visited[dep] == 1) {
            printf("( !!!!!!!!!! warning potential circular dependency !!!!!!!!!!!!!)\n");
            printf("!!! Circular Dependency Found !!!\n");
            return; // stop recursing we found the problem
        }

        // if this dependency has not been visited yet, recurse into it
        // this is the depth first search wego as deep as possible before backtracking
        if (visited[dep] == 0) {
            testDependencies(tasks, numTasks, dep, visited);
        }
    }
    
    visited[taskId] = 0;  // backtrack. unmark this task so other chains can visit it
}



// search for a task by name and return its index in the tasks array
// tasks[] is the array of all tasks, numTasks is how many tasks there are
// *name is the name to search for
// returns the index of the task if found, or -1 if not found
int findTaskByName(Task tasks[], int numTasks, char *name) {
    int i;
    for (i = 0; i < numTasks; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}
