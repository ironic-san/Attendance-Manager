/*
Attendance Manager
Supports:
1. Menu Driven Mode
2. Web Argument Mode
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "attendance.txt"

struct Student{
    int regNo;
    char name[26];
    int present;
    int total;
};

void addStudent(int regNo,char name[]);
void removeStudent(int regNo);
void markAttendance(int regNo,char status);
void displayStudents();
void computeAttendance();
void shortageList();
void summaryReport();

void menuMode();

int main(int argc,char *argv[])
{

    /* WEB MODE */
    if(argc > 1)
    {

        if(strcmp(argv[1],"add")==0)
        {

            int reg = atoi(argv[2]);

            char name[100]="";

            for(int i=3;i<argc;i++)
            {
                strcat(name,argv[i]);

                if(i<argc-1)
                    strcat(name," ");
            }

            addStudent(reg,name);
        }

        else if(strcmp(argv[1],"remove")==0)
        {
            removeStudent(atoi(argv[2]));
        }

        else if(strcmp(argv[1],"mark")==0)
        {
            markAttendance(atoi(argv[2]),argv[3][0]);
        }

        else if(strcmp(argv[1],"display")==0)
        {
            displayStudents();
        }

        else if(strcmp(argv[1],"attendance")==0)
        {
            computeAttendance();
        }

        else if(strcmp(argv[1],"shortage")==0)
        {
            shortageList();
        }

        else if(strcmp(argv[1],"summary")==0)
        {
            summaryReport();
        }

        return 0;
    }

    /* TERMINAL MENU MODE */

    menuMode();

    return 0;
}

void menuMode()
{

    int choice;
    int reg;
    char name[26];
    char status;

    while(1)
    {

        printf("\n===== ATTENDANCE MANAGER =====\n");

        printf("1 Add Student\n");
        printf("2 Remove Student\n");
        printf("3 Mark Attendance\n");
        printf("4 Display Students\n");
        printf("5 Compute Attendance\n");
        printf("6 Shortage List\n");
        printf("7 Summary Report\n");
        printf("8 Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);
        getchar();

        switch(choice)
        {

            case 1:

                printf("Enter RegNo: ");
                scanf("%d",&reg);
                getchar();

                printf("Enter Name (max 25 chars): ");
                fgets(name,26,stdin);

                name[strcspn(name,"\n")]=0;

                addStudent(reg,name);

                break;


            case 2:

                printf("Enter RegNo to remove: ");
                scanf("%d",&reg);

                removeStudent(reg);

                break;


            case 3:

                printf("Enter RegNo: ");
                scanf("%d",&reg);

                printf("Enter P/A: ");
                scanf(" %c",&status);

                markAttendance(reg,status);

                break;


            case 4:

                displayStudents();
                break;


            case 5:

                computeAttendance();
                break;


            case 6:

                shortageList();
                break;


            case 7:

                summaryReport();
                break;


            case 8:

                exit(0);


            default:

                printf("Invalid choice\n");
        }
    }
}
void addStudent(int regNo, char name[])
{

    struct Student s;
    FILE *fp;

    fp = fopen(FILE_NAME, "rb");

    if (fp != NULL)
    {

        while (fread(&s, sizeof(s), 1, fp))
        {
            if (s.regNo == regNo)
            {
                printf("RegNo already exists\n");
                fclose(fp);
                return;
            }
        }

        fclose(fp);
    }

    fp = fopen(FILE_NAME, "ab");

    if (fp == NULL)
    {
        printf("File error\n");
        return;
    }

    s.regNo = regNo;

    strncpy(s.name, name, 25);
    s.name[25] = '\0';

    s.present = 0;
    s.total = 0;

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Student added\n");
}

void removeStudent(int reg)
{

    struct Student s;
    int found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL)
    {
        printf("No records\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp))
    {

        if (s.regNo == reg)
        {
            found = 1;
            continue;
        }

        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found)
        printf("Student removed\n");
    else
        printf("Student not found\n");
}

void markAttendance(int reg, char status)
{

    struct Student s;
    int found = 0;

    FILE *fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL)
    {
        printf("File not found\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp))
    {

        if (s.regNo == reg)
        {

            found = 1;

            s.total++;

            if (status == 'P' || status == 'p')
                s.present++;

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("Attendance marked\n");
            break;
        }
    }

    if (!found)
        printf("Student not found\n");

    fclose(fp);
}

void displayStudents()
{

    struct Student s;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No records\n");
        return;
    }

    printf("RegNo\tName\t\tPresent\tTotal\n");

    while (fread(&s, sizeof(s), 1, fp))
    {

        printf("%d\t%-25s\t%d\t%d\n",
               s.regNo, s.name, s.present, s.total);
    }

    fclose(fp);
}

void computeAttendance()
{

    struct Student s;
    float percent;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No records\n");
        return;
    }

    printf("RegNo\tName\t\tAttendance%%\n");

    while (fread(&s, sizeof(s), 1, fp))
    {

        if (s.total == 0)
            percent = 0;
        else
            percent = (float)s.present / s.total * 100;

        printf("%d\t%-25s\t%.2f%%\n",
               s.regNo, s.name, percent);
    }

    fclose(fp);
}

void shortageList()
{

    struct Student s;
    float percent;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No records\n");
        return;
    }

    printf("Students Below 75%%\n");

    while (fread(&s, sizeof(s), 1, fp))
    {

        if (s.total == 0)
            percent = 0;
        else
            percent = (float)s.present / s.total * 100;

        if (percent < 75)
            printf("%d\t%-25s\t%.2f%%\n",
                   s.regNo, s.name, percent);
    }

    fclose(fp);
}

void summaryReport()
{

    struct Student s;
    float percent;
    float sum = 0;
    int count = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No records\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp))
    {

        if (s.total == 0)
            percent = 0;
        else
            percent = (float)s.present / s.total * 100;

        sum += percent;
        count++;
    }

    if (count == 0)
        printf("No students\n");
    else
        printf("Class Average Attendance: %.2f%%\n", sum / count);

    fclose(fp);
}