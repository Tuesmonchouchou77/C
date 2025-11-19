#include <stdio.h>
#include <stdlib.h>

#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[50];
    int age;
    char gender;
    float score;
    char major[50];
} Student;

int main() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("无法打开文件！\n");
        return 1;
    }
    
    Student students[MAX_STUDENTS];
    int count = fread(students, sizeof(Student), MAX_STUDENTS, file);
    fclose(file);
    
    printf("共有 %d 条学生记录：\n", count);
    printf("学号\t姓名\t年龄\t性别\t成绩\t专业\n");
    printf("=====================================\n");
    
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d\t%c\t%.2f\t%s\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gender, 
               students[i].score, 
               students[i].major);
    }
    
    return 0;
}
