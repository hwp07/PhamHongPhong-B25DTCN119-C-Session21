#include <stdio.h>
#include <string.h>

struct Product{
	char name[50];
	float price;
	int quantity;
};


int main(){
	struct Product product[5];
	
	for(int i = 0; i < 5; i++){
	    printf("\nSan pham %d\n", i + 1);
	
	    printf("Nhap ten san pham: ");
	    fgets(product[i].name, 50, stdin);
	    product[i].name[strcspn(product[i].name, "\n")] = 0;
	
	    printf("Nhap gia san pham: ");
	    scanf("%f", &product[i].price);
	
	    printf("Nhap so luong san pham: ");
	    scanf("%d", &product[i].quantity);
	
	    getchar();
	}
	
	float sum = 0;
	for(int i = 0; i < 5; i++){
		sum += product[i].quantity * product[i].price;
	}
	
	printf("Tong gia tri: %.2f",sum);
	
	return 0;
}
