#include "functions.h"

int main()
{
	setlocale(LC_ALL, "RUS");

    Event buffer[MAX];
    Event archive_event[MAX];

    int events_gathered = 0;
    int events_removed = 0;
    int events_unique = 0;

    event_scan(buffer, &events_gathered);

    if (events_gathered == 0)
    {
        puts("Буфер пуст - архивация не требуется.");

        return 0;
    }

    if (!check_regulation(buffer, events_gathered))
    {
        printf("Регламент не выполнен (%d записей в буфере).\n", events_gathered);

        return 0;
    }

    filter_duplicate(buffer, &events_gathered, archive_event, &events_unique, &events_removed);

    FILE* f = fopen(FILE_NAME, "w");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть %s\n", FILE_NAME);

        return 1;
    }

    write_archive(archive_event, events_unique, f);

    fclose(f);

    printf("Получено записей      : %d\n", events_gathered);
    printf("Отброшено дубликатов  : %d\n", events_removed);
    printf("Записано в архив      : %d\n", events_unique);

	return 0;
}