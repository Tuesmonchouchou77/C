#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define FILENAME "students.dat"

// 学生结构体
typedef struct {
    int id;             // 学号
    char name[50];      // 姓名
    int age;            // 年龄
    char gender;        // 性别
    float score;        // 成绩
    char major[50];     // 专业
} Student;

// 全局变量
Student students[MAX_STUDENTS];
int student_count = 0;

// 函数声明
void load_data();
void save_data();
void display_menu();
void add_student();
void delete_student();
void insert_student();
void sort_students();
void display_students();
void search_student();
void clear_input_buffer();
int get_valid_integer(const char* prompt, int min, int max);
float get_valid_float(const char* prompt, float min, float max);
char get_valid_gender();

int main() {
    load_data();  // 启动时加载数据
    
    int choice;
    do {
        display_menu();
        choice = get_valid_integer("请输入您的选择(1-7): ", 1, 7);
        
        switch(choice) {
            case 1:
                add_student();
                break;
            case 2:
                delete_student();
                break;
            case 3:
                insert_student();
                break;
            case 4:
                sort_students();
                break;
            case 5:
                display_students();
                break;
            case 6:
                search_student();
                break;
            case 7:
                printf("感谢使用学生信息管理系统，再见！\n");
                save_data();  // 退出前保存数据
                break;
        }
    } while(choice != 7);
    
    return 0;
}

// 从文件加载数据
void load_data() {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        printf("未找到数据文件，将创建新文件。\n");
        return;
    }
    
    student_count = fread(students, sizeof(Student), MAX_STUDENTS, file);
    fclose(file);
    printf("成功加载 %d 条学生记录。\n", student_count);
}

// 保存数据到文件
void save_data() {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("无法保存数据文件！\n");
        return;
    }
    
    int written = fwrite(students, sizeof(Student), student_count, file);
    fclose(file);
    printf("成功保存 %d 条学生记录。\n", written);
}

// 显示菜单
void display_menu() {
    printf("\n========== 学生信息管理系统 ==========\n");
    printf("1. 添加学生信息\n");
    printf("2. 删除学生信息\n");
    printf("3. 插入学生信息\n");
    printf("4. 排序学生信息\n");
    printf("5. 查看所有学生信息\n");
    printf("6. 搜索学生信息\n");
    printf("7. 退出系统\n");
    printf("=====================================\n");
}

// 添加学生信息
void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("学生数量已达上限，无法添加！\n");
        return;
    }
    
    Student new_student;
    
    printf("\n--- 添加新学生 ---\n");
    
    // 获取学号，确保唯一
    int id;
    int id_exists;
    do {
        id = get_valid_integer("请输入学号: ", 1, 999999);
        id_exists = 0;
        for (int i = 0; i < student_count; i++) {
            if (students[i].id == id) {
                printf("该学号已存在，请重新输入！\n");
                id_exists = 1;
                break;
            }
        }
    } while (id_exists);
    
    new_student.id = id;
    
    // 获取姓名
    printf("请输入姓名: ");
    scanf("%s", new_student.name);
    clear_input_buffer();
    
    // 获取年龄
    new_student.age = get_valid_integer("请输入年龄: ", 16, 30);
    
    // 获取性别
    new_student.gender = get_valid_gender();
    
    // 获取成绩
    new_student.score = get_valid_float("请输入成绩: ", 0, 100);
    
    // 获取专业
    printf("请输入专业: ");
    scanf("%s", new_student.major);
    clear_input_buffer();
    
    // 添加到数组
    students[student_count++] = new_student;
    
    printf("学生信息添加成功！\n");
}

// 删除学生信息
void delete_student() {
    if (student_count == 0) {
        printf("当前没有学生记录！\n");
        return;
    }
    
    printf("\n--- 删除学生信息 ---\n");
    int id = get_valid_integer("请输入要删除的学生学号: ", 1, 999999);
    
    int found = 0;
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            found = 1;
            
            // 显示要删除的学生信息
            printf("\n找到以下学生记录:\n");
            printf("学号: %d\n", students[i].id);
            printf("姓名: %s\n", students[i].name);
            printf("年龄: %d\n", students[i].age);
            printf("性别: %c\n", students[i].gender);
            printf("成绩: %.2f\n", students[i].score);
            printf("专业: %s\n", students[i].major);
            
            // 确认删除
            printf("\n确认删除此学生信息吗？(y/n): ");
            char confirm;
            scanf("%c", &confirm);
            clear_input_buffer();
            
            if (confirm == 'y' || confirm == 'Y') {
                // 删除并移动数组元素
                for (int j = i; j < student_count - 1; j++) {
                    students[j] = students[j + 1];
                }
                student_count--;
                printf("学生信息已删除！\n");
            } else {
                printf("取消删除操作。\n");
            }
            break;
        }
    }
    
    if (!found) {
        printf("未找到学号为 %d 的学生！\n", id);
    }
}

// 插入学生信息
void insert_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("学生数量已达上限，无法插入！\n");
        return;
    }
    
    printf("\n--- 插入学生信息 ---\n");
    
    if (student_count == 0) {
        printf("当前没有学生记录，将直接添加新学生。\n");
        add_student();
        return;
    }
    
    // 显示当前学生列表
    printf("当前学生列表:\n");
    for (int i = 0; i < student_count; i++) {
        printf("%d. 学号: %d, 姓名: %s\n", i+1, students[i].id, students[i].name);
    }
    
    // 获取插入位置
    int position = get_valid_integer("请输入要插入的位置(1-当前学生数量+1): ", 1, student_count + 1);
    
    // 创建新学生
    Student new_student;
    
    // 获取学号，确保唯一
    int id;
    int id_exists;
    do {
        id = get_valid_integer("请输入学号: ", 1, 999999);
        id_exists = 0;
        for (int i = 0; i < student_count; i++) {
            if (students[i].id == id) {
                printf("该学号已存在，请重新输入！\n");
                id_exists = 1;
                break;
            }
        }
    } while (id_exists);
    
    new_student.id = id;
    
    // 获取姓名
    printf("请输入姓名: ");
    scanf("%s", new_student.name);
    clear_input_buffer();
    
    // 获取年龄
    new_student.age = get_valid_integer("请输入年龄: ", 16, 30);
    
    // 获取性别
    new_student.gender = get_valid_gender();
    
    // 获取成绩
    new_student.score = get_valid_float("请输入成绩: ", 0, 100);
    
    // 获取专业
    printf("请输入专业: ");
    scanf("%s", new_student.major);
    clear_input_buffer();
    
    // 移动数组元素，为新学生腾出空间
    for (int i = student_count; i >= position; i--) {
        students[i] = students[i-1];
    }
    
    // 插入新学生
    students[position-1] = new_student;
    student_count++;
    
    printf("学生信息已成功插入到位置 %d！\n", position);
}

// 排序学生信息
void sort_students() {
    if (student_count == 0) {
        printf("当前没有学生记录！\n");
        return;
    }
    
    printf("\n--- 排序学生信息 ---\n");
    printf("请选择排序方式:\n");
    printf("1. 按学号排序\n");
    printf("2. 按姓名排序\n");
    printf("3. 按年龄排序\n");
    printf("4. 按成绩排序\n");
    
    int choice = get_valid_integer("请输入您的选择(1-4): ", 1, 4);
    
    // 使用冒泡排序
    for (int i = 0; i < student_count - 1; i++) {
        for (int j = 0; j < student_count - i - 1; j++) {
            int should_swap = 0;
            
            switch(choice) {
                case 1: // 按学号排序
                    should_swap = students[j].id > students[j+1].id;
                    break;
                case 2: // 按姓名排序
                    should_swap = strcmp(students[j].name, students[j+1].name) > 0;
                    break;
                case 3: // 按年龄排序
                    should_swap = students[j].age > students[j+1].age;
                    break;
                case 4: // 按成绩排序
                    should_swap = students[j].score < students[j+1].score;  // 降序
                    break;
            }
            
            if (should_swap) {
                // 交换学生信息
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
    
    printf("排序完成！\n");
    display_students();
}

// 显示所有学生信息
void display_students() {
    if (student_count == 0) {
        printf("当前没有学生记录！\n");
        return;
    }
    
    printf("\n--- 所有学生信息 ---\n");
    printf("总数: %d\n", student_count);
    printf("=================================================================================================\n");
    printf("学号\t姓名\t年龄\t性别\t成绩\t专业\n");
    printf("=================================================================================================\n");
    
    for (int i = 0; i < student_count; i++) {
        printf("%d\t%s\t%d\t%c\t%.2f\t%s\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gender, 
               students[i].score, 
               students[i].major);
    }
    
    printf("=================================================================================================\n");
}

// 搜索学生信息
void search_student() {
    if (student_count == 0) {
        printf("当前没有学生记录！\n");
        return;
    }
    
    printf("\n--- 搜索学生信息 ---\n");
    printf("请选择搜索方式:\n");
    printf("1. 按学号搜索\n");
    printf("2. 按姓名搜索\n");
    printf("3. 按专业搜索\n");
    
    int choice = get_valid_integer("请输入您的选择(1-3): ", 1, 3);
    
    int found = 0;
    
    switch(choice) {
        case 1: { // 按学号搜索
            int id = get_valid_integer("请输入要搜索的学号: ", 1, 999999);
            
            for (int i = 0; i < student_count; i++) {
                if (students[i].id == id) {
                    found = 1;
                    printf("\n找到以下学生记录:\n");
                    printf("学号: %d\n", students[i].id);
                    printf("姓名: %s\n", students[i].name);
                    printf("年龄: %d\n", students[i].age);
                    printf("性别: %c\n", students[i].gender);
                    printf("成绩: %.2f\n", students[i].score);
                    printf("专业: %s\n", students[i].major);
                    break;
                }
            }
            break;
        }
        case 2: { // 按姓名搜索
            char name[50];
            printf("请输入要搜索的姓名: ");
            scanf("%s", name);
            clear_input_buffer();
            
            printf("\n搜索结果:\n");
            printf("=================================================================================================\n");
            printf("学号\t姓名\t年龄\t性别\t成绩\t专业\n");
            printf("=================================================================================================\n");
            
            for (int i = 0; i < student_count; i++) {
                if (strcmp(students[i].name, name) == 0) {
                    found = 1;
                    printf("%d\t%s\t%d\t%c\t%.2f\t%s\n", 
                           students[i].id, 
                           students[i].name, 
                           students[i].age, 
                           students[i].gender, 
                           students[i].score, 
                           students[i].major);
                }
            }
            
            printf("=================================================================================================\n");
            break;
        }
        case 3: { // 按专业搜索
            char major[50];
            printf("请输入要搜索的专业: ");
            scanf("%s", major);
            clear_input_buffer();
            
            printf("\n搜索结果:\n");
            printf("=================================================================================================\n");
            printf("学号\t姓名\t年龄\t性别\t成绩\t专业\n");
            printf("=================================================================================================\n");
            
            for (int i = 0; i < student_count; i++) {
                if (strcmp(students[i].major, major) == 0) {
                    found = 1;
                    printf("%d\t%s\t%d\t%c\t%.2f\t%s\n", 
                           students[i].id, 
                           students[i].name, 
                           students[i].age, 
                           students[i].gender, 
                           students[i].score, 
                           students[i].major);
                }
            }
            
            printf("=================================================================================================\n");
            break;
        }
    }
    
    if (!found) {
        printf("未找到匹配的学生记录！\n");
    }
}

// 清空输入缓冲区
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 获取有效的整数输入
int get_valid_integer(const char* prompt, int min, int max) {
    int value;
    int valid = 0;
    
    do {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            printf("输入无效，请输入一个整数。\n");
            clear_input_buffer();
            continue;
        }
        
        if (value < min || value > max) {
            printf("输入超出范围，请输入 %d 到 %d 之间的整数。\n", min, max);
        } else {
            valid = 1;
        }
        
        clear_input_buffer();
    } while (!valid);
    
    return value;
}

// 获取有效的浮点数输入
float get_valid_float(const char* prompt, float min, float max) {
    float value;
    int valid = 0;
    
    do {
        printf("%s", prompt);
        if (scanf("%f", &value) != 1) {
            printf("输入无效，请输入一个数字。\n");
            clear_input_buffer();
            continue;
        }
        
        if (value < min || value > max) {
            printf("输入超出范围，请输入 %.1f 到 %.1f 之间的数字。\n", min, max);
        } else {
            valid = 1;
        }
        
        clear_input_buffer();
    } while (!valid);
    
    return value;
}

// 获取有效的性别输入
char get_valid_gender() {
    char gender;
    int valid = 0;
    
    do {
        printf("请输入性别(M/F): ");
        scanf("%c", &gender);
        clear_input_buffer();
        
        gender = toupper(gender);
        
        if (gender == 'M' || gender == 'F') {
            valid = 1;
        } else {
            printf("输入无效，请输入 M 或 F。\n");
        }
    } while (!valid);
    
    return gender;
}
