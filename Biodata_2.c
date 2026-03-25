#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct
{
    char accname[100];
    char accpass[100];
    char name[100];
    int age;
    char address[100];
    char phone[20];
    char email[20];
    char gender;
    char hobby[100];
    char favorite_food[100];
} Biodata;

void acc(Biodata data[], int *jum);
void menu(Biodata data[], int *jum, int *option, int *CurrentUs);
void inputBiodata(Biodata data[], int *jum);
void saveBiodata(Biodata data[], int *jum);
int loadBiodata(Biodata data[]);
void ACC(Biodata data[], int *jum, int *CurrentUs);
void PrintBiodata(Biodata data[], int *jum, int *option, int *CurrentUs);

int main()
{
    Biodata data[100];
    int jum = 0;
    int option;
    int CurrentUs;

    do
    {
        menu(data, &jum, &option, &CurrentUs);
    } while (option != 3);
}

void acc(Biodata data[], int *jum)
{
    char newname[100];
    char newpass[100];
    do
    {
        printf("Enter your account name: ");
        scanf(" %[^\n]", newname);
        printf("Enter your account password: ");
        scanf(" %[^\n]", newpass);
        if (strchr(newname, ' ') != NULL || strchr(newpass, ' ') != NULL)
        {
            printf("No spaces allowed\n");
        }
    } while (strchr(newname, ' ') != NULL || strchr(newpass, ' ') != NULL);
    strcpy(data[*jum].accname, newname);
    strcpy(data[*jum].accpass, newpass);
}

void menu(Biodata data[], int *jum, int *option, int *CurrentUs)
{
    *jum = loadBiodata(data);
    printf("\n------------------------- MENU -------------------------\n");
    printf("1. Create Account\n");
    printf("2. View Account\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
    scanf("%d", option);

    switch (*option)
    {
    case 1:
        acc(data, jum);
        inputBiodata(data, jum);
        saveBiodata(data, jum);
        PrintBiodata(data, jum, option, CurrentUs);
        *jum += 1;
        break;
    case 2:
        ACC(data, jum, CurrentUs);
        PrintBiodata(data, jum, option, CurrentUs);
        break;
    case 3:
        printf("Exiting...\n");
        break;
    default:
        printf("Invalid option. Please try again.\n");
    }
}

void inputBiodata(Biodata data[], int *jum)
{
    getchar();
    printf("Enter your name: ");
    scanf(" %[^\n]", data[*jum].name);
    printf("Enter your age: ");
    scanf("%d", &data[*jum].age);
    getchar();
    printf("Enter your address: ");
    scanf(" %[^\n]", data[*jum].address);
    printf("Enter your phone number: ");
    scanf(" %[^\n]", data[*jum].phone);
    printf("Enter your email: ");
    scanf(" %[^\n]", data[*jum].email);
    do
    {
        printf("Enter your gender (M/F): ");
        scanf(" %c", &data[*jum].gender);
        if (data[*jum].gender != 'M' && data[*jum].gender != 'F')
        {
            printf("Invalid input. Please try again >.<\n");
        }
    } while (data[*jum].gender != 'M' && data[*jum].gender != 'F');
    printf("Enter your hobby: ");
    scanf(" %[^\n]", data[*jum].hobby);
    printf("Enter your favorite food: ");
    scanf(" %[^\n]", data[*jum].favorite_food);
}

void saveBiodata(Biodata data[], int *jum)
{
    FILE *file = fopen("biodata.txt", "a");
    if (file == NULL)
    {
        file = fopen("biodata.txt", "w");
    }
    fprintf(file, "%s %s\n", data[*jum].accname, data[*jum].accpass);
    fprintf(file, "Name: %s\n", data[*jum].name);
    fprintf(file, "Age: %d\n", data[*jum].age);
    fprintf(file, "Address: %s\n", data[*jum].address);
    fprintf(file, "Phone: %s\n", data[*jum].phone);
    fprintf(file, "Email: %s\n", data[*jum].email);
    fprintf(file, "Gender: %c\n", data[*jum].gender);
    fprintf(file, "Hobby: %s\n", data[*jum].hobby);
    fprintf(file, "Favorite Food: %s\n", data[*jum].favorite_food);
    fclose(file);
}

int loadBiodata(Biodata data[])
{
    int i = 0;
    FILE *file = fopen("biodata.txt", "r");
    if (file == NULL)
    {
        printf("No biodata found.\n");
        return 0;
    }
    while (fscanf(file,
                  "%s %s\n"
                  "Name: %[^\n]\n"
                  "Age: %d\n"
                  "Address: %[^\n]\n"
                  "Phone: %[^\n]\n"
                  "Email: %[^\n]\n"
                  "Gender: %c\n"
                  "Hobby: %[^\n]\n"
                  "Favorite Food: %[^\n]\n",

                  data[i].accname,
                  data[i].accpass,
                  data[i].name,
                  &data[i].age,
                  data[i].address,
                  data[i].phone,
                  data[i].email,
                  &data[i].gender,
                  data[i].hobby,
                  data[i].favorite_food

                  ) != EOF)
    {
        i++;
    }
    fclose(file);
    return i;
}

void ACC(Biodata data[], int *jum, int *CurrentUs)
{
    int foundeku = 0;
    int retry = 0;
    char passname[100];
    char password[100];
    while (retry < 3)
    {
        do
        {
            printf("Enter your account name: ");
            scanf(" %[^\n]", passname);
            printf("Enter your account password: ");
            scanf(" %[^\n]", password);
            if (strchr(passname, ' ') != NULL|| strchr(password, ' ') != NULL)
            {
                printf("No spaces allowed\n");
            }
        } while (strchr(passname, ' ') != NULL|| strchr(password, ' ') != NULL);
        for (int i = 0; i < *jum; i++)
        {
            if (strcmp(data[i].accname, passname) == 0 && strcmp(data[i].accpass, password) == 0)
            {
                printf("Login successful!\n");
                foundeku = 1;
                *CurrentUs = i;
                retry = 3;
                break;
            }
        }
        if (!foundeku)
        {
            printf("Invalid account name or password. Please try again.\n");
            retry++;
        }
    }
}

void PrintBiodata(Biodata data[], int *jum, int *option, int *CurrentUs)
{
    switch (*option)
    {
    case 1:
        printf("Name: %s\n", data[*jum].name);
        printf("Age: %d\n", data[*jum].age);
        printf("Address: %s\n", data[*jum].address);
        printf("Phone: %s\n", data[*jum].phone);
        printf("Email: %s\n", data[*jum].email);
        printf("Gender: %c\n", data[*jum].gender);
        printf("Hobby: %s\n", data[*jum].hobby);
        printf("Favorite Food: %s\n", data[*jum].favorite_food);
        break;
    case 2:
        printf("Name: %s\n", data[*CurrentUs].name);
        printf("Age: %d\n", data[*CurrentUs].age);
        printf("Address: %s\n", data[*CurrentUs].address);
        printf("Phone: %s\n", data[*CurrentUs].phone);
        printf("Email: %s\n", data[*CurrentUs].email);
        printf("Gender: %c\n", data[*CurrentUs].gender);
        printf("Hobby: %s\n", data[*CurrentUs].hobby);
        printf("Favorite Food: %s\n", data[*CurrentUs].favorite_food);
        break;
    default:
        break;
    }
}
