#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define MAX 64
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
    double latency;
} Event;

int event_scan(Event* event, int* events_obtained);
int event_compare(const Event* a, const Event* b);
int filter_duplicate(Event* event, int* events_gathered, Event* archive_event, int* unique, int* removed);
int check_regulation(const Event* event, int count);
int write_archive(const Event* events, int count, FILE* f);

#endif