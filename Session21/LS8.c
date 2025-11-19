#include <stdio.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    float importPrice;
    float sellPrice;
    int quantity;
};

void displayProduct(struct Product p) {
    printf("ID: %d | Ten: %s | Gia nhap: %.2f | Gia ban: %.2f | So luong: %d\n",
           p.id, p.name, p.importPrice, p.sellPrice, p.quantity);
}

void displayAll(struct Product products[], int n) {
    if(n == 0) {
        printf("Danh sach san pham trong.\n");
        return;
    }
    for(int i = 0; i < n; i++) {
        displayProduct(products[i]);
    }
}

int findProductByName(struct Product products[], int n, char name[]) {
    for(int i = 0; i < n; i++) {
        if(strcmp(products[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void inputProduct(struct Product products[], int *n, float *revenue) {
    char name[50];
    int quantity;
    float importPrice, sellPrice;

    printf("Nhap ten san pham: ");
    getchar(); // Xóa newline c?n sót
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    int idx = findProductByName(products, *n, name);

    printf("Nhap gia nhap: ");
    scanf("%f", &importPrice);
    printf("Nhap gia ban: ");
    scanf("%f", &sellPrice);
    printf("Nhap so luong: ");
    scanf("%d", &quantity);

    if(idx != -1) {
        // N?u s?n ph?m t?n t?i, tãng s? lý?ng
        products[idx].quantity += quantity;
        *revenue -= quantity * importPrice;
        printf("Da tang so luong san pham hien co.\n");
    } else {
        // Thêm s?n ph?m m?i
        products[*n].id = *n + 1;
        strcpy(products[*n].name, name);
        products[*n].importPrice = importPrice;
        products[*n].sellPrice = sellPrice;
        products[*n].quantity = quantity;
        (*n)++;
        *revenue -= quantity * importPrice;
        printf("Da them san pham moi.\n");
    }
}

void updateProduct(struct Product products[], int n) {
    char name[50];
    printf("Nhap ten san pham can cap nhat: ");
    getchar();
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    int idx = findProductByName(products, n, name);
    if(idx == -1) {
        printf("Khong tim thay san pham.\n");
        return;
    }

    printf("Nhap gia nhap moi: ");
    scanf("%f", &products[idx].importPrice);
    printf("Nhap gia ban moi: ");
    scanf("%f", &products[idx].sellPrice);
    printf("Nhap so luong moi: ");
    scanf("%d", &products[idx].quantity);
    printf("Da cap nhat thong tin san pham.\n");
}

void sortProducts(struct Product products[], int n) {
    int choice;
    printf("1. Tang dan\n2. Giam dan\nLua chon: ");
    scanf("%d", &choice);
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if((choice == 1 && products[i].sellPrice > products[j].sellPrice) ||
               (choice == 2 && products[i].sellPrice < products[j].sellPrice)) {
                struct Product tmp = products[i];
                products[i] = products[j];
                products[j] = tmp;
            }
        }
    }
    printf("Da sap xep xong.\n");
}

void searchProduct(struct Product products[], int n) {
    char name[50];
    printf("Nhap ten san pham can tim: ");
    getchar();
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    int idx = findProductByName(products, n, name);
    if(idx == -1) {
        printf("Khong tim thay san pham.\n");
    } else {
        displayProduct(products[idx]);
    }
}

void sellProduct(struct Product products[], int n, float *revenue) {
    char name[50];
    int quantity;

    printf("Nhap ten san pham can ban: ");
    getchar();
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    int idx = findProductByName(products, n, name);
    if(idx == -1) {
        printf("Khong tim thay san pham.\n");
        return;
    }

    if(products[idx].quantity == 0) {
        printf("Het hang.\n");
        return;
    }

    printf("Nhap so luong can ban: ");
    scanf("%d", &quantity);

    if(quantity > products[idx].quantity) {
        printf("Khong con du hang.\n");
        return;
    }

    products[idx].quantity -= quantity;
    *revenue += quantity * products[idx].sellPrice;
    printf("Ban hang thanh cong.\n");
}

int main() {
    struct Product products[100];
    int n = 0;
    float revenue = 0;
    int choice;

    do {
        printf("\n====== MENU ======\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                int m;
                printf("Nhap so luong san pham: ");
                scanf("%d", &m);
                getchar();
                for(int i = 0; i < m; i++) {
                    printf("Nhap san pham %d:\n", i+1);
                    inputProduct(products, &n, &revenue);
                }
                break;
            }
            case 2:
                displayAll(products, n);
                break;
            case 3:
                inputProduct(products, &n, &revenue);
                break;
            case 4:
                updateProduct(products, n);
                break;
            case 5:
                sortProducts(products, n);
                break;
            case 6:
                searchProduct(products, n);
                break;
            case 7:
                sellProduct(products, n, &revenue);
                break;
            case 8:
                printf("Doanh thu hien tai: %.2f\n", revenue);
                break;
            case 9:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le.\n");
        }
    } while(choice != 9);

    return 0;
}

