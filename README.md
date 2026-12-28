# Формирование и анализ архива событий инфраструктуры

**Вариант: 18 - Система хранения** 

**Уровень: 1 - базовый**

**Язык: C**

## Требования к варианту:

Тип инфраструктуры: Система хранения;

Формат сообщения: `час:минута node IOPS latency`;

Регламент архивации (при выполнении хотя бы 2 из 3 условий): 60 минут, 50 записей, заполнение 80%;

Удаление дубликатов: запись считается дубликатом, если совпадают node и основной показатель (IOPS); второй показатель отличается не более чем на 1;

Поиск: без дополнительного поиска;

Сортировка: без дополнительной сортировки;

Дополнительные требования: вывести количество полученных, отброшенных как дубликаты и записанных в архив записей.

## Структура проекта:

Course_Project/Course_Project/

├── example.txt

├── functions.c

├── functions.h

└── main.c

Diagrams/

├── check_regulation.png

├── event_compare.png

├── event_scan.png

├── filter_duplicate.png

├── main.png

└── write_archive.png

└── README.md

└── КП_бТИИ261_Коваленко.docx

## Библиотеки программы (+ заголовочный файл)

```c
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#include "functions.h"
```

## Константы программы

```c
#define MAX 64
#define TIME_LIMIT 60
#define ENTRY_LIMIT 50
#define FILL_PERCENT 80
#define FILE_NAME "archive.txt"
```

## Структура `Event`

```c
typedef struct
{
    int h;
    int m;
    int node;
    int iops;
    double latency;
} Event;
```

## Объявленные функции

```c
int event_scan(Event* event, int* events_obtained);
int event_compare(const Event* a, const Event* b);
int filter_duplicate(Event* event, int* events_gathered, Event* archive_event, int* unique, int* removed);
int check_regulation(const Event* event, int count);
int write_archive(const Event* events, int count, FILE* f);
```

## Содержание main.c

```c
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
```

## Блок схема самого main.c

![main](https://github.com/ArtificialEntity/Course_Project_01/blob/main/Diagrams/main.png)

## Содержание functions.c

```c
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
```

## Блок схемы самих функций в functions.c

### event_scan(Event* event, int* events_gathered):

![event_scan](https://github.com/ArtificialEntity/Course_Project_01/blob/main/Diagrams/event_scan.png)

### event_compare(const Event* a, const Event* b):

![event_compare](https://github.com/ArtificialEntity/Course_Project_01/blob/main/Diagrams/event_compare.png)

### filter_duplicate(Event* event, int* events_gathered, Event* archive_event, int* unique, int* removed)

![filter_duplicate](https://github.com/ArtificialEntity/Course_Project_01/blob/main/Diagrams/filter_duplicate.png)

### check_regulation(const Event* event, int count)

![check_regulation](https://github.com/ArtificialEntity/Course_Project_01/blob/main/Diagrams/check_regulation.png)

### write_archive(const Event* archive_event, int count, FILE* f)

![write_archive](https://github.com/ArtificialEntity/Course_Project_01/blob/main/Diagrams/write_archive.png)

## Подробный разбор функций:

**event_scan** - здесь создаётся строчный массив text размерностью 256. Далее, после двух сообщений пользователю, которые говорят о формате сообщения и действии для завершения записи в буфер, идёт цикл который работает пока указатель на переменную events_gathered меньше MAX. через первое условие идёт проверка на взятие пустоты (прерванный ввод) и вызов через fgets(), через второе на наличие "+" в строке для выхода из цикла, через третье на наличие пустой строки, через четвёртое и пятое проверка регламента сообщение и корректностью времени. После условий идёт увеличение указателя на счётчик events_gathered и сдвиг указателя на следующую структуру в массиве. Вне цикла происходит вывод сообщения о готовности к обработке записей и возращение указателя нв events_gathered.

**event_compare** - здесь происходит само сравнение двух структур. Первое условие отвечает за сравнение пустот, второе за node, третье за iops и четвёртое за latency с отличием не более чем на 1. Всё условия возвращают 0, в противном случае - 1.

**filter_duplicate** - здесь происходит разделение на removed (оставшиеся дубликаты в массиве event(buffer)) и unique (убранные уникальные записи в массив archive_event). Присваивается n к events_gathered для удобства и создаются две переменные: events_unique, events_removed. Далее идёт первый цикл, который проходится только по существующим записям, а не по всему буферу. Внутри цикла создаётся "булева" переменная duplicate. Создаётся вложенный цикл, где пока джи-тая (j) меньше числа уникальных элементов увеличивается счётчик. Внутри происходит условие: если функция event_compare возвращает 1, то duplicate = 1 и происходит выход из цикла, если 0 - то цикл повторяется. Далее всё в том же цикле i < n происходит условие if-else, где если !duplicate, то идёт копирование структуры в archive_event и увеличивается счётчик уникальных переменных, иначе увеличивается счётчик убранных элементов. Затем идёт присваивание unique к events_unique и removed к events_removed. После, возврат events_unique.

**check_regulation** - здесь идёт проверка на регламент архивации: Нужно ли архивировать или нет? Сначала проверка на если кот-во записей равно нулю, затем идёт создание локальных переменных, которые отвечают за каждый из параметров требований регламента: condition_accumulated - кол-во записей, condition_filled - процент заполненности, condition_time - значение пройденного времени. Переменная delta нужна для определения разницы во времени между последним и первым событием, а следующие условие за ней - для если события перешли через полночь. После идёт запись всех трёх условий и возврат истинности суммы условий (сумма int-значений (0/1)).

**write_archive** - здесь через цикл и использования fprint идёт заполнение текстового файла записями.

## Пример записей (example.txt):

```
[ events_gathered = 50; delta = (10*60+40) − (9*60+0) = 100; count = 50 ≥ 50; 0*100 = 5000 < 8000 ]
[ возвращаемая сумма: 2 >= 2 → регламент сработает! ] 
1:
09:00 01 70 55
09:02 02 81 61
09:04 01 70 56
09:06 03 63 48
09:08 02 81 61.5
09:10 04 90 20
09:12 01 70 54
09:14 05 55 33
09:16 02 81 60
09:18 03 63 49
09:20 06 77 44
09:22 01 70 55
09:24 07 88 22
09:26 02 81 62
09:28 04 90 21
09:30 08 66 77
09:32 03 63 47
09:34 09 99 11
09:36 01 70 56
09:38 05 55 34
09:40 10 44 88
09:42 02 81 61
09:44 06 77 45
09:46 07 88 23
09:48 11 33 99
09:50 03 63 48
09:52 08 66 76
09:54 04 90 20
09:56 12 22 10
09:58 09 99 12
10:00 01 70 54
10:02 10 44 87
10:04 05 55 33
10:06 11 33 98
10:08 02 81 61.5
10:10 06 77 44
10:12 12 22 11
10:14 07 88 22
10:16 03 63 49
10:18 08 66 77
10:20 13 11 55
10:22 04 90 21
10:24 09 99 11
10:26 01 70 55
10:28 10 44 88
10:30 05 55 34
10:32 11 33 99
10:34 02 81 60
10:36 06 77 45
10:38 12 22 10
```

```
[ events_gathered = 50; delta = (9*60+50) − (9*60+0) = 50; count = 50 ≥ 50; 50*100 = 5000 < 100*80 = 8000 ]
[ возвращаемая сумма: 1 < 2 → регламент не сработает! ] 
2:
09:00 01 70 55
09:01 02 81 61
09:02 01 70 56
09:03 03 63 48
09:04 02 81 61.5
09:05 04 90 20
09:06 01 70 54
09:07 05 55 33
09:08 02 81 60
09:09 03 63 49
09:10 06 77 44
09:11 01 70 55
09:12 07 88 22
09:13 02 81 62
09:14 04 90 21
09:15 08 66 77
09:16 03 63 47
09:17 09 99 11
09:18 01 70 56
09:19 05 55 34
09:20 10 44 88
09:21 02 81 61
09:22 06 77 45
09:23 07 88 23
09:24 11 33 99
09:25 03 63 48
09:26 08 66 76
09:27 04 90 20
09:28 12 22 10
09:29 09 99 12
09:30 01 70 54
09:31 10 44 87
09:32 05 55 33
09:33 11 33 98
09:34 02 81 61.5
09:35 06 77 44
09:36 12 22 11
09:37 07 88 22
09:38 03 63 49
09:39 08 66 77
09:40 13 11 55
09:41 04 90 21
09:42 09 99 11
09:43 01 70 55
09:44 10 44 88
09:45 05 55 34
09:46 11 33 99
09:47 02 81 60
09:48 06 77 45
09:49 12 22 10
```

