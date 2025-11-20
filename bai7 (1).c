#include <stdio.h>
#include <string.h>

struct Book {
    int ID;
    char nameBook[100];
    char author[50];
    float price;
};

int inputBooks(struct Book books[]) {
    int n;
    printf("Nhap so luong sach: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\nSach thu %d:\n", i + 1);

        printf("ID sach: ");
        scanf("%d", &books[i].ID);
        getchar();

        printf("Ten sach: ");
        fgets(books[i].nameBook, sizeof(books[i].nameBook), stdin);
        books[i].nameBook[strcspn(books[i].nameBook, "\n")] = '\0';

        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);
        books[i].author[strcspn(books[i].author, "\n")] = '\0';

        printf("Gia sach: ");
        scanf("%f", &books[i].price);
        getchar();
    }

    return n;
}

void printBooks(struct Book books[], int n) {
    if (n == 0) {
        printf("\nChua co du lieu sach!\n");
        return;
    }

    printf("\n---------------Danh sach thong tin sach--------------\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d\n", books[i].ID);
        printf("Ten: %s\n", books[i].nameBook);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia: %.2f\n", books[i].price);
    }
}

int insertBook(struct Book books[], int n) {
    int pos;
    if(n >= 100) {
        printf("Danh sach da day, khong the them!\n");
        return n;
    }

    printf("Nhap vi tri muon chen (0 -> %d): ", n);
    scanf("%d", &pos);
    getchar();

    if(pos < 0 || pos > n){
        printf("Vi tri khong hop le!\n");
        return n;
    }

    for(int i = n; i > pos; i--){
        books[i] = books[i-1];
    }

    printf("Nhap thong tin sach moi:\n");

    printf("ID sach: ");
    scanf("%d", &books[pos].ID);
    getchar();

    printf("Ten sach: ");
    fgets(books[pos].nameBook, sizeof(books[pos].nameBook), stdin);
    books[pos].nameBook[strcspn(books[pos].nameBook, "\n")] = '\0';

    printf("Tac gia: ");
    fgets(books[pos].author, sizeof(books[pos].author), stdin);
    books[pos].author[strcspn(books[pos].author, "\n")] = '\0';

    printf("Gia sach: ");
    scanf("%f", &books[pos].price);
    getchar();

    n++;
    return n;
}

int deleteBook(struct Book books[], int n) {
    int id;
    printf("Nhap ma sach can xoa: ");
    scanf("%d", &id);

    int index = -1;
    for(int i = 0; i < n; i++){
        if(books[i].ID == id){
            index = i;
            break;
        }
    }

    if(index == -1){
        printf("Khong tim thay sach!\n");
        return n;
    }

    for(int i = index; i < n-1; i++){
        books[i] = books[i+1];
    }

    n--;
    printf("Xoa thanh cong!\n");
    return n;
}

void updateBook(struct Book books[], int n){
    int id;
    printf("Nhap ma sach can cap nhat: ");
    scanf("%d", &id);
    getchar();

    int idx = -1;
    for(int i = 0; i < n; i++){
        if(books[i].ID == id){
            idx = i;
            break;
        }
    }

    if(idx == -1){
        printf("Khong tim thay sach!\n");
        return;
    }

    printf("Nhap ten moi: ");
    fgets(books[idx].nameBook, sizeof(books[idx].nameBook), stdin);
    books[idx].nameBook[strcspn(books[idx].nameBook, "\n")] = '\0';

    printf("Nhap tac gia moi: ");
    fgets(books[idx].author, sizeof(books[idx].author), stdin);
    books[idx].author[strcspn(books[idx].author, "\n")] = '\0';

    printf("Nhap gia moi: ");
    scanf("%f", &books[idx].price);
    getchar();

    printf("Cap nhat thanh cong!\n");
}

void sortBooks(struct Book books[], int n){
    int choice;
    printf("1. Tang dan\n2. Giam dan\nChon: ");
    scanf("%d", &choice);

    for(int i = 0; i < n-1; i++){
        for(int j = i+1; j < n; j++){
            int swap = (choice==1 && books[i].price > books[j].price) ||
                       (choice==2 && books[i].price < books[j].price);
            if(swap){
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void searchBook(struct Book books[], int n){
    char key[100];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int found = 0;
    for(int i = 0; i < n; i++){
        if(strstr(books[i].nameBook, key) != NULL){
            printf("\nTim thay sach:\n");
            printf("ID: %d\n", books[i].ID);
            printf("Ten: %s\n", books[i].nameBook);
            printf("Tac gia: %s\n", books[i].author);
            printf("Gia: %.2f\n", books[i].price);
            found = 1;
        }
    }
    if(!found){
        printf("Khong tim thay sach!\n");
    }
}

int main(){
    struct Book books[100];
    int n = 0;
    int choice;

    do{
        printf("\n--------------------Menu---------------------\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin theo ma sach\n");
        printf("6. Sap xep sach theo gia\n");
        printf("7. Tim kiem sach theo ten sach\n");
        printf("8. Thoat chuong trinh\n");
        printf("Moi ban nhap lua chon: ");
        scanf("%d", &choice);

        switch(choice){
            case 1:
                n = inputBooks(books);
                break;
            case 2:
                printBooks(books, n);
                break;
            case 3:
                n = insertBook(books, n);
                break;
            case 4:
                n = deleteBook(books, n);
                break;
            case 5:
                updateBook(books, n);
                break;
            case 6:
                sortBooks(books, n);
                break;
            case 7:
                searchBook(books, n);
                break;
            case 8:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }while(choice != 8);

    return 0;
}

