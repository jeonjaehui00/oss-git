#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 30
#define NAME_LENGTH 50
#define LINE_LENGTH 256

static int parse_student(char *line, char *name, size_t name_size, int *score)
{
    size_t length = strlen(line);
    char *score_start;
    char *name_end;
    char *parsed_end;
    long parsed_score;
    size_t name_length;

    while (length > 0 && isspace((unsigned char)line[length - 1]))
        line[--length] = '\0';

    score_start = line + length;
    while (score_start > line && !isspace((unsigned char)score_start[-1]))
        score_start--;
    if (score_start == line)
        return 0;

    name_end = score_start;
    while (name_end > line && isspace((unsigned char)name_end[-1]))
        name_end--;
    if (name_end == line)
        return 0;

    *name_end = '\0';
    errno = 0;
    parsed_score = strtol(score_start, &parsed_end, 10);
    if (errno == ERANGE || parsed_end == score_start || *parsed_end != '\0' ||
        parsed_score < INT_MIN || parsed_score > INT_MAX)
        return 0;

    name_length = (size_t)(name_end - line);
    if (name_length >= name_size)
        return 0;

    memcpy(name, line, name_length);
    name[name_length] = '\0';
    *score = (int)parsed_score;
    return 1;
}

int main(void)
{
    char students[MAX_STUDENTS][NAME_LENGTH];
    int scores[MAX_STUDENTS];
    char grades[MAX_STUDENTS];
    char line[LINE_LENGTH];
    int count = 0;
    int line_number = 0;
    FILE *file = fopen("students.txt", "r");

    if (file == NULL) {
        perror("Could not open students.txt");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char name[NAME_LENGTH];
        int score;
        size_t length;

        line_number++;
        length = strlen(line);
        if (length > 0 && line[length - 1] != '\n' && !feof(file)) {
            int character;
            while ((character = fgetc(file)) != '\n' && character != EOF)
                ;
            fprintf(stderr, "Line %d is too long.\n", line_number);
            fclose(file);
            return 1;
        }

        if (line[0] == '\0' || strspn(line, " \t\r\n") == length)
            continue;
        if (count == MAX_STUDENTS) {
            fprintf(stderr, "students.txt contains more than %d students.\n",
                    MAX_STUDENTS);
            fclose(file);
            return 1;
        }
        if (!parse_student(line, name, sizeof(name), &score)) {
            fprintf(stderr, "Invalid student entry on line %d.\n", line_number);
            fclose(file);
            return 1;
        }

        strcpy(students[count], name);
        scores[count] = score;
        count++;
    }

    if (ferror(file)) {
        perror("Could not read students.txt");
        fclose(file);
        return 1;
    }
    fclose(file);

    for (int i = 1; i < count; i++) {
        char name[NAME_LENGTH];
        int score = scores[i];
        int position = i;

        strcpy(name, students[i]);
        while (position > 0 && scores[position - 1] < score) {
            scores[position] = scores[position - 1];
            strcpy(students[position], students[position - 1]);
            position--;
        }
        scores[position] = score;
        strcpy(students[position], name);
    }

    {
        int top_30_percent = (count * 30 + 99) / 100;
        int top_70_percent = (count * 70 + 99) / 100;

        for (int i = 0; i < count; i++) {
            if (i < top_30_percent)
                grades[i] = 'A';
            else if (i < top_70_percent)
                grades[i] = 'B';
            else
                grades[i] = 'C';
        }
    }

    printf("%-20s %-10s %s\n", "Name", "Score", "Grade");
    for (int i = 0; i < count; i++)
        printf("%-20s %-10d %c\n", students[i], scores[i], grades[i]);

    return 0;
}