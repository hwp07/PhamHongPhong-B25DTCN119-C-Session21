#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    float price;
    char category[30];
};

void inputBook(struct Book *b, int id) {
    b->id = id;
    printf("Nhap ten sach: ");
    fgets(b->title, 50, stdin);
    b->title[strcspn(b->title, "\n")] = 0;

    printf("Nhap tac gia: ");
    fgets(b->author, 50, stdin);
    b->author[strcspn(b->author, "\n")] = 0;

    printf("Nhap gia tien: ");
    scanf("%f", &b->price);
    getchar();

    printf("Nhap the loai: ");
    fgets(b->category, 30, stdin);
    b->category[strcspn(b->category, "\n")] = 0;
}

void displayBook(struct Book b) {
    printf("ID: %d | Ten: %s | Tac gia: %s | Gia: %.2f | The loai: %s\n",
           b.id, b.title, b.author, b.price, b.category);
}

// Hi?n th? t?t c? sách
void displayAll(struct Book books[], int n) {
    if(n == 0) {
        printf("Chua co sach nao.\n");
        return;
    }
    for(int i = 0; i < n; i++) {
        displayBook(books[i]);
    }
}

void addBook(struct Book books[], int *n) {
    int pos;
    printf("Nhap vi tri can them (0 -> %d): ", *n);
    scanf("%d", &pos);
    getchar();
    if(pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for(int i = *n; i > pos; i--) {
        books[i] = books[i-1];
    }
    inputBook(&books[pos], pos + 1);
    (*n)++;
}

void deleteBook(struct Book books[], int *n) {
    int id;
    printf("Nhap ID sach can xoa: ");
    scanf("%d", &id);
    getchar();

    int found = 0;
    for(int i = 0; i < *n; i++) {
        if(books[i].id == id) {
            found = 1;
            for(int j = i; j < *n - 1; j++) {
                books[j] = books[j+1];
            }
            (*n)--;
            printf("Da xoa sach.\n");
            break;
        }
    }
    if(!found) {
        printf("Khong tim thay sach co ID %d.\n", id);
    }
}

void updateBook(struct Book books[], int n) {
    int id;
    printf("Nhap ID sach can cap nhat: ");
    scanf("%d", &id);
    getchar();

    int found = 0;
    for(int i = 0; i < n; i++) {
        if(books[i].id == id) {
            found = 1;
            printf("Nhap thong tin moi cho sach:\n");
            inputBook(&books[i], id);
            break;
        }
    }
    if(!found) {
        printf("Khong tim thay sach co ID %d.\n", id);
    }
}

void sortBooks(struct Book books[], int n) {
    int choice;
    printf("1. Tang dan\n2. Giam dan\nLua chon: ");
    scanf("%d", &choice);
    getchar();

    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if((choice == 1 && books[i].price > books[j].price) ||
               (choice == 2 && books[i].price < books[j].price)) {
                struct Book tmp = books[i];
                books[i] = books[j];
                books[j] = tmp;
            }
        }
    }
    printf("Da sap xep xong.\n");
}

void searchBookByTitle(struct Book books[], int n) {
    char search[50];
    printf("Nhap ten sach can tim: ");
    fgets(search, 50, stdin);
    search[strcspn(search, "\n")] = 0;

    int found = 0;
    for(int i = 0; i < n; i++) {
        if(strstr(books[i].title, search) != NULL) {
            displayBook(books[i]);
            found = 1;
        }
    }
    if(!found) {
        printf("Khong tim thay sach.\n");
    }
}

int main() {
    struct Book books[100];
    int n = 0;
    int choice;

    do {
        printf("\n====== MENU ======\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ID\n");
        printf("5. Cap nhat thong tin sach theo ID\n");
        printf("6. Sap xep sach theo gia\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: {
                printf("Nhap so luong sach: ");
                scanf("%d", &n);
                getchar();
                for(int i = 0; i < n; i++) {
                    printf("Nhap thong tin sach %d:\n", i+1);
                    inputBook(&books[i], i+1);
                }
                break;
            }
            case 2:
                displayAll(books, n);
                break;
            case 3:
                addBook(books, &n);
                break;
            case 4:
                deleteBook(books, &n);
                break;
            case 5:
                updateBook(books, n);
                break;
            case 6:
                sortBooks(books, n);
                break;
            case 7:
                searchBookByTitle(books, n);
                break;
            case 8:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le.\n");
        }
    } while(choice != 8);

    return 0;
}

