#include <stdio.h> /* Include standard input/output library for functions like printf, scanf, fopen, etc. */
#include <stdlib.h>/* Include standard library for functions like exit() */
#include <string.h>/* Include string library for functions like strcmp, strlen, etc. */

struct user_register
{
    char username[50];
    char password[50];
};

struct complaint
{
    char name[50];
    char issue_type[50];
    char location[100];
    char description[200];
};

struct help_request
{
    char name[50];
    char help_type[50];
    char location[100];
    char quantity[100];
    char description[200];
};

void user_registration();
int user_login();
void complaint_submission();
void help_request_func();
void view_complain();
void view_request();

void clearInputBuffer()
{ // flushes the input buffer to prevent leftover newline characters from affecting subsequent input
    while (getchar() != '\n')
        ; // discard characters until newline is found
}

void user_registration()
{ // handles user registration by taking username and password input and saving it to a file
    struct user_register s1;
    FILE *user;
    user = fopen("user.txt", "a"); // open file in append mode to add new users without overwriting existing ones
    if (user == NULL)
    {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter your username:\n");
    scanf("%49s", s1.username); // read username input, limiting to 49 characters to prevent buffer overflow
    printf("Enter your password:\n");
    scanf("%49s", s1.password);
    if (strlen(s1.username) == 0 || strlen(s1.password) == 0)
    { // check if either username or password is empty
        printf("Username and password must not be empty. Please try again.\n");
        fclose(user);
        user_registration(); // recursively call registration again to allow user to correct input
        return;
    }
    fprintf(user, "%s %s\n", s1.username, s1.password);
    printf("Registration successful! You can now log in.\n");
    fclose(user);
}

int user_login()
{ // handles user login by taking username and password input and checking against stored credentials
    struct user_register s1, s2;
    FILE *user1;
    printf("Enter your username:\n");
    scanf("%49s", s2.username);
    printf("Enter your password:\n");
    scanf("%49s", s2.password);
    user1 = fopen("user.txt", "r"); // open file in read mode to check credentials against stored user data
    if (user1 == NULL)
    { // if file doesn't exist, it means no users are registered yet
        printf("No users registered yet. Please register first.\n");
        return 0;
    }
    while (fscanf(user1, "%49s %49s", s1.username, s1.password) == 2)
    { // read each line of the file, extracting username and password into s1 struct
        if (strcmp(s1.username, s2.username) == 0 && strcmp(s1.password, s2.password) == 0)
        { // compare input credentials with stored credentials
            printf("Welcome to SewaSetu!\n");
            fclose(user1);
            return 1; // Login successful
        }
    }
    fclose(user1);
    printf("The data you entered doesn't match our records. Please try again.\n");
    return 0;
}

void complaint_submission()
{
    struct complaint s3;
    FILE *complaint;

    clearInputBuffer(); // flush newline left by scanf("%d") in main

    printf("Enter your name: ");
    fgets(s3.name, sizeof(s3.name), stdin);
    s3.name[strcspn(s3.name, "\n")] = '\0'; // remove trailing newline from fgets input

    printf("Enter the type of issue: ");
    fgets(s3.issue_type, sizeof(s3.issue_type), stdin);
    s3.issue_type[strcspn(s3.issue_type, "\n")] = '\0';

    printf("Enter the location for your complaint: ");
    fgets(s3.location, sizeof(s3.location), stdin);
    s3.location[strcspn(s3.location, "\n")] = '\0';

    printf("Describe your complaint: ");
    fgets(s3.description, sizeof(s3.description), stdin);
    s3.description[strcspn(s3.description, "\n")] = '\0';

    complaint = fopen("complain.txt", "a");
    if (complaint == NULL)
    { // if file can't be opened for writing, print error and return
        printf("Error opening complaint file!\n");
        return;
    }
    fprintf(complaint, "Name: %s\nIssue: %s\nLocation: %s\nDescription: %s\n---\n",
            s3.name, s3.issue_type, s3.location, s3.description);
    fclose(complaint);
    printf("Your complaint has been submitted successfully.\n");
}

void help_request_func()
{
    struct help_request s4;
    FILE *help;

    clearInputBuffer();

    printf("Enter your name: ");
    fgets(s4.name, sizeof(s4.name), stdin);
    s4.name[strcspn(s4.name, "\n")] = '\0';

    printf("Enter the type of help needed: ");
    fgets(s4.help_type, sizeof(s4.help_type), stdin);
    s4.help_type[strcspn(s4.help_type, "\n")] = '\0';

    printf("Enter the location for help: ");
    fgets(s4.location, sizeof(s4.location), stdin);
    s4.location[strcspn(s4.location, "\n")] = '\0';

    printf("Enter the quantity of products required: ");
    fgets(s4.quantity, sizeof(s4.quantity), stdin);
    s4.quantity[strcspn(s4.quantity, "\n")] = '\0';

    printf("Describe your help request: ");
    fgets(s4.description, sizeof(s4.description), stdin);
    s4.description[strcspn(s4.description, "\n")] = '\0';

    help = fopen("request.txt", "a"); // open file in append mode to add new help requests without overwriting existing ones
    if (help == NULL)
    { // if file can't be opened for writing, print error and return
        printf("Error opening request file!\n");
        return;
    }
    fprintf(help, "Name: %s\nHelp Type: %s\nLocation: %s\nQuantity: %s\nDescription: %s\n---\n",
            s4.name, s4.help_type, s4.location, s4.quantity, s4.description);
    fclose(help);
    printf("Your help request has been submitted successfully.\n");
}

void view_complain()
{
    FILE *vcomplain;
    char ch;
    vcomplain = fopen("complain.txt", "r"); // open file in read mode to display complaints
    if (vcomplain == NULL)
    { // if file doesn't exist, it means no complaints have been submitted yet
        printf("No complaints found.\n");
        return;
    }
    printf("\n--- Complaints ---\n");
    while ((ch = fgetc(vcomplain)) != EOF)
    { // read file character by character until end of file is reached, printing each character to the console
        printf("%c", ch);
    }
    fclose(vcomplain);
}

void view_request()
{
    FILE *vrequest;
    char ch;
    vrequest = fopen("request.txt", "r"); // open file in read mode to display help requests
    if (vrequest == NULL)
    {
        printf("No help requests found.\n");
        return;
    }
    printf("\n--- Help Requests ---\n");
    while ((ch = fgetc(vrequest)) != EOF)
    {
        printf("%c", ch);
    }
    fclose(vrequest);
}

int main()
{
    int choice;       // variable to store user's menu choice
    int loggedIn = 0; // flag to track if user is logged in, initialized to 0 (not logged in)
    while (1)
    { // infinite loop to continuously display menu until user chooses to exit
        printf("\n\t\t\t SewaSetu\n");
        printf("1. Register User\n");
        printf("2. Login User\n");
        printf("3. Submit Complaint\n");
        printf("4. Request Help\n");
        printf("5. View Complaints\n");
        printf("6. View Help Requests\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer(); // flush newline left by scanf to prevent it from affecting subsequent input in complaint and help request functions

        switch (choice)
        { // switch statement to handle user's menu choice and call corresponding functions
        case 1:
            user_registration();
            break;
        case 2:
            loggedIn = user_login(); // if login is successful, loggedIn will be set to 1, allowing access to complaint submission and help request features
            break;
        case 3:
            if (loggedIn)
            { // only allow complaint submission if user is logged in
                complaint_submission();
            }
            else
            {
                printf("Please login first.\n");
            }
            break;
        case 4:
            if (loggedIn)
            {
                help_request_func();
            }
            else
            {
                printf("Please login first.\n");
            }
            break;
        case 5:
            view_complain();
            break;
        case 6:
            view_request();
            break;
        case 7:
            printf("Thank you for using SewaSetu!\n");
            exit(0); // exit the program when user chooses to exit
        default:
            printf("Invalid choice! Please try again.\n"); // handle invalid menu choices by prompting user to try again
        }
    }
    return 0;
}
