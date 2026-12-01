// idk todo app ig
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Adds a new line with the input given
void append(char input[])
{
    // a+ makes it work for both appending and reading
    FILE *file = fopen("data.txt", "a+");
    if (file == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }

    // ftell checks if the fil size is 0
    if (ftell(file) == 0)
    {
        fprintf(file, "%s", input);
    }
    else
    {
        fprintf(file, "\n%s", input);
    }

    fclose(file);
}

// Writes the file if not there, wipes it, if it is.
void clean()
{
    FILE *file = fopen("data.txt", "w");
    if (file == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    fopen("data.txt", "w");
    printf("The file is now blank\n");
}

void read()
{
    printf("This contents of the file are:\n");
    FILE *file = fopen("data.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }

    int character;
    int lines = 0;
    printf("%d: ", lines);
    lines++;

    while ((character = fgetc(file)) != EOF)
    {
        printf("%c", character);
        if (character == '\n')
        {
            printf("%d: ", lines);
            lines++;
        }
    }
    fclose(file);
}

void remove_line(int line)
{
    // Opens our file for editing, also the temp one
    FILE *file = fopen("data.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }

    char buffer[256];
    int current_line = 0;

    // Gets one line of "file", stores it in "buffer" if the input it wants to give is lower than buffer
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        if (current_line != line)
        {
            fputs(buffer, temp);
        }

        current_line++;
    }

    // Close out of the program
    fclose(file);
    fclose(temp);

    // make our naming consistent
    remove("data.txt");
    rename("temp.txt", "data.txt");
}

// argc is the number of aguments, argv is an array of strings
int main(int argc, char *argv[])
{
    /* TODO:
     * Sorting
     * Editing a task
     * Priority?
     */
    printf("argc is: %d\n", argc);
    for (int i = 1; i < argc; i++)
    {
        // str compare gives 0 if true
        if (strcmp(argv[i], "-a") == 0)
        {
            // skip the next thing as it is our input for a
            i++;
            append(argv[i]);
        }
        else if (strcmp(argv[i], "-c") == 0)
        {
            clean();
        }
        else if (strcmp(argv[i], "-r") == 0)
        {
            read();
        }
        else if (strcmp(argv[i], "-rl") == 0)
        {
            i++;
            // We see if its even valid.
            if (i >= argc)
            {
                printf("Justice for -rl frfr \n");
                exit(1);
            }
            char *endptr;
            int remove_input = strtol(argv[i], &endptr, 10);

            // endptr is where it fails, if it works it will be empty.
            if (*endptr != '\0')
            {
                printf("Justice for -rl frfr \n");
                exit(1);
            }
            remove_line(remove_input);
        }
    }
    printf("\n");

    return 0;
}
