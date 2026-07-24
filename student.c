#include <stdio.h>
#include <string.h>
#include <stdlib.h>


struct Student
{
    int id;
    char name[50];
    int age;
    float marks;
};


struct Student s[100];

int count = 0;
void loadFromFile();
void saveToFile();
void menu();

int login()
{
    char username[20];
    char password[20];
    int attempt = 0;

    while(attempt < 3)
    {
        printf("Enter Username: ");
        scanf("%s", username);

        printf("Enter Password: ");
        scanf("%s", password);

        if(strcmp(username,"admin")==0 &&
           strcmp(password,"1234")==0)
        {
            printf("Login Successful!\n");
            return 1;
        }
        else
        {
            printf("Invalid Login!\n");
            attempt++;
        }
    }

    return 0;
}
void saveToFile()
{
    FILE *fp = fopen("students.txt", "w");
    if(fp == NULL)
    {
        printf("File Open Error!\n");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        fprintf(fp,"%d %s %d %.2f\n",
                s[i].id,
                s[i].name,
                s[i].age,
                s[i].marks);
    }

    fclose(fp);

    printf("Data Saved Successfully!\n");
}
void loadFromFile()
{
    FILE *fp = fopen("students.txt","r");

    if(fp == NULL)
    {
        return;
    }

    count = 0;

    while(fscanf(fp,"%d %49s %d %f",
          &s[count].id,
          s[count].name,
          &s[count].age,
          &s[count].marks)==4)
    {
        count++;
    }

    fclose(fp);
}
void addStudent()
{
    int id;
    int duplicate = 0;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++)
    {
        if(s[i].id == id)
        {
            duplicate = 1;
            break;
        }
    }

    if(duplicate)
    {
        printf("ID Already Exists!\n");
        return;
    }


    s[count].id = id;

    printf("Enter Student Name: ");
    scanf("%49s", s[count].name);

    printf("Enter Age: ");
    scanf("%d", &s[count].age);

    printf("Enter Marks: ");
    scanf("%f", &s[count].marks);


    count++;

    saveToFile();

    printf("Student Added Successfully!\n");
}
void viewStudents()
{
    if(count == 0)
    {
        printf("\nNo Student Found!\n");
        return;
    }


    printf("\n========== Student List ==========\n");

    for(int i = 0; i < count; i++)
    {
        printf("\nStudent %d\n", i + 1);

        printf("ID    : %d\n", s[i].id);
        printf("Name  : %s\n", s[i].name);
        printf("Age   : %d\n", s[i].age);
        printf("Marks : %.2f\n", s[i].marks);
    }

    printf("\n==================================\n");
}
void searchStudent()
{
    int id;
    int found = 0;

    printf("\nEnter Student ID to Search: ");
    scanf("%d", &id);


    for(int i = 0; i < count; i++)
    {
        if(s[i].id == id)
        {
            printf("\nStudent Found!\n");

            printf("ID    : %d\n", s[i].id);
            printf("Name  : %s\n", s[i].name);
            printf("Age   : %d\n", s[i].age);
            printf("Marks : %.2f\n", s[i].marks);

            found = 1;
            break;
        }
    }


    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }
}
void updateStudent()
{
    int id;
    int found = 0;

    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);


    for(int i = 0; i < count; i++)
    {
        if(s[i].id == id)
        {
            printf("\nStudent Found!\n");

            printf("Enter New Name: ");
            scanf("%49s", s[i].name);

            printf("Enter New Age: ");
            scanf("%d", &s[i].age);

            printf("Enter New Marks: ");
            scanf("%f", &s[i].marks);


            saveToFile();

            printf("\nStudent Updated Successfully!\n");

            found = 1;
            break;
        }
    }


    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }
}
void deleteStudent()
{
    int id;
    int found = 0;

    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &id);


    for(int i = 0; i < count; i++)
    {
        if(s[i].id == id)
        {
            for(int j = i; j < count - 1; j++)
            {
                s[j] = s[j + 1];
            }

            count--;

            saveToFile();

            printf("\nStudent Deleted Successfully!\n");

            found = 1;
            break;
        }
    }


    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }
}
void menu()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("     STUDENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Save Data\n");
        printf("0. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d",&choice);


        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                saveToFile();
                break;

            case 0:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    }while(choice != 0);
}
int main()
{
    if(login()==1)
    {
        printf("\nLogin Successful!\n");

        loadFromFile();

        menu();
    }
    else
    {
        printf("\nAccess Denied!\n");
    }

    return 0;
}