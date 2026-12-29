#include <stdio.h>
#include <unistd.h>

int main(int argc, char* argv[]){
	int x = 999666333;
	char arr[20];
	int i = 0;
	//nnow llop logic
	while(x > 0){
		int rem = x % 10;
		x = x / 10;
		char ch = rem + '0';
		arr[i++] = ch;
	
	}
	//reverse arr logic
	int  l = 0;
	int h = i-1;
	while(l <= h){
		char temp = arr[l];
		arr[l] = arr[h];
		arr[h] = temp;
		l++;
		h--;
	}
	write(1,arr,i);
	printf("\n");
	return 0;

}
