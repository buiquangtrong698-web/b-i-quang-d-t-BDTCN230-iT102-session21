#include <stdio.h>
#include <string.h>

struct Book{
    char title[100];
    char author[50];
    float price;
};

int main() {
    struct Book book[3];

    for(int i = 0; i < 3; i++){
        printf("Nhap thong tin sach thu %d\n", i + 1);

        printf("Nhap ten sach: ");
        fgets(book[i].title, sizeof(book[i].title), stdin);

        printf("Nhap ten tac gia: ");
        fgets(book[i].author, sizeof(book[i].author), stdin);

        printf("Nhap gia sach: ");
        scanf("%f", &book[i].price);

        getchar(); 
    }

    printf("\n--------- Thong tin sach ---------\n");
    for(int i = 0; i < 3; i++){
        printf("Sach %d:\n", i + 1);
        printf("Ten sach: %s", book[i].title);
        printf("Tac gia: %s", book[i].author);
        printf("Gia: %.2f\n\n", book[i].price);
    }

    return 0;
}

