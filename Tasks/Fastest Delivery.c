#include <stdio.h>

int main()
{
    int r1, r2, r3, fastest;

    printf("Rider 1: ");
    scanf("%d", &r1);

    printf("Rider 2: ");
    scanf("%d", &r2);

    printf("Rider 3: ");
    scanf("%d", &r3);

    fastest = (r1 < r2) ?
              ((r1 < r3) ? r1 : r3) :
              ((r2 < r3) ? r2 : r3);

    printf("Fastest delivery: %d minutes", fastest);

    return 0;
}

Output:-Rider 1: 25 
		Rider 2: 18 
		Rider 3: 22 
		Fastest delivery: 18 minutes