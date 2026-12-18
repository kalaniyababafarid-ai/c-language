#include <stdio.h>

int main()
{
	FILE *fp;
	fp=fopen("Write File.txt","w");
	fprintf(fp,"Name : Farid....!!!\n");
	fprintf(fp,"Age: 21\n");
	fprintf(fp,"Course: Msc.it");
	
	fclose(fp);
	
	printf("File Created...!!!");
	return 0;
}