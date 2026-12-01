// idk todo app ig
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

// All files aside from the app are stored as so
// Data = /Users/carl/todo.txt

// Adds a new line with the input given
void append(char input[])
{
    // a+ makes it work for both appending and reading
    FILE *file = fopen("/Users/carl/todo.txt", "a+");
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
    FILE *file = fopen("/Users/carl/todo.txt", "w");
    if (file == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    fopen("/Users/carl/todo.txt", "w");
    printf("The file is now blank\n");
}

void read_own()
{
    printf("This contents of the file are:\n");
    FILE *file = fopen("/Users/carl/todo.txt", "r");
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
    FILE *file = fopen("/Users/carl/todo.txt", "r");
    FILE *temp = fopen("/Users/carl/temp.txt", "w");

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

    // Holy spagetti code
    FILE *temp_2 = fopen("/Users/carl/temp.txt", "r+");

    fseek(temp_2, 0, SEEK_END);
    long temp_2_size = ftell(temp_2);

    if (temp_2_size > 0)
    {
        fseek(temp_2, -1, SEEK_END);

        if (fgetc(temp_2) == '\n')
        {
            ftruncate(fileno(temp_2), temp_2_size - 1);
        }
    }

    remove("/Users/carl/todo.txt");
    rename("/Users/carl/temp.txt", "/Users/carl/todo.txt");
}

void edit(int line, char input[])
{
    FILE *file = fopen("/Users/carl/todo.txt", "r");
    FILE *temp = fopen("/Users/carl/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening file!\n");

        if (file != NULL)
            fclose(file);

        if (temp != NULL)
            fclose(temp);

        exit(1);
    }

    // initialising values
    char buffer[256];
    int current_line = 0;
    bool found = false;

    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        if (current_line == line)
        {
            fprintf(temp, "%s", input);
            // Preserve the original line ending
            // strchr searches a string for a char
            if (strchr(buffer, '\n') != NULL)
            {
                fputc('\n', temp);
            }
            found = true;
        }
        else
        {
            fputs(buffer, temp);
        }

        current_line++;
    }

    // Handle outof bounds input
    // ! revereses a bools value
    if (!found)
    {
        printf("Line %d does not exist!\n", line);
    }

    fclose(file);
    fclose(temp);

    if (found)
    {
        remove("/Users/carl/todo.txt");
        rename("/Users/carl/temp.txt", "/Users/carl/todo.txt");
    }
    else
    {
        remove("/Users/carl/temp.txt");
    }
}

void version()
{
    printf("You have ttdl (Terminal ToDo List) installed, no idea what version.\n");
    printf("Thanks for using this, you are a real one.\n");
    printf("Source = https://github.com/CarlBranderBallhausen/just-for-fun");
}

int string_to_numer(char input[])
{
    char *endptr;
    int output = strtol(input, &endptr, 10);

    // endptr is where it fails, if it works it will be empty.
    if (*endptr != '\0')
    {
        printf("Failed to validate string to number (This is bad)\n");
        exit(1);
    }
    return output;
}

// argc is the number of aguments, argv is an array of strings
int main(int argc, char *argv[])
{
    /* TODO:
     * Sorting
     * Priority?
     */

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
            read_own();
        }
        else if (strcmp(argv[i], "-rl") == 0)
        {
            i++;
            // We see if its even valid.
            if (i >= argc)
            {
                printf("Please give -rl a input\n");
                exit(1);
            }
            remove_line(string_to_numer(argv[i]));
        }
        else if (strcmp(argv[i], "-e") == 0)
        {
            i++;
            // We see if its even valid.
            if (i >= argc)
            {
                printf("Please give -e a input\n");
                exit(1);
            }
            edit(string_to_numer(argv[i]), argv[i + 1]);
            i++;
        }
        else if (strcmp(argv[i], "-v") == 0)
        {
            version();
        }
    }
    printf("\n");

    return 0;
}
