#include <stdio.h>

typedef struct {
    char street[100];
    char city[50];
    int zip;
} Address;

typedef struct {
    char name[50];
    int age;
    Address address;
} Person;

int main() {
    Person person1;

    printf("Nhap ten: ");
    fgets(person1.name, 50, stdin);

    printf("Nhap tuoi: ");
    scanf("%d", &person1.age);
    getchar();

    printf("Nhap ten duong: ");
    fgets(person1.address.street, 100, stdin);

    printf("Nhap thanh pho: ");
    fgets(person1.address.city, 50, stdin);

    printf("Nhap ma buu dien: ");
    scanf("%d", &person1.address.zip);


    printf("\nTen: %s", person1.name);
    printf("Tuoi: %d\n", person1.age);
    printf("Dia chi:\n");
    printf("  Duong: %s", person1.address.street);
    printf("  Thanh pho: %s", person1.address.city);
    printf("  Ma buu dien: %d\n", person1.address.zip);

    return 0;
}

