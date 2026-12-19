#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define MAX_EVENTS_LIMIT 100
#define TIME_LIMIT 60
#define ENTRY_LIMIT 50
#define FILL_PERCENT 80
#define FILE_NAME "archive.txt"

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