#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

typedef struct 
{
    int h;
    int m;
    int node;
    int iops;
    int latency;
} Event;

int main()
{
	setlocale(LC_ALL, "RUS");

	return 0;
}