#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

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
    double latency;
} Event;

int event_scan(Event* event, int* events_obtained);
int event_compare(const Event* a, const Event* b);
int check_duplicate(Event* event, int* events_gathered, int* removed, int* unique);
int check_regulation(Event* event, int count);

int main()
{
	setlocale(LC_ALL, "RUS");

    Event buffer[MAX];

    int events_gathered = 0;
    int events_removed = 0;
    int events_unique = 0;

    int count = 0;
    
    event_scan(buffer, &events_gathered);

    check_duplicate(&buffer[count], &events_gathered, &events_removed, &events_unique);

    printf("Получено записей      : %d\n", events_gathered);
    printf("Отброшено дубликатов  : %d\n", events_removed);
    printf("Уникальных записей    : %d\n", events_unique);

	return 0;
}

int event_scan(Event* event, int* events_gathered)
{
    char text[256];


    puts("Введите сообщения (час:минута node IOPS latency).");
    puts("+ — завершить ввод.");

    while (*events_gathered < MAX)
    {
        if (fgets(text, sizeof(text), stdin) == NULL)
        {
            break;
        }

        if (text[0] == '+')
        {
            break;
        }

        if (text[0] == '\n')
        {
            puts("Ошибка: пустая строка. Повторите ввод.");

            continue;
        }

        if (sscanf(text, "%d:%d %d %d %lf", &event->h, &event->m, &event->node, &event->iops, &event->latency) != 5)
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

        event++;
    }

    puts("Запись принята и готова к обработке");

    return *events_gathered;
}

int event_compare(const Event* a, const Event* b)
{
    if (a == NULL || b == NULL)
    {
        return 0;
    }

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

int check_duplicate(Event* event, int* events_gathered, int* removed, int* unique)
{
    int n = *events_gathered;
    int events_unique = 0;
    int events_removed = 0;

    for (int i = 0; i < n; i++)
    {
        int duplicate = 0;

        for (int j = 0; j < events_unique; j++)
        {
            if (event_compare(&event[i], &event[j]))
            {
                duplicate = 1;

                break;
            }
        }

        if (duplicate)
        {
            events_removed++;
        }
        else
        {
            event[events_unique++] = event[i];
        }
    }

    *unique = events_unique;
    *removed = events_removed;

    return events_unique;
}

int check_regulation(Event* event, int count)
{
    int condiiton_accumulated;
    int condition_filled;
    int condition_time;

    int delta = (event[count - 1].h * 60 + event[count - 1].m) - (event->h * 60 + event->m);

    if (delta < 0)
    {
        delta += 24 * 60;
    }
    condition_time = (delta >= TIME_LIMIT);

    condiiton_accumulated = (count >= ENTRY_LIMIT);

    condition_filled = (count * 100 >= MAX * FILL_PERCENT);

    return (condition_time + condiiton_accumulated + condition_filled) >= 2;
}