
#include <stdio.h>

#define MAX_STUDENTS 20
#define MAX_PROJECTS 10
#define MAX_SKILLS 10

int students, projects, skills;

int studentSkills[MAX_STUDENTS][MAX_SKILLS];
int projectSkills[MAX_PROJECTS][MAX_SKILLS];

unsigned int assignment[MAX_PROJECTS];
unsigned int usedStudents = 0;

// Check whether a group has all required skills
int isValidGroup(int project, unsigned int group)
{
    for (int s = 0; s < skills; s++)
    {
        if (projectSkills[project][s] == 1)
        {
            int found = 0;

            for (int i = 0; i < students; i++)
            {
                if ((group & (1U << i)) &&
                    studentSkills[i][s] == 1)
                {
                    found = 1;
                    break;
                }
            }

            if (found == 0)
                return 0;
        }
    }

    return 1;
}

// Backtracking function
int backtrack(int project)
{
    // All projects assigned
    if (project == projects)
        return 1;

    // Generate possible student groups
    unsigned int total = 1U << students;

    for (unsigned int group = 1; group < total; group++)
    {
        // Check students are not already assigned
        if ((group & usedStudents) != 0)
            continue;

        // Check required skills
        if (isValidGroup(project, group))
        {
            assignment[project] = group;

            usedStudents |= group;

            if (backtrack(project + 1))
                return 1;

            // Backtracking
            usedStudents &= ~group;
            assignment[project] = 0;
        }
    }

    return 0;
}

int main()
{
    printf("Enter number of students (max 20): ");
    scanf("%d", &students);

    printf("Enter number of projects (max 10): ");
    scanf("%d", &projects);

    printf("Enter number of skills (max 10): ");
    scanf("%d", &skills);

    if (students < 1 || students > MAX_STUDENTS ||
        projects < 1 || projects > MAX_PROJECTS ||
        skills < 1 || skills > MAX_SKILLS)
    {
        printf("Invalid input limits!\n");
        return 0;
    }

    // Input student skills
    printf("\nEnter student skills (1 = Yes, 0 = No):\n");

    for (int i = 0; i < students; i++)
    {
        printf("\nStudent S%d:\n", i + 1);

        for (int j = 0; j < skills; j++)
        {
            printf("Skill %d: ", j + 1);
            scanf("%d", &studentSkills[i][j]);
        }
    }

    // Input project requirements
    printf("\nEnter project required skills (1 = Required, 0 = Not required):\n");

    for (int i = 0; i < projects; i++)
    {
        printf("\nProject P%d:\n", i + 1);

        for (int j = 0; j < skills; j++)
        {
            printf("Skill %d required: ", j + 1);
            scanf("%d", &projectSkills[i][j]);
        }
    }

    // Apply CSP using backtracking
    if (backtrack(0))
    {
        printf("\nValid Project Allocation Found!\n");

        for (int i = 0; i < projects; i++)
        {
            printf("\nProject P%d: ", i + 1);

            for (int j = 0; j < students; j++)
            {
                if (assignment[i] & (1U << j))
                {
                    printf("S%d ", j + 1);
                }
            }
        }
    }
    else
    {
        printf("\nNo valid project allocation possible!\n");
    }

    return 0;
}
