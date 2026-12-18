
#include <stdio.h>

#define MAX 50

// Function to calculate grade
char calculateGrade(float average)
{
    if (average >= 90)
        return 'A';
    else if (average >= 80)
        return 'B';
    else if (average >= 70)
        return 'C';
    else if (average >= 60)
        return 'D';
    else
        return 'F';
}

// Function to calculate rank
int calculateRank(int total[], int count, int index)
{
    int i, rank = 1;

    for (i = 0; i < count; i++)
    {
        if (total[i] > total[index])
            rank++;
    }

    return rank;
}

int main(void)
{
    int rollNo[MAX];
    char name[MAX][30];
    int m1[MAX], m2[MAX], m3[MAX];
    int total[MAX];
    float average[MAX];
    char grade[MAX];

    int count = 0;
    int choice, i, key, found, rank;

    do
    {
        printf("\n===== STUDENT GRADE TRACKER =====\n");
        printf("1. Add student\n");
        printf("2. View all students\n");
        printf("3. Search student by roll number\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:

            if (count == MAX)
            {
                printf("Array is full. Cannot add more students.\n");
                break;
            }

            printf("Enter roll number: ");
            scanf("%d", &rollNo[count]);

            printf("Enter name: ");
            scanf(" %29[^\n]", name[count]);

            printf("Enter marks in subject 1, 2 and 3 (0-100): ");
            scanf("%d %d %d",
                  &m1[count], &m2[count], &m3[count]);

            if (m1[count] < 0 || m1[count] > 100 ||
                m2[count] < 0 || m2[count] > 100 ||
                m3[count] < 0 || m3[count] > 100)
            {
                printf("Invalid marks. Student not added.\n");
                break;
            }

            // Calculate total
            total[count] = m1[count] + m2[count] + m3[count];

            // Calculate average
            average[count] = total[count] / 3.0;

            // Calculate grade
            grade[count] = calculateGrade(average[count]);

            count++;

            printf("Student added successfully!\n");
            printf("S.No. = %d\n", count);

            break;

        case 2:

            if (count == 0)
            {
                printf("No students added yet.\n");
                break;
            }

            printf("\n===== STUDENT DETAILS =====\n");

            printf("%-5s %-8s %-20s %-5s %-5s %-5s %-7s %-8s %-6s %-6s\n",
                   "S.No.", "Roll No", "Name",
                   "Sub1", "Sub2", "Sub3",
                   "Total", "Average", "Grade", "Rank");

            printf("-----------------------------------------------------------------------------------------\n");

            for (i = 0; i < count; i++)
            {
                rank = calculateRank(total, count, i);

                printf("%-5d %-8d %-20s %-5d %-5d %-5d %-7d %-8.2f %-6c %-6d\n",
                       i + 1, rollNo[i], name[i],
                       m1[i], m2[i], m3[i],
                       total[i], average[i],
                       grade[i], rank);
            }

            break;

        case 3:

            if (count == 0)
            {
                printf("No students added yet.\n");
                break;
            }

            printf("Enter roll number to search: ");
            scanf("%d", &key);

            found = 0;

            for (i = 0; i < count; i++)
            {
                if (rollNo[i] == key)
                {
                    found = 1;

                    rank = calculateRank(total, count, i);

                    printf("\n===== STUDENT DETAILS =====\n");

                    printf("Roll Number : %d\n", rollNo[i]);
                    printf("Name        : %s\n", name[i]);
                    printf("Subject 1   : %d\n", m1[i]);
                    printf("Subject 2   : %d\n", m2[i]);
                    printf("Subject 3   : %d\n", m3[i]);
                    printf("Total Marks : %d\n", total[i]);
                    printf("Average     : %.2f\n", average[i]);
                    printf("Grade       : %c\n", grade[i]);
                    printf("Rank        : %d\n", rank);

                    break;
                }
            }

            if (found == 0)
            {
                printf("Student with roll number %d not found.\n", key);
            }

            break;

        case 4:

            printf("Thank you. Exiting...\n");
            break;

        default:

            printf("Invalid choice. Please enter 1 to 4.\n");
        }

    } while (choice != 4);

    return 0;
}
