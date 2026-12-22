#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <string.h>

#define MAX 100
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

event_scan(Event* event, int* events_obtained);

int main()
{
	setlocale(LC_ALL, "RUS");

    Event buffer[MAX];

	return 0;
}

int event_scan(Event* event, int* events_gathered)
{
    char text[256];

    puts("Введите сообщения (час:минута node IOPS latency).");
    puts("Пустая строка — завершить ввод.");

    while (1)
    {
        if (fgets(text, sizeof(text), stdin) == NULL)
        {
            break;
        }

        if (strlen(text) <= 1)
        {
            break;
        }

        if (sscanf(text, "%d:%d %d %d %d", &event->h, &event->m, &event->node, &event->iops, &event->latency) != 5)
        {
            puts("Ошибка: текст не соответствует формату. Повторите ввод.");
            continue;
        }

        if (event->h < 0 || event->h > 23 || event->m < 0 || event->m > 59)
        {
            puts("Ошибка: время не соответствует формату. Повторите ввод.");

            continue;
        }

        (*events_gathered)++;

        if (*events_gathered >= MAX)
        {
            puts("Достигнут лимит записей.");
            break;
        }

        event++;
    }

    puts("Запись принята и готова к обработке");

    return 0;
}