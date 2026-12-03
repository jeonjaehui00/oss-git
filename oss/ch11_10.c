#include <stdio.h>
#include <string.h>

#define MAX 30

int main(void) {
    FILE *fp;
    char students[MAX][30];
    int scores[MAX];
    char grades[MAX];
    int count = 0;

    fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }
    
    while (count < MAX && fscanf(fp, "%s %d", students[count], &scores[count]) == 2)
    {
        count++;

    }
    fclose(fp);

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (scores[i] < scores[j])
            {
                int tempScore = scores[i];
                scores[i] = scores[j];
                scores[j] = tempScore;

                char tempName[30];
                strcpy(tempName, students[i]);
                strcpy(students[i], students[j]);
                strcpy(students[j], tempName);
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        if (i < count * 0.3)
            grades[i] = 'A';
        else if (i < count * 0.7)
            grades[i] = 'B';
        else
            grades[i] = 'C';
    }

    printf("이름\t점수\t학점\n");
    printf("----------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%s\t%d\t%c\n",
               students[i], scores[i], grades[i]);
    }

    return 0;
}