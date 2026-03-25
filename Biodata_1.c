#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char name[100];
    int age;
    char address[100];
    char phone[20];
    char email[50];
    char gender;
    char hobby[100];
    char favorite_food[100];
} Biodata;

void login();
void inputBiodata(Biodata data[], int *jum);
void saveBiodata(Biodata data[], int jum);
int loadBiodata(Biodata data[]);
void printBiodata(Biodata data[], int i);

int main()
{
    Biodata data[100];
    int jum = 0;
    int option;

    login();
    jum = loadBiodata(data);

    do
    {
        printf("\n===== MENU =====\n");
        printf("1. Input Biodata\n");
        printf("2. View Biodata\n");
        printf("3. Exit\n");
        printf("Choose: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            inputBiodata(data, &jum);
            saveBiodata(data, jum);
            break;

        case 2:
            if (jum == 0)
            {
                printf("No data\n");
            }
            else
            {
                for (int i = 0; i < jum; i++)
                {
                    printf("\nData ke-%d\n", i + 1);
                    printBiodata(data, i);
                }
            }
            break;

        case 3:
            printf("Exit\n");
            break;

        default:
            printf("Invalid\n");
        }

    } while (option != 3);

    return 0;
}

void login()
{
    char user[100], pass[100];
    int retry = 0;

    while (retry < 3)
    {
        printf("Username: ");
        scanf(" %[^\n]", user);

        printf("Password: ");
        scanf(" %[^\n]", pass);

        if (strcmp(user, "admin") == 0 && strcmp(pass, "admin123") == 0)
        {
            printf("Login success\n");
            return;
        }
        else
        {
            printf("Wrong login\n");
            retry++;
        }
    }

    printf("Access denied\n");
    exit(0);
}

void inputBiodata(Biodata data[], int *jum)
{
    printf("Name: ");
    scanf(" %[^\n]", data[*jum].name);

    printf("Age: ");
    scanf("%d", &data[*jum].age);

    printf("Address: ");
    scanf(" %[^\n]", data[*jum].address);

    printf("Phone: ");
    scanf(" %[^\n]", data[*jum].phone);

    printf("Email: ");
    scanf(" %[^\n]", data[*jum].email);

    do
    {
        printf("Gender (M/F): ");
        scanf(" %c", &data[*jum].gender);

        if (data[*jum].gender != 'M' && data[*jum].gender != 'F')
        {
            printf("Invalid\n");
        }

    } while (data[*jum].gender != 'M' && data[*jum].gender != 'F');

    printf("Hobby: ");
    scanf(" %[^\n]", data[*jum].hobby);

    printf("Favorite Food: ");
    scanf(" %[^\n]", data[*jum].favorite_food);

    (*jum)++;
}

void saveBiodata(Biodata data[], int jum)
{
    FILE *f = fopen("biodata1.txt", "w");

    for (int i = 0; i < jum; i++)
    {
        fprintf(f, "%s\n", data[i].name);
        fprintf(f, "%d\n", data[i].age);
        fprintf(f, "%s\n", data[i].address);
        fprintf(f, "%s\n", data[i].phone);
        fprintf(f, "%s\n", data[i].email);
        fprintf(f, "%c\n", data[i].gender);
        fprintf(f, "%s\n", data[i].hobby);
        fprintf(f, "%s\n", data[i].favorite_food);
    }

    fclose(f);
}

int loadBiodata(Biodata data[])
{
    FILE *f = fopen("biodata1.txt", "r");
    int i = 0;

    if (f == NULL)
        return 0;

    while (fscanf(f, " %[^\n]", data[i].name) != EOF)
    {
        fscanf(f, "%d", &data[i].age);
        fscanf(f, " %[^\n]", data[i].address);
        fscanf(f, " %[^\n]", data[i].phone);
        fscanf(f, " %[^\n]", data[i].email);
        fscanf(f, " %c", &data[i].gender);
        fscanf(f, " %[^\n]", data[i].hobby);
        fscanf(f, " %[^\n]", data[i].favorite_food);
        i++;
    }

    fclose(f);
    return i;
}

void printBiodata(Biodata data[], int i)
{
    printf("Name: %s\n", data[i].name);
    printf("Age: %d\n", data[i].age);
    printf("Address: %s\n", data[i].address);
    printf("Phone: %s\n", data[i].phone);
    printf("Email: %s\n", data[i].email);
    printf("Gender: %c\n", data[i].gender);
    printf("Hobby: %s\n", data[i].hobby);
    printf("Favorite Food: %s\n", data[i].favorite_food);
}