#include <stdio.h>
#include <string.h>

struct Car{
	char model[50];
	int year;
	float price;
};

int main(){
	struct Car myCar = {
		"Audi RS8",
		2025,
		200000,
	};
	
	printf("\nModel: %s\n",myCar.model);
	printf("Nam: %d\n",myCar.year);
	printf("Gia: %.2fUSD\n",myCar.price);
	
	
	return 0;
}
