#include<stdio.h>
#include<string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student students[5];

    for (int i = 0; i < 5; i++) {
        printf("Name: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("Age: ");
        scanf("%d", &students[i].age);

        printf("Grade: ");
        scanf("%f", &students[i].grade);

        getchar();
        printf("\n");
    }
    
    printf("---------Thong tin sinh vien----------\n");
    for (int i = 0; i < 5; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        printf("Name: %s\n", students[i].name);
        printf("Age: %d\n", students[i].age);
        printf("Grade: %.2f\n", students[i].grade);
    }

    return 0;
}

