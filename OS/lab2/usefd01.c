#include <stdio.h>
#include <unistd.h>
int main(int argc,char* argv[]){
	char arr[20];
	int cnt = read(0,arr,20);
	if(cnt == -1){
		printf("Error opening file");
	}
//even newline is read and stored in buffer array fascinating
//now all entered data is stored char by char in buffer array hence to convert into int
//printing all entered char

	for(int i = 0;i < cnt;i++){
		printf("%d\n", arr[i]);

	}
	int x = 0;

	for(int i = 0;i < cnt-1;i++){
		int temp = arr[i]-'0';
		x = x * 10 + temp;
	}
	printf("%d\n", x);

	
	int y = 999666333;
        char arry[20];
        int i = 0;
        //nnow llop logic
        while(y > 0){
                int rem = y % 10;
                y = y / 10;
                char ch = rem + '0';
                arry[i++] = ch;

        }
        //reverse arr logic
        int  l = 0;
        int h = i-1;
        while(l <= h){
                char temp = arry[l];
                arry[l] = arry[h];
                arry[h] = temp;
                l++;
                h--;
        }
        write(1,arry,i);
        

return 0;
}
