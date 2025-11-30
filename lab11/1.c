#include <stdio.h>

struct Student {
    char name[50];
    int roll;
    int marks[3];
    float percentage;
    char grade[3];
};

void calculate(struct Student *s) {
    int total = s->marks[0] + s->marks[1] + s->marks[2];
    s->percentage = total / 3.0;

    if (s->percentage >= 90) { s->grade[0] = 'A'; s->grade[1] = '+'; s->grade[2] = '\0'; }
    else if (s->percentage >= 80) { s->grade[0] = 'A'; s->grade[1] = '\0'; }
    else if (s->percentage >= 70) { s->grade[0] = 'B'; s->grade[1] = '+'; s->grade[2] = '\0'; }
    else if (s->percentage >= 60) { s->grade[0] = 'B'; s->grade[1] = '\0'; }
    else if (s->percentage >= 50) { s->grade[0] = 'C'; s->grade[1] = '\0'; }
    else { s->grade[0] = 'F'; s->grade[1] = '\0'; }
}

int main() {
    struct Student s[100], temp;
    int n, i, j, choice, searchRoll;
    char searchName[50];

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nEnter name: ");
        scanf("%s", s[i].name);

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);

        for (j = 0; j < 3; j++) {
            do {
                printf("Enter marks for subject %d (0-100): ", j + 1);
                scanf("%d", &s[i].marks[j]);
            } while (s[i].marks[j] < 0 || s[i].marks[j] > 100);
        }
        calculate(&s[i]);
    }

    while (1) {
        printf("\n1. Display All\n2. Find by Grade\n3. Class Average\n4. Search by Roll\n5. Search by Name\n6. Show Ranking\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        switch (choice) {
            case 1:
                for (i = 0; i < n; i++)
                    printf("%s %d %.2f %s\n", s[i].name, s[i].roll, s[i].percentage, s[i].grade);
                break;

            case 2: {
                char g[3];
                printf("Enter grade: ");
                scanf("%s", g);
                for (i = 0; i < n; i++)
                    if (s[i].grade[0] == g[0])
                        printf("%s %d %.2f %s\n", s[i].name, s[i].roll, s[i].percentage, s[i].grade);
                break;
            }

            case 3: {
                float avg = 0;
                for (i = 0; i < n; i++) avg += s[i].percentage;
                avg /= n;
                printf("Class Average = %.2f\n", avg);

                printf("\nAbove Average:\n");
                for (i = 0; i < n; i++)
                    if (s[i].percentage > avg)
                        printf("%s %.2f\n", s[i].name, s[i].percentage);

                printf("\nBelow Average:\n");
                for (i = 0; i < n; i++)
                    if (s[i].percentage < avg)
                        printf("%s %.2f\n", s[i].name, s[i].percentage);
                break;
            }

            case 4:
                printf("Enter roll: ");
                scanf("%d", &searchRoll);
                for (i = 0; i < n; i++)
                    if (s[i].roll == searchRoll)
                        printf("%s %.2f %s\n", s[i].name, s[i].percentage, s[i].grade);
                break;

            case 5:
                printf("Enter name: ");
                scanf("%s", searchName);
                for (i = 0; i < n; i++) {
                    int same = 1, k = 0;
                    while (searchName[k] != '\0' && s[i].name[k] != '\0') {
                        if (searchName[k] != s[i].name[k]) { same = 0; break; }
                        k++;
                    }
                    if (same)
                        printf("%s %d %.2f %s\n", s[i].name, s[i].roll, s[i].percentage, s[i].grade);
                }
                break;

            case 6:
                for (i = 0; i < n - 1; i++)
                    for (j = i + 1; j < n; j++)
                        if (s[i].percentage < s[j].percentage) {
                            temp = s[i];
                            s[i] = s[j];
                            s[j] = temp;
                        }

                printf("\nRanks:\n");
                for (i = 0; i < n; i++)
                    printf("Rank %d: %s %.2f\n", i + 1, s[i].name, s[i].percentage);
                break;
        }
    }
    return 0;
}

