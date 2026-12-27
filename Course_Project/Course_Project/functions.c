#include "functions.h"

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
            puts("Ошибка: пустая строка. Повторите ввод или закончите при помощи '+'.");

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

    if (fabs(a->latency - b->latency) > 1.0) // нужно, т.к. "второй показатель отличается не более чем на 1"
    {
        return 0;
    }

    return 1;
}

int filter_duplicate(Event* event, int* events_gathered, Event* archive_event, int* unique, int* removed)
{
    int n = *events_gathered;
    int events_unique = 0;
    int events_removed = 0;

    for (int i = 0; i < n; i++)
    {
        int duplicate = 0;

        for (int j = 0; j < events_unique; j++)
        {
            if (event_compare(&event[i], &archive_event[j]))
            {
                duplicate = 1;

                break;
            }
        }

        if (!duplicate)
        {
            archive_event[events_unique++] = event[i];
        }
        else
        {
            events_removed++;
        }

    }

    *unique = events_unique;
    *removed = events_removed;

    return events_unique;
}

int check_regulation(const Event* event, int count)
{
    if (count <= 0)
    {
        return 0;
    }

    int condition_accumulated;
    int condition_filled;
    int condition_time;

    int delta = (event[count - 1].h * 60 + event[count - 1].m) - (event->h * 60 + event->m);

    if (delta < 0)
    {
        delta += 24 * 60;
    }
    condition_time = (delta >= TIME_LIMIT);

    condition_accumulated = (count >= ENTRY_LIMIT);

    condition_filled = (count * 100 >= MAX * FILL_PERCENT);

    return (condition_time + condition_accumulated + condition_filled) >= 2;
}

int write_archive(const Event* archive_event, int count, FILE* f)
{
    for (int i = 0; i < count; i++)
    {
        fprintf(f, "%02d:%02d %02d %02d %.1lf\n", archive_event[i].h, archive_event[i].m, archive_event[i].node, archive_event[i].iops, archive_event[i].latency);
    }

    return count;
}