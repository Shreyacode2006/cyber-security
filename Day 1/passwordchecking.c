#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8


int isPasswordReused(char password[])
{
    FILE *fp;
    char oldPassword[100];

    fp = fopen("passwords.txt", "r");

    if (fp == NULL)
        return 0;

    while (fgets(oldPassword, sizeof(oldPassword), fp))
    {
        oldPassword[strcspn(oldPassword, "\n")] = '\0';

        if (strcmp(oldPassword, password) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}


void savePassword(char password[])
{
    FILE *fp;

    fp = fopen("passwords.txt", "a");

    if (fp != NULL)
    {
        fprintf(fp, "%s\n", password);
        fclose(fp);
    }
}


void suggestPassword(char password[])
{
    printf("\nSuggested Strong Password:\n");
    printf("%s@2026#A\n", password);
}


void checkPassword(char password[])
{
    int upper = 0, lower = 0, digit = 0, special = 0;
    int length = strlen(password);

    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
            upper++;
        else if (islower(password[i]))
            lower++;
        else if (isdigit(password[i]))
            digit++;
        else
            special++;
    }

    printf("\n------ Password Report ------\n");
    printf("Password Length : %d\n", length);

    if (length >= MIN_LENGTH)
        printf("Length Check    : Passed\n");
    else
        printf("Length Check    : Failed (Minimum 8 characters)\n");

    printf("Uppercase       : %s\n", upper ? "Yes" : "No");
    printf("Lowercase       : %s\n", lower ? "Yes" : "No");
    printf("Digits          : %s\n", digit ? "Yes" : "No");
    printf("Special Char    : %s\n", special ? "Yes" : "No");

    if (isPasswordReused(password))
    {
        printf("Uniqueness      : Failed (Password already used)\n");
    }
    else
    {
        printf("Uniqueness      : Passed\n");
    }

    int score = 0;

    if (length >= 8)
        score++;
    if (upper)
        score++;
    if (lower)
        score++;
    if (digit)
        score++;
    if (special)
        score++;

    printf("\nPassword Strength : ");

    if (score <= 2)
        printf("WEAK\n");
    else if (score <= 4)
        printf("MEDIUM\n");
    else
        printf("STRONG\n");

    if (score < 5)
    {
        suggestPassword(password);
    }

    if (!isPasswordReused(password))
    {
        savePassword(password);
    }
}

int main()
{
    char password[100];

    printf("=====================================\n");
    printf(" PASSWORD STRENGTH EVALUATION TOOL\n");
    printf("=====================================\n");

    printf("\nEnter Password: ");
    scanf("%99s", password);

    checkPassword(password);

    return 0;
}