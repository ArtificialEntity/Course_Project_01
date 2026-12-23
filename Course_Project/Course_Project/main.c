#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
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

int event_scan(Event* event, int* events_obtained);
int event_compare(const Event* a, const Event* b);
int check_duplicate(Event* event, int* events_gathered);

int main()
{
	setlocale(LC_ALL, "RUS");

    Event buffer[MAX];

    for (int i = 0; i < MAX; i++)
    {
        buffer[i] = (Event){0};
    }

    int events_gathered = 0;

    int count = 0;

    event_scan(&buffer[count], &events_gathered);

    check_duplicate(&buffer[count], &events_gathered);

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

int event_compare(Event* a, Event* b)
{
    if (a->node != b->node)
    {
        return 0;
    }

    if (a->iops != b->iops)
    {
        return 0;
    }

    if ((a->latency - b->latency) > 1.0)
    {
        return 0;
    }

    return 1;
}

int check_duplicate(Event* event, int* events_gathered)
{
    int duplicate_index[MAX];

    int count = 0;

    for (int i = 0; i < MAX; i++)
    {
        int duplicate = 0;

        for (int m = 0; m < MAX; m++)
        {
            if (duplicate_index[m] == i)
            {
                duplicate = 1;
            }
        }

        if (duplicate)
        {
            continue;
        }

        for (int j = 0; j < MAX; j++)
        {
            if (event_compare(&event[i], &event[j]) && event_compare(&event[i], &(Event){0}) == 0 && j != i) // 
            {
                duplicate_index[count] = j;

                count++;
            }
        }
    }

    printf("\n%d", count);
}