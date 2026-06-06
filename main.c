#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    int age;
    float salary;
};

struct Employee employees[100];
int count = 0;

void addEmployee();
void displayEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();
void saveEmployees();
void loadEmployees();

int main()
{
    loadEmployees();

    int choice;

    while(1)
    {
        printf("\n");
        printf("\n===== EMPLOYEE MANAGEMENT SYSTEM =====");
        printf("\n1. Add Employee");
        printf("\n2. Display Employees");
        printf("\n3. Search Employee");
        printf("\n4. Update Employee");
        printf("\n5. Delete Employee");
        printf("\n6. Save Records");
        printf("\n7. Exit");

        printf("\nEnter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                displayEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                updateEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 6:
                saveEmployees();
                break;

            case 7:
                saveEmployees();
                exit(0);

            default:
                printf("\nInvalid Choice");
        }
    }
}

void addEmployee()
{
    printf("\nEnter Employee ID: ");
    scanf("%d",&employees[count].id);

    printf("Enter Name: ");
    scanf("%s",employees[count].name);

    printf("Enter Age: ");
    scanf("%d",&employees[count].age);

    printf("Enter Salary: ");
    scanf("%f",&employees[count].salary);

    count++;

    printf("\nEmployee Added Successfully");
}

void displayEmployees()
{
    int i;

    if(count == 0)
    {
        printf("\nNo Records Found");
        return;
    }

    for(i=0;i<count;i++)
    {
        printf("\n----------------------");

        printf("\nID: %d",employees[i].id);

        printf("\nName: %s",employees[i].name);

        printf("\nAge: %d",employees[i].age);

        printf("\nSalary: %.2f",
               employees[i].salary);

        printf("\n----------------------");
    }
}

void searchEmployee()
{
    int id;
    int i;

    printf("\nEnter Employee ID: ");
    scanf("%d",&id);

    for(i=0;i<count;i++)
    {
        if(employees[i].id == id)
        {
            printf("\nEmployee Found");

            printf("\nName: %s",
                    employees[i].name);

            printf("\nAge: %d",
                    employees[i].age);

            printf("\nSalary: %.2f",
                    employees[i].salary);

            return;
        }
    }

    printf("\nEmployee Not Found");
}

void updateEmployee()
{
    int id;
    int i;

    printf("\nEnter Employee ID: ");
    scanf("%d",&id);

    for(i=0;i<count;i++)
    {
        if(employees[i].id == id)
        {
            printf("\nEnter New Salary: ");
            scanf("%f",&employees[i].salary);

            printf("\nUpdated Successfully");

            return;
        }
    }

    printf("\nEmployee Not Found");
}

void deleteEmployee()
{
    int id;
    int i,j;

    printf("\nEnter Employee ID: ");
    scanf("%d",&id);

    for(i=0;i<count;i++)
    {
        if(employees[i].id == id)
        {
            for(j=i;j<count-1;j++)
            {
                employees[j] =
                employees[j+1];
            }

            count--;

            printf("\nDeleted Successfully");

            return;
        }
    }

    printf("\nEmployee Not Found");
}
void saveEmployees()
{
    FILE *fp;

    fp = fopen("employees.dat","wb");

    if(fp == NULL)
    {
        printf("\nError Saving File");
        return;
    }

    fwrite(
        employees,
        sizeof(struct Employee),
        count,
        fp
    );

    fclose(fp);

    printf("\nRecords Saved");
}

void loadEmployees()
{
    FILE *fp;

    fp = fopen("employees.dat","rb");

    if(fp == NULL)
    {
        return;
    }

    count =
    fread(
        employees,
        sizeof(struct Employee),
        100,
        fp
    );

    fclose(fp);
}