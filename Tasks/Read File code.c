#include <stdio.h>

int main()		// While loop Lenahe Sirf.
{
	FILE *fp;
	char ch;
	
	fp=fopen("Write File.txt","r");
	while((ch=fgetc(fp)) !=EOF)
	{
		printf("%c",ch);
	}
	
	fclose(fp);
	
	printf("\nRead...!!");
	return 0;
}